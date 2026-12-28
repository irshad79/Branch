#include <iostream>
#include "explorer.h"
using namespace std;

FileExplorer app;

#include "support/server.h"

int main()
{
    if (!app.start())
    {
        cout << "Cannot read data.txt. Check the saved file." << endl;
        return 1;
    }

    startServer();
    return 0;
}
