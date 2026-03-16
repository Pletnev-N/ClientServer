#include "Server.h"

int main()
{
    Server server(1234);

    if (!server.Init())
    {
        return 1;
    }

    server.Start();
    return 0;
}