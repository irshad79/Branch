#pragma once
bool FileExplorer::start()
{
    if (!loadFile())
    {
        return false;
    }
    buildTree();
    return true;
}

bool FileExplorer::validFolder(int id)
{
    return validId(id) && visible[id] && items[id].isFolder();
}

string FileExplorer::checkName(int folder, string name, int skipId)
{
    if (name.empty() || name.length() > 80 || name == "." || name == "..")
    {
        return "Enter a name of 1 to 80 bytes.";
    }
    if (name[0] == ' ' || name[name.length() - 1] == ' ')
    {
        return "Remove the spaces at the beginning or end.";
    }

    for (int i = 0; i < (int)name.length(); i++)
    {
        if (name[i] == '/' || name[i] == '\\' || (unsigned char)name[i] < 32)
        {
            return "Invalid character in name.";
        }
    }

    for (int i = 0; i < items[folder].getChildCount(); i++)
    {
        int id = items[folder].childAt(i);
        if (id != skipId && lowerCase(items[id].getName()) == lowerCase(name))
        {
            return "Name already exists in this folder.";
        }
    }
    return "";
}

void FileExplorer::createItem(string folderName)
{
    addItem(history.currentFolder(), true, folderName, "");
}

void FileExplorer::createItem(string fileName, string text)
{
    addItem(history.currentFolder(), false, fileName, text);
}

string FileExplorer::renameItem(int id, string newName)
{
    string error = checkName(history.currentFolder(), newName, id);
    if (error != "")
    {
        return error;
    }
    items[id].rename(newName);
    return "";
}

string FileExplorer::moveItem(int id, int destination)
{
    if (!validFolder(destination))
    {
        return "Choose a folder.";
    }

    int parent = destination;
    while (parent != -1)
    {
        if (parent == id)
        {
            return "Cannot move a folder inside itself.";
        }
        parent = items[parent].getParent();
    }

    string error = checkName(destination, items[id].getName(), -1);
    if (error != "")
    {
        return error;
    }

    items[id].moveTo(destination);
    return "";
}

string FileExplorer::restoreItem(int id)
{
    if (!validId(id) || id == ROOT)
    {
        return "Invalid item.";
    }

    int parent = items[id].getParent();
    if (!validFolder(parent))
    {
        return "Restore the parent folder first.";
    }
    string error = checkName(parent, items[id].getName(), -1);
    if (error != "")
    {
        return error;
    }
    if (!bin.removeFromBin(id))
    {
        return "Item is not in the recycle bin.";
    }
    return "";
}

string FileExplorer::editFile(int id, string text)
{
    if (items[id].isFolder() || text.length() > 32000)
    {
        return "Choose a text file and enter up to 32,000 bytes.";
    }
    items[id].editText(text);
    return "";
}

string FileExplorer::changeItem(string action, int id, int destination, string value)
{
    string before = makeCopy();
    string label;
    string error = "";

    if (action == "undo")
    {
        if (undo.isEmpty())
        {
            return "Nothing to undo.";
        }
        if (!readCopy(undo.peek()))
        {
            readCopy(before);
            buildTree();
            return "Cannot undo this change.";
        }
    }
    else if (action == "folder" || action == "file")
    {
        label = "Create " + value;
        if (itemCount >= MAX_ITEMS)
        {
            return "The item limit has been reached.";
        }
        error = checkName(history.currentFolder(), value, -1);
        if (error != "")
        {
            return error;
        }
        if (action == "folder")
        {
            createItem(value);
        }
        else
        {
            createItem(value, "");
        }
    }
    else if (action == "restore")
    {
        error = restoreItem(id);
        if (error == "")
        {
            label = "Restore " + items[id].getName();
        }
    }
    else
    {
        if (!validId(id) || !visible[id] || items[id].getParent() != history.currentFolder())
        {
            return "Select an item in the current folder.";
        }
        label = action + " " + items[id].getName();
        if (action == "rename")
        {
            error = renameItem(id, value);
        }
        else if (action == "move")
        {
            error = moveItem(id, destination);
        }
        else if (action == "edit")
        {
            error = editFile(id, value);
        }
        else if (action == "delete")
        {
            bin.addToBin(id);
        }
        else
        {
            return "Unknown action.";
        }
    }

    if (error != "")
    {
        return error;
    }

    if (!saveFile())
    {
        readCopy(before);
        buildTree();
        return "Save failed. Please use a writable folder.";
    }

    if (action == "undo")
    {
        undo.pop();
    }
    else
    {
        undo.push(label, before);
    }

    buildTree();
    history.checkVisits(visible, itemCount);
    return "";
}

string FileExplorer::handleAction(string action, int id, int destination, string value)
{
    matchId = -1;
    comparisons = 0;

    if (action == "open")
    {
        if (!validFolder(id))
        {
            return "Folder unavailable.";
        }
        history.openFolder(id);
    }
    else if (action == "back")
    {
        history.goBack();
    }
    else if (action == "forward")
    {
        history.goForward();
    }
    else if (action == "search")
    {
        matchId = binarySearch(history.currentFolder(), value);
    }
    else if (action != "state")
    {
        return changeItem(action, id, destination, value);
    }

    return "";
}

