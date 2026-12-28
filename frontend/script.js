const $ = (id) => document.getElementById(id);
const dialog = document.querySelector("dialog");
let data,
  nodes,
  current,
  trash = false,
  tab = "History",
  pending,
  timer;
const esc = (s) =>
  String(s)
    .replaceAll("&", "&amp;")
    .replaceAll("<", "&lt;")
    .replaceAll(">", "&gt;")
    .replaceAll('"', "&quot;");
const nameOf = (i) => esc(nodes[i][2]);
function icon(folder) {
  return (
    '<svg width="24" height="22" viewBox="0 0 24 22">' +
    (folder
      ? '<path fill="#e3a036" d="M1 4Q1 2 3 2H9L12 5H21Q23 5 23 7V18H1Z"/><rect x="1" y="7" width="22" height="13" rx="2" fill="#ffc660"/>'
      : '<path fill="#deecff" stroke="#6695d6" d="M5 1H14L19 6V21H5Z"/><path stroke="#4880cb" fill="none" d="M14 1V6H19M8 11H16M8 14H16"/>') +
    "</svg>"
  );
}
function notify(msg) {
  clearTimeout(timer);
  $("toast").textContent = msg;
  $("toast").hidden = false;
  timer = setTimeout(() => ($("toast").hidden = true), 3000);
}
async function run(op, params = {}) {
  try {
    const r = await fetch("/api", {
      method: "POST",
      headers: { "X-Branch": "1" },
      body: new URLSearchParams({ op, ...params }),
    });
    if (!r.ok) throw Error(await r.text());
    data = await r.json();
    nodes = data.nodes;
    current = data.visits[data.pos];
    if (dialog.open) dialog.close();
    trash = false;
    lastSearch = op === "search" ? params.value : "";
    if (op === "search") tab = "Search";
    else $("query").value = "";
    $("status").textContent = "●  Local server";
    render();
    if (op === "restore") notify("Restored to original folder");
  } catch (err) {
    if (dialog.open) $("error").textContent = err.message;
    else notify(err.message);
    if (err instanceof TypeError) $("status").textContent = "Check server";
  }
}
function path(i) {
  let ids = [];
  while (i >= 0) {
    ids.unshift(i);
    i = nodes[i][0];
  }
  return ids;
}
function render() {
  let folders = "",
    stack = [[0, 0]];
  while (stack.length) {
    let [i, d] = stack.pop();
    folders +=
      '<button data-open="' +
      i +
      '" class="' +
      (!trash && current === i ? "active" : "") +
      '" style="padding-left:' +
      (8 + 16 * d) +
      'px">' +
      icon(true) +
      nameOf(i) +
      "</button>";
    for (let child of [...nodes[i][4]].reverse())
      if (nodes[child][1]) stack.push([child, d + 1]);
  }
  $("tree").innerHTML = folders;
  $("trash").textContent = "♲  Recycle bin  (" + data.bin.length + ")";
  $("trash").className = trash ? "active" : "";
  $("path").innerHTML = trash
    ? '<button data-open="' +
      current +
      '">Return to ' +
      nameOf(current) +
      "</button>"
    : path(current)
        .map((i) => '<button data-open="' + i + '">' + nameOf(i) + "</button>")
        .join(" › ");
  $("title").textContent = trash ? "Recycle bin" : nodes[current][2];
  $("back").disabled = !trash && !data.pos;
  $("forward").disabled = trash || data.pos === data.visits.length - 1;
  $("up").disabled = !trash && !current;
  $("undo").disabled = !data.undo.length;
  $("new").hidden = $("search").hidden = trash;
  const ids = trash ? data.bin : nodes[current][4];
  $("count").textContent = ids.length + " item" + (ids.length === 1 ? "" : "s");
  $("count").nextElementSibling.textContent = trash
    ? "Newest deletion first"
    : "Sorted by name ↑";
  const searched = !trash && lastSearch;
  $("result").textContent = searched
    ? (data.match < 0 ? "No exact match" : "Found " + nodes[data.match][2]) +
      " · " +
      data.steps.length +
      " comparisons"
    : "";
  $("result").className = data.match >= 0 ? "good" : "";
  $("files").innerHTML = ids.length
    ? '<div class="row head"><b>Name</b><span>Type</span><i></i></div>' +
      ids
        .map((i) => {
          let f = nodes[i][1];
          return (
            '<div class="row ' +
            (!trash && data.match === i ? "hit" : "") +
            '"><button class="name" data-' +
            (trash ? "restore" : f ? "open" : "edit") +
            '="' +
            i +
            '">' +
            icon(f) +
            nameOf(i) +
            "</button><span>" +
            (f ? "Folder" : "Text file") +
            "</span>" +
            (trash
              ? '<button data-restore="' + i + '">Restore</button>'
              : '<button class="more" aria-label="Actions for ' +
                nameOf(i) +
                '" data-menu="' +
                i +
                '">•••</button>') +
            "</div>"
          );
        })
        .join("")
    : "<p>" +
      (trash
        ? "The recycle bin is empty."
        : "This folder is empty. Use + New to add an item.") +
      "</p>";
  inspect();
}
function inspect() {
  $("tabs").innerHTML = ["History", "Search", "Tree", "Undo"]
    .map(
      (t) =>
        '<button data-tab="' +
        t +
        '" class="' +
        (tab === t ? "active" : "") +
        '">' +
        t +
        "</button>",
    )
    .join("");
  const chip = (text, on = false) =>
    '<div class="chip ' + (on ? "active" : "") + '">' + text + "</div>";
  const card = (title, body, cost) =>
    '<div class="card"><h3>' +
    title +
    "</h3>" +
    body +
    "<p><code>" +
    cost +
    "</code></p></div>";
  let html = "";
  if (tab === "History") {
    html = card(
      "Doubly linked list",
      data.visits
        .map((id, k) => chip(nameOf(id), k === data.pos))
        .join('<div class="arrow">↕</div>'),
      "O(1) per pointer move",
    );
    html += card(
      "Recycle bin · singly linked",
      data.bin.map((i) => chip(nameOf(i))).join('<div class="arrow">↓</div>') ||
        "<p>Empty</p>",
      "O(1) head insertion",
    );
  } else if (tab === "Search") {
    html = card(
      "Binary search",
      lastSearch
        ? "<p>Target: " +
            esc(lastSearch) +
            "</p>" +
            data.steps
              .map(
                ([l, m, h], k) =>
                  '<div class="step"><b>Step ' +
                  (k + 1) +
                  "</b> · " +
                  nameOf(nodes[current][4][m]) +
                  "<br>Low " +
                  l +
                  " · Mid " +
                  m +
                  " · High " +
                  h +
                  "</div>",
              )
              .join("") +
            "<p>" +
            data.steps.length +
            " comparisons · " +
            (data.match < 0 ? "No match" : "Found") +
            "</p>"
        : "<p>No search yet.</p>",
      "O(log k)",
    );
  } else if (tab === "Tree") {
    html = card(
      "N-ary tree · BFS",
      data.bfs
        .map(
          (i) =>
            '<div class="step">Level ' +
            (path(i).length - 1) +
            " · " +
            nameOf(i) +
            "</div>",
        )
        .join(""),
      "O(n) traversal",
    );
  } else {
    html = card(
      "Undo stack",
      data.undo
        .map((s, k) => chip((k ? "" : "Top · ") + esc(s), !k))
        .join('<div class="arrow">↓</div>') || "<p>No edits yet.</p>",
      "O(1) pop + snapshot restore",
    );
  }
  $("panel").innerHTML = html;
}
function show(title, html, op, id) {
  $("heading").textContent = title;
  $("fields").innerHTML = html;
  $("error").textContent = "";
  $("submit").hidden = !op;
  pending = { op, id };
  if (!dialog.open) dialog.showModal();
  const input = $("fields").querySelector("input,textarea");
  if (input) input.focus();
}
function editor(op, id) {
  const n = nodes[id];
  if (op === "move") {
    const options = data.bfs
      .filter((i) => nodes[i][1] && i !== current && !path(i).includes(id))
      .map(
        (i) =>
          '<option value="' +
          i +
          '">' +
          path(i).map(nameOf).join(" / ") +
          "</option>",
      )
      .join("");
    show(
      "Move " + n[2],
      options
        ? '<select id="dest">' + options + "</select>"
        : "No other destination folder available.",
      options ? op : null,
      id,
    );
  } else if (op === "edit")
    show(n[2], '<textarea id="value">' + esc(n[3]) + "</textarea>", op, id);
  else if (op === "delete") {
    show("Move to recycle bin?", nameOf(id), op, id);
    $("submit").textContent = "Move to bin";
  } else
    show(
      op === "rename"
        ? "Rename"
        : op === "folder"
          ? "New folder"
          : "New text file",
      '<input id="value" required maxlength="80" placeholder="Name" value="' +
        (op === "rename" ? nameOf(id) : "") +
        '">',
      op,
      id,
    );
  if (op !== "delete") $("submit").textContent = "Save";
}
let lastSearch = "";
document.addEventListener("click", (event) => {
  const b = event.target.closest("button");
  if (!b) return;
  const a = b.dataset;
  if (a.open) run("open", { id: a.open });
  if (a.tab) {
    tab = a.tab;
    inspect();
  }
  if (a.menu)
    show(
      nodes[a.menu][2],
      ["rename", "move", "delete"]
        .map(
          (op) =>
            '<button type="button" data-op="' +
            op +
            '" data-id="' +
            a.menu +
            '">' +
            op[0].toUpperCase() +
            op.slice(1) +
            "</button>",
        )
        .join(""),
    );
  if (a.op) editor(a.op, a.id === undefined ? undefined : Number(a.id));
  if (a.edit) editor("edit", Number(a.edit));
  if (a.restore) run("restore", { id: a.restore });
});
$("new").onclick = () =>
  show(
    "Create new",
    '<button type="button" data-op="folder">Folder</button><button type="button" data-op="file">Text file</button>',
  );
$("cancel").onclick = () => dialog.close();
$("action").onsubmit = (e) => {
  e.preventDefault();
  if (!pending.op) return;
  const params = {};
  if (pending.id !== undefined) params.id = pending.id;
  if ($("value")) params.value = $("value").value;
  if ($("dest")) params.dest = $("dest").value;
  run(pending.op, params);
};
$("search").onsubmit = (e) => {
  e.preventDefault();
  run("search", { value: $("query").value.trim() });
};
$("trash").onclick = () => {
  trash = true;
  tab = "History";
  render();
};
$("back").onclick = () => run(trash ? "state" : "back");
$("forward").onclick = () => run("forward");
$("up").onclick = () =>
  run("open", { id: trash ? current : nodes[current][0] });
$("undo").onclick = () => run("undo");
run("state");
