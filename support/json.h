#pragma once
#include <string>
#include <sstream>
using namespace std;
string jsonText(string text)
{
    string result = "\"";
    string digits = "0123456789abcdef";
    for (int i = 0; i < (int)text.length(); i++)
    {
        unsigned char ch = text[i];
        if (ch == '"' || ch == '\\')
        {
            result += '\\';
            result += ch;
        }
        else if (ch < 32)
        {
            result += "\\u00";
            result += digits[ch / 16];
            result += digits[ch % 16];
        }
        else
        {
            result += ch;
        }
    }
    result += '"';
    return result;
}

string numberList(int a[], int n)
{
    ostringstream out;
    out << "[";
    for (int i = 0; i < n; i++)
    {
        if (i > 0)
        {
            out << ",";
        }
        out << a[i];
    }
    out << "]";
    return out.str();
}

