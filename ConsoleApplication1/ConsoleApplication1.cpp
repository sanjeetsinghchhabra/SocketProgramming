#include<iostream>
#include<winsock2.h>
using namespace std;
#define PORT 9909


struct sockaddr_in srv;

int main() {
	int nret = 0;
	// to facilitate the work of socket programming in windows , we use WSA -->
	WSADATA wc;
	if (WSAStartup(MAKEWORD(2, 2), &wc)) {
		cout << endl << "WSA failed to initialize";
		exit(EXIT_FAILURE);
	}
	else {
		cout << endl << "WSA initialized";
	}

	int nsocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
		if (nsocket < 0) {
			cout << endl << "socket not opened";
			exit(EXIT_FAILURE);
		}
		else {
			cout << endl << "socket opened successfully "<<nsocket;

		}
// initialize the environment of sockaddr structure ; 
		srv.sin_family = AF_INET;
		srv.sin_port = htons(PORT);
		//srv.sin_addr.s_addr = inet_addr("127.0.0.1");
		srv.sin_addr.s_addr = INADDR_ANY;// this macro will provide my  system IP address as it is . 
		memset(&(srv.sin_zero), 0, 8);

// Binding the socket to the local port ;  
		nret = bind(nsocket, (sockaddr*)&srv, sizeof(sockaddr));
		if (nret < 0) {
			cout << endl << "Fail to bind to local port";
			exit(EXIT_FAILURE);
		}
		else {
			cout << endl << "bind with local port is successful";
		}

// listening to the request from client right ---> 
		nret = listen(nsocket, 5);
		if (nret < 0) {
			cout << endl << "listening to server failed at port 9909";
			exit(EXIT_FAILURE);
		}
		else {
			cout << endl << "client is listening to server at port 9909";
		}





}