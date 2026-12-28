#pragma once
#include <cstddef>

class RecycleBin
{
private:
    class BinNode
    {
    public:
        int id;
        BinNode *next;
    };

    BinNode *binHead;
    int binCount;

public:
    RecycleBin()
    {
        binHead = NULL;
        binCount = 0;
    }

    int size()
    {
        return binCount;
    }

    void copyIds(int result[])
    {
        BinNode *ptr = binHead;
        int i = 0;
        while (ptr != NULL)
        {
            result[i] = ptr->id;
            ptr = ptr->next;
            i++;
        }
    }

    void addToBin(int id)
    {
        BinNode *newNode = new BinNode;
        newNode->id = id;
        newNode->next = binHead;
        binHead = newNode;
        binCount++;
    }

    bool removeFromBin(int id)
    {
        BinNode *temp = binHead;
        BinNode *previous = NULL;

        while (temp != NULL && temp->id != id)
        {
            previous = temp;
            temp = temp->next;
        }

        if (temp == NULL)
        {
            return false;
        }

        if (previous == NULL)
        {
            binHead = temp->next;
        }
        else
        {
            previous->next = temp->next;
        }

        delete temp;
        binCount--;
        return true;
    }

    void emptyBinList()
    {
        while (binHead != NULL)
        {
            removeFromBin(binHead->id);
        }
    }

    ~RecycleBin()
    {
        emptyBinList();
    }

    RecycleBin(const RecycleBin &) = delete;
    RecycleBin &operator=(const RecycleBin &) = delete;
};
