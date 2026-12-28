#pragma once
bool FileExplorer::validId(int id)
{
    return id >= 0 && id < itemCount;
}

void FileExplorer::addItem(int parent, bool folder, string name, string text)
{
    items[itemCount].setDetails(parent, folder, name, text);
    itemCount++;
}

void FileExplorer::breadthFirstSearch()
{
    FolderQueue queue;
    bfsCount = 0;

    for (int i = 0; i < itemCount; i++)
    {
        visible[i] = false;
    }

    queue.enqueue(ROOT);
    while (!queue.isEmpty())
    {
        int id = queue.dequeue();
        visible[id] = true;
        bfsOrder[bfsCount] = id;
        bfsCount++;

        for (int i = 0; i < items[id].getChildCount(); i++)
        {
            int child = items[id].childAt(i);
            queue.enqueue(child);
        }
    }
}

void FileExplorer::buildTree()
{
    int deletedIds[MAX_ITEMS];
    bool deleted[MAX_ITEMS] = {false};
    int counts[MAX_ITEMS] = {0};

    bin.copyIds(deletedIds);
    for (int i = 0; i < bin.size(); i++)
    {
        deleted[deletedIds[i]] = true;
    }

    for (int i = 1; i < itemCount; i++)
    {
        if (!deleted[i])
        {
            int parent = items[i].getParent();
            counts[parent]++;
        }
    }

    for (int i = 0; i < itemCount; i++)
    {
        items[i].prepareChildren(counts[i]);
    }

    for (int i = 1; i < itemCount; i++)
    {
        if (!deleted[i])
        {
            int parent = items[i].getParent();
            items[parent].addChild(i);
        }
    }

    for (int i = 0; i < itemCount; i++)
    {
        mergeSort(i, 0, items[i].getChildCount() - 1);
    }
    breadthFirstSearch();
}
