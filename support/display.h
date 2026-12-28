#pragma once
#include "json.h"
string FileExplorer::screenData()
{
    ostringstream out;
    out << "{\"nodes\":[";
    for (int i = 0; i < itemCount; i++)
    {
        if (i > 0)
        {
            out << ",";
        }
        out << "[" << items[i].getParent() << "," << items[i].isFolder() << ",";
        out << jsonText(items[i].getName()) << "," << jsonText(items[i].getText()) << ",";
        out << "[";
        for (int j = 0; j < items[i].getChildCount(); j++)
        {
            if (j > 0)
            {
                out << ",";
            }
            out << items[i].childAt(j);
        }
        out << "]]";
    }

    int ids[MAX_ITEMS];
    bin.copyIds(ids);
    out << "],\"visits\":[" << history.visitList() << "]";
    out << ",\"pos\":" << history.currentPosition();
    out << ",\"bin\":" << numberList(ids, bin.size());
    out << ",\"undo\":[" << undo.actionList() << "]";
    out << ",\"bfs\":" << numberList(bfsOrder, bfsCount);
    out << ",\"steps\":[";
    for (int i = 0; i < comparisons; i++)
    {
        if (i > 0)
        {
            out << ",";
        }
        out << "[" << steps[i].low << "," << steps[i].mid << "," << steps[i].high << "]";
    }
    out << "],\"match\":" << matchId << "}";
    return out.str();
}
