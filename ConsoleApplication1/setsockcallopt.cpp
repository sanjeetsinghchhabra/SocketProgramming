#include<iostream>
#include<winsock2.h>
using namespace std;
#define PORT 9909


struct sockaddr_in srv;

fd_set fr, fw, fe;

int main() {
	int nret = 0;
	int nmaxfd;
	// to facilitate the work of socket programming in windows , we use WSA -->
	WSADATA wc;
	if (WSAStartup(MAKEWORD(2, 2), &wc)) {
		cout << endl << "WSA failed to initialize";
		WSACleanup();
		exit(EXIT_FAILURE);
	}
	else {
		cout << endl << "WSA initialized";
	}

	int nsocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (nsocket < 0) {
		cout << endl << "socket not opened";
		WSACleanup();
		exit(EXIT_FAILURE);
	}
	else {
		cout << endl << "socket opened successfully " << nsocket;

	}
	// initialize the environment of sockaddr structure ; 
	srv.sin_family = AF_INET;
	srv.sin_port = htons(PORT);
	//srv.sin_addr.s_addr = inet_addr("127.0.0.1");
	srv.sin_addr.s_addr = INADDR_ANY;// this macro will provide my  system IP address as it is . 
	memset(&(srv.sin_zero), 0, 8);


	//setsockcall opt should be after creating of socket and before bind 
	//setsockopt
	//SO_REUSEADDR enables different socket to use the same port which is bydefault not possible to use same port for different sockets
	// if we set noptval=0 , it will not allow reusing 

	// if it's set to noptval=1 , it will allow reusing ... 
	// if works the same way like returning 0 on success and -1 or errno on failure ... 

	int nOptVal = 0;
	int nOptLen = sizeof(nOptVal);
	nret = setsockopt(nsocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&nOptVal, nOptLen);
	if (!nret) {
		cout << endl << "success to setsockopt for SO_reuseaddr";
	}
	else {
		cout << endl << "failed to setsockopt for SO_reuseaddr";
		WSACleanup();
		exit(EXIT_FAILURE);
	}

	




	 //Binding the socket to the local port ;  
	nret = bind(nsocket, (sockaddr*)&srv, sizeof(sockaddr));
	if (nret < 0) {
		cout << endl << "Fail to bind to local port";
		WSACleanup();
		exit(EXIT_FAILURE);
	}
	else {
		cout << endl << "bind with local port is successful";
	}

	// listening to the request from client right ---> 
	nret = listen(nsocket, 5);
	if (nret < 0) {
		cout << endl << "listening to server failed at port 9909";
		WSACleanup();
		exit(EXIT_FAILURE);
	}
	else {
		cout << endl << "client is listening to server at port 9909";
	}

	struct timeval tv;

	tv.tv_sec = 1;
	tv.tv_usec = 0;
	nmaxfd = nsocket;

	while (1) {
		FD_ZERO(&fr);
		FD_ZERO(&fe);

		FD_SET(nsocket, &fr);
		FD_SET(nsocket, &fe);

		//keep waiting for new request and proceed as per the request;

		nret = select(nmaxfd + 1, &fr, &fw, &fe, &tv);
		if (nret > 0) {

			cout << endl << "connected to client";
			// recieverqueue is non empty means there are someone to connect like ... 
		}
		else if (nret == 0) {

			cout << endl << "nothing is there in port 9909 to read";
			// no connection or any communication request is there ... 
		}

		else {
			// it failed and your application should show some usefull message

			cout << endl << "it failed";
			Sleep(2000);
		}

	}









}