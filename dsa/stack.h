#pragma once
#include <string>
using namespace std;

#include "../support/json.h"
class UndoStack
{
private:
    class UndoNode
    {
    public:
        string action;
        string oldData;
        UndoNode *next;
    };

    UndoNode *top;

public:
    UndoStack()
    {
        top = NULL;
    }

    bool isEmpty()
    {
        return top == NULL;
    }

    string peek()
    {
        if (isEmpty())
        {
            return "";
        }
        return top->oldData;
    }

    string actionList()
    {
        string result;
        UndoNode *ptr = top;
        while (ptr != NULL)
        {
            if (ptr != top)
            {
                result += ",";
            }
            result += jsonText(ptr->action);
            ptr = ptr->next;
        }
        return result;
    }

    void push(string action, string oldData)
    {
        UndoNode *newNode = new UndoNode;
        newNode->action = action;
        newNode->oldData = oldData;
        newNode->next = top;
        top = newNode;
    }

    void pop()
    {
        if (top == NULL)
        {
            return;
        }

        UndoNode *temp = top;
        top = top->next;
        delete temp;
    }

    void clearStack()
    {
        while (top != NULL)
        {
            pop();
        }
    }

    ~UndoStack()
    {
        clearStack();
    }

    UndoStack(const UndoStack &) = delete;
    UndoStack &operator=(const UndoStack &) = delete;
};
