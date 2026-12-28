#pragma once
#include "items.h"

class FolderQueue
{
private:
    int ids[MAX_ITEMS];
    int front;
    int rear;

public:
    FolderQueue()
    {
        front = 0;
        rear = -1;
    }

    bool isEmpty()
    {
        return front > rear;
    }

    void enqueue(int id)
    {
        if (rear < MAX_ITEMS - 1)
        {
            rear++;
            ids[rear] = id;
        }
    }

    int dequeue()
    {
        if (isEmpty())
        {
            return -1;
        }
        int id = ids[front];
        front++;
        return id;
    }
};
