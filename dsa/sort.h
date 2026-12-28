#pragma once
#include "search.h"

void FileExplorer::mergeParts(int folder, int left, int mid, int right)
{
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right)
    {
        int firstId = items[folder].childAt(i);
        int secondId = items[folder].childAt(j);
        string first = lowerCase(items[firstId].getName());
        string second = lowerCase(items[secondId].getName());

        if (first <= second)
        {
            tempIds[k] = items[folder].childAt(i);
            i++;
        }
        else
        {
            tempIds[k] = items[folder].childAt(j);
            j++;
        }
        k++;
    }

    while (i <= mid)
    {
        tempIds[k] = items[folder].childAt(i);
        i++;
        k++;
    }

    while (j <= right)
    {
        tempIds[k] = items[folder].childAt(j);
        j++;
        k++;
    }

    for (i = left; i <= right; i++)
    {
        items[folder].setChild(i, tempIds[i]);
    }
}

void FileExplorer::mergeSort(int folder, int left, int right)
{
    if (left >= right)
    {
        return;
    }

    int mid = (left + right) / 2;
    mergeSort(folder, left, mid);
    mergeSort(folder, mid + 1, right);
    mergeParts(folder, left, mid, right);
}
