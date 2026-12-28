#pragma once
#include "dsa/items.h"
#include "dsa/history.h"
#include "dsa/stack.h"
#include "dsa/queue.h"
#include "dsa/recycle_bin.h"

class FileExplorer
{
private:
    History history;
    RecycleBin bin;
    UndoStack undo;
    Item items[MAX_ITEMS];
    int itemCount;

    int bfsOrder[MAX_ITEMS];
    int bfsCount;
    bool visible[MAX_ITEMS];

    int tempIds[MAX_ITEMS];
    int matchId;
    int comparisons;

    class Step
    {
    public:
        int low;
        int mid;
        int high;
    };
    Step steps[32];

    bool validId(int id);
    bool validFolder(int id);
    void addItem(int parent, bool folder, string name, string text);
    void buildTree();
    void breadthFirstSearch();
    void mergeParts(int folder, int left, int mid, int right);
    void mergeSort(int folder, int left, int right);
    int binarySearch(int folder, string target);

    string checkName(int folder, string name, int skipId);
    void createItem(string folderName);
    void createItem(string fileName, string text);
    string renameItem(int id, string newName);
    string moveItem(int id, int destination);
    string restoreItem(int id);
    string editFile(int id, string text);
    string changeItem(string action, int id, int destination, string value);

    void sampleData();
    string makeCopy();
    bool readCopy(string data);
    bool checkParents();
    bool loadFile();
    bool saveFile();

public:
    FileExplorer()
    {
        itemCount = 0;
        bfsCount = 0;
        matchId = -1;
        comparisons = 0;
    }

    bool start();

    int lastMatch() { return matchId; }
    int comparisonCount() { return comparisons; }
    int levelOrderCount() { return bfsCount; }
    string levelOrderName(int position)
    {
        if (position < 0 || position >= bfsCount)
        {
            return "";
        }
        int id = bfsOrder[position];
        return items[id].getName();
    }

    string handleAction(string action, int id, int destination, string value);
    string screenData();
};

#include "dsa/search.h"
#include "dsa/sort.h"
#include "dsa/tree.h"
#include "support/storage.h"
#include "operations.h"
#include "support/display.h"
