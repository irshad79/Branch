#pragma once
#include "items.h"

string lowerCase(string name)
{
    for (int i = 0; i < (int)name.length(); i++)
    {
        if (name[i] >= 'A' && name[i] <= 'Z')
        {
            name[i] = name[i] - 'A' + 'a';
        }
    }
    return name;
}

int FileExplorer::binarySearch(int folder, string target)
{
    int n = items[folder].getChildCount();
    int low = 0;
    int high = n - 1;
    comparisons = 0;
    target = lowerCase(target);

    while (low <= high)
    {
        int mid = (low + high) / 2;

        steps[comparisons].low = low;
        steps[comparisons].mid = mid;
        steps[comparisons].high = high;
        comparisons++;

        int id = items[folder].childAt(mid);
        string name = lowerCase(items[id].getName());

        if (name == target)
        {
            return id;
        }
        else if (name < target)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}
