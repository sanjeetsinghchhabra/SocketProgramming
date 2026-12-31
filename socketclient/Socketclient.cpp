#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h> 
using namespace std;
#define PORT 9909

SOCKET nClientSocket;          // ✅ Fixed: SOCKET instead of int
struct sockaddr_in srv;

int main() {
    int nret = 0;
    WSADATA wc;
    if (WSAStartup(MAKEWORD(2, 2), &wc)) {
        cout << endl << "WSA failed to initialize";
        exit(EXIT_FAILURE);
    }
    else {
        cout << endl << "WSA initialized";
    }

    nClientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (nClientSocket == INVALID_SOCKET) {   // ✅ Fixed check
        cout << endl << "socket not opened";
        exit(EXIT_FAILURE);
    }
    else {
        cout << endl << "socket opened successfully " << nClientSocket;
    }

    srv.sin_family = AF_INET;
    srv.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &srv.sin_addr);  // ✅ Modern function
    memset(&srv.sin_zero, 0, 8);

    nret = connect(nClientSocket, (struct sockaddr*)&srv, sizeof(srv));
    if (nret < 0) {
        cout << endl << "Connect Failed";
        WSACleanup();
        return(EXIT_FAILURE);
    }
    else {
        cout << endl << "connected to the network";
    }

    // Don't forget to clean up at the end!
    closesocket(nClientSocket);
    WSACleanup();
    return 0;
}