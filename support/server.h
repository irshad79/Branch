#pragma once
#include "display.h"
#include <cstdlib>
#ifndef _WIN32
#include <arpa/inet.h>
#include <signal.h>
#include <unistd.h>
typedef int SOCKET;
const int INVALID_SOCKET = -1;
void closesocket(int socketId)
{
    close(socketId);
}
#endif

string decode(string text)
{
    string result;
    for (int i = 0; i < (int)text.size(); i++)
    {
        if (text[i] == '+')
        {
            result += ' ';
        }
        else if (text[i] == '%' && i + 2 < (int)text.size())
        {
            string pair = text.substr(i + 1, 2);
            result += char(strtol(pair.c_str(), NULL, 16));
            i += 2;
        }
        else
        {
            result += text[i];
        }
    }
    return result;
}

void reply(SOCKET client, string status, string type, string body)
{
    ostringstream header;
    header << "HTTP/1.1 " << status << "\r\n";
    header << "Connection: close\r\nCache-Control: no-store\r\n";
    header << "Content-Type: " << type << "; charset=utf-8\r\n";
    header << "Content-Length: " << body.size() << "\r\n\r\n";
    string message = header.str() + body;
    int total = (int)message.size();
    int offset = 0;
    while (offset < total)
    {
        int sent = send(client, message.c_str() + offset, total - offset, 0);
        if (sent <= 0)
        {
            return;
        }
        offset += sent;
    }
}

void sendPage(SOCKET client, string path)
{
    string type;
    if (path == "/" || path == "/index.html")
    {
        path = "/index.html";
        type = "text/html";
    }
    else if (path == "/style.css")
    {
        type = "text/css";
    }
    else if (path == "/script.js")
    {
        type = "application/javascript";
    }
    else
    {
        reply(client, "404 Not Found", "text/plain", "Page not found.");
        return;
    }

    ifstream file("frontend" + path, ios::binary);
    if (!file)
    {
        reply(client, "404 Not Found", "text/plain", "Extract the complete ZIP first.");
        return;
    }
    ostringstream out;
    out << file.rdbuf();
    reply(client, "200 OK", type, out.str());
}

void handleForm(SOCKET client, string body)
{
    istringstream form(body);
    string entry, action, value;
    int id = -1;
    int destination = -1;
    while (getline(form, entry, '&'))
    {
        int split = (int)entry.find('=');
        if (split < 0)
        {
            continue;
        }

        string field = entry.substr(0, split);
        string data = decode(entry.substr(split + 1));
        if (field == "op")
        {
            action = data;
        }
        else if (field == "value")
        {
            value = data;
        }
        else if (field == "id" || field == "dest")
        {
            istringstream input(data);
            int number;
            input >> number;
            if (input.fail())
            {
                reply(client, "400 Bad Request", "text/plain", "Invalid item number.");
                return;
            }
            if (field == "id")
            {
                id = number;
            }
            else
            {
                destination = number;
            }
        }
    }

    string error = app.handleAction(action, id, destination, value);
    if (error != "")
    {
        reply(client, "400 Bad Request", "text/plain", error);
        return;
    }
    reply(client, "200 OK", "application/json", app.screenData());
}

string readBlock(SOCKET client)
{
    char buffer[8192];
    int count = recv(client, buffer, sizeof(buffer), 0);
    if (count <= 0)
    {
        return "";
    }
    return string(buffer, count);
}

void handleRequest(SOCKET client)
{
    string request;
    while (request.find("\r\n\r\n") == string::npos)
    {
        string part = readBlock(client);
        if (part.empty() || request.size() > 32768)
        {
            return;
        }
        request += part;
    }

    int start = (int)request.find("\r\n\r\n") + 4;
    istringstream headers(request.substr(0, start));
    string line, method, path;
    getline(headers, line);
    istringstream first(line);
    first >> method >> path;

    string host;
    string branch;
    int length = -1;
    while (getline(headers, line))
    {
        istringstream field(line);
        string key;
        field >> key;
        key = lowerCase(key);
        if (key == "host:")
        {
            field >> host;
        }
        else if (key == "x-branch:")
        {
            field >> branch;
        }
        else if (key == "content-length:")
        {
            field >> length;
        }
    }

    if (host != "127.0.0.1:8080")
    {
        reply(client, "400 Bad Request", "text/plain", "Use http://127.0.0.1:8080");
        return;
    }
    if (method == "GET")
    {
        sendPage(client, path);
        return;
    }
    if (method != "POST" || path != "/api" || branch != "1" || length < 0 || length > 150000)
    {
        reply(client, "400 Bad Request", "text/plain", "Invalid request.");
        return;
    }

    while ((int)request.size() < start + length)
    {
        string part = readBlock(client);
        if (part.empty())
        {
            return;
        }
        request += part;
    }
    handleForm(client, request.substr(start, length));
}

void startServer()
{
    if (!fileExists("frontend/index.html"))
    {
        cout << "Extract the full ZIP and run from the project folder." << endl;
        return;
    }

#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Cannot start Windows sockets." << endl;
        return;
    }
    DWORD timeout = 1500;
#else
    signal(SIGPIPE, SIG_IGN);
    timeval timeout = {1, 500000};
#endif
    SOCKET listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener == INVALID_SOCKET)
    {
        cout << "Cannot create a local socket." << endl;
        return;
    }
#ifndef _WIN32
    int yes = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
#endif
    sockaddr_in address = {};
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(listener, (sockaddr *)&address, sizeof(address)) != 0 || listen(listener, 12) != 0)
    {
        cout << "Port 8080 is busy. Close any previous Branch server." << endl;
        closesocket(listener);
        return;
    }

    cout << "Open http://127.0.0.1:8080 and keep this window open." << endl;
    cout << "Press Ctrl+C to stop." << endl;
#ifdef _WIN32
    system("start \"\" http://127.0.0.1:8080");
#endif
    while (true)
    {
        SOCKET client = accept(listener, NULL, NULL);
        if (client == INVALID_SOCKET)
        {
            break;
        }

        setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));
        setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, (const char *)&timeout, sizeof(timeout));
        handleRequest(client);
        closesocket(client);
    }
    closesocket(listener);
}
