#pragma once
#include <string>
using namespace std;

const int MAX_ITEMS = 10000;
const int ROOT = 0;

class Item
{
private:
    int parent;
    bool folder;
    string name;
    string text;
    int *children;
    int childCount;
    int capacity;

public:
    Item()
    {
        parent = -1;
        folder = false;
        children = NULL;
        childCount = 0;
        capacity = 0;
    }

    void setDetails(int parentId, bool isFolder, string itemName, string content)
    {
        parent = parentId;
        folder = isFolder;
        name = itemName;
        text = content;
    }

    string getName() { return name; }
    string getText() { return text; }
    bool isFolder() { return folder; }
    int getParent() { return parent; }
    int getChildCount() { return childCount; }
    int childAt(int position)
    {
        if (position < 0 || position >= childCount)
        {
            return -1;
        }
        return children[position];
    }

    void rename(string newName)
    {
        name = newName;
    }

    void moveTo(int destination)
    {
        parent = destination;
    }

    void editText(string content)
    {
        if (!folder)
        {
            text = content;
        }
    }

    void prepareChildren(int count)
    {
        delete[] children;
        children = NULL;
        childCount = 0;
        capacity = count;
        if (count > 0)
        {
            children = new int[count];
        }
    }

    void addChild(int id)
    {
        if (childCount < capacity)
        {
            children[childCount] = id;
            childCount++;
        }
    }

    void setChild(int position, int id)
    {
        if (position >= 0 && position < childCount)
        {
            children[position] = id;
        }
    }

    ~Item()
    {
        delete[] children;
    }

    Item(const Item &) = delete;
    Item &operator=(const Item &) = delete;
};
