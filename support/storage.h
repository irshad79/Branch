#pragma once

#include <fstream>
#include <iomanip>
#include <sstream>
#include <cstdio>
#include <sys/stat.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#endif

bool fileExists(string path)
{
    struct stat info;
    return stat(path.c_str(), &info) == 0;
}

void FileExplorer::sampleData()
{
    addItem(-1, true, "My files", "");
    addItem(0, true, "Assignments", "");
    addItem(0, true, "Documents", "");
    addItem(0, true, "Projects", "");
    addItem(0, true, "Study notes", "");
    addItem(0, false, "Checklist.txt", "Assignments\nLab record\nProject report");
    addItem(0, false, "Timetable.txt", "Monday   DSA lab\nTuesday  Operating systems");
    addItem(0, false, "Welcome.txt", "Welcome to Branch!");
    addItem(1, false, "Graphs.txt", "Graph traversal");
    addItem(3, true, "File Explorer", "");
    addItem(4, false, "Trees.txt", "Tree traversal");
    addItem(2, false, "Ideas.txt", "Music player");
}

string FileExplorer::makeCopy()
{
    ostringstream out;
    out << itemCount << " " << bin.size() << endl;

    for (int i = 0; i < itemCount; i++)
    {
        out << items[i].getParent() << " " << items[i].isFolder() << " ";
        out << quoted(items[i].getName()) << " " << quoted(items[i].getText()) << endl;
    }

    int ids[MAX_ITEMS];
    bin.copyIds(ids);
    for (int i = 0; i < bin.size(); i++)
    {
        out << ids[i] << " ";
    }
    return out.str();
}

bool FileExplorer::saveFile()
{
    ofstream file("data.tmp", ios::binary);
    file << makeCopy();
    file.close();
    if (file.fail())
    {
        return false;
    }
#ifdef _WIN32
    return MoveFileExA("data.tmp", "data.txt", MOVEFILE_REPLACE_EXISTING) != 0;
#else
    return rename("data.tmp", "data.txt") == 0;
#endif
}

bool FileExplorer::checkParents()
{
    if (items[ROOT].getParent() != -1 || !items[ROOT].isFolder())
    {
        return false;
    }

    for (int i = 1; i < itemCount; i++)
    {
        int id = i;
        int distance = 0;
        while (id != ROOT)
        {
            id = items[id].getParent();
            distance++;
            if (!validId(id) || !items[id].isFolder() || distance >= itemCount)
            {
                return false;
            }
        }
    }
    return true;
}

bool FileExplorer::readCopy(string data)
{
    istringstream in(data);
    int total;
    int deletedCount;
    in >> total >> deletedCount;

    if (in.fail() || total < 1 || total > MAX_ITEMS ||
        deletedCount < 0 || deletedCount >= total)
    {
        return false;
    }

    bin.emptyBinList();
    itemCount = 0;

    for (int i = 0; i < total; i++)
    {
        int parent;
        bool folder;
        string name;
        string text;
        in >> parent >> folder >> quoted(name) >> quoted(text);
        if (in.fail())
        {
            return false;
        }
        addItem(parent, folder, name, text);
    }

    if (!checkParents())
    {
        return false;
    }

    int ids[MAX_ITEMS];
    bool seen[MAX_ITEMS] = {false};
    for (int i = 0; i < deletedCount; i++)
    {
        in >> ids[i];
        if (in.fail() || !validId(ids[i]) || ids[i] == ROOT || seen[ids[i]])
        {
            return false;
        }
        seen[ids[i]] = true;
    }

    for (int i = deletedCount - 1; i >= 0; i--)
    {
        bin.addToBin(ids[i]);
    }
    return true;
}

bool FileExplorer::loadFile()
{
    if (!fileExists("data.txt"))
    {
        sampleData();
        return true;
    }

    ifstream file("data.txt", ios::binary);
    if (!file)
    {
        return false;
    }
    ostringstream data;
    data << file.rdbuf();
    return readCopy(data.str());
}
