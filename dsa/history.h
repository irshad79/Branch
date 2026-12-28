#pragma once
#include <cstddef>
#include <sstream>
using namespace std;

class History
{
private:
    class Visit
    {
    public:
        int folder;
        Visit *prev;
        Visit *next;

        Visit(int id)
        {
            folder = id;
            prev = NULL;
            next = NULL;
        }
    };

    Visit *head;
    Visit *current;

    void clearForwardHistory()
    {
        while (current->next != NULL)
        {
            Visit *temp = current->next;
            current->next = temp->next;
            delete temp;
        }
    }

public:
    History()
    {
        head = new Visit(0);
        current = head;
    }

    int currentFolder()
    {
        return current->folder;
    }

    void goBack()
    {
        if (current->prev != NULL)
        {
            current = current->prev;
        }
    }

    void goForward()
    {
        if (current->next != NULL)
        {
            current = current->next;
        }
    }

    void openFolder(int id)
    {
        if (current->folder == id)
        {
            return;
        }

        clearForwardHistory();
        Visit *newNode = new Visit(id);
        newNode->prev = current;
        current->next = newNode;
        current = newNode;
    }

    void checkVisits(bool visible[], int count)
    {
        Visit *ptr = head;
        while (ptr != NULL)
        {
            int id = ptr->folder;
            if (id < 0 || id >= count || !visible[id])
            {
                current = head;
                clearForwardHistory();
                return;
            }
            ptr = ptr->next;
        }
    }

    string visitList()
    {
        ostringstream out;
        Visit *ptr = head;
        while (ptr != NULL)
        {
            if (ptr != head)
            {
                out << ",";
            }
            out << ptr->folder;
            ptr = ptr->next;
        }
        return out.str();
    }

    int currentPosition()
    {
        int pos = 0;
        Visit *ptr = head;
        while (ptr != current)
        {
            pos++;
            ptr = ptr->next;
        }
        return pos;
    }

    ~History()
    {
        current = head;
        clearForwardHistory();
        delete head;
    }

    History(const History &) = delete;
    History &operator=(const History &) = delete;
};
