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
		cout << endl << "socket opened successfully " << nsocket;

	}
	// initialize the environment of sockaddr structure ; 
	srv.sin_family = AF_INET;
	srv.sin_port = htons(PORT);
	//srv.sin_addr.s_addr = inet_addr("127.0.0.1");
	srv.sin_addr.s_addr = INADDR_ANY;// this macro will provide my  system IP address as it is . 
	memset(&(srv.sin_zero), 0, 8);


	//blocking vs non - blocking socket ---->   // we choose an unsigned long integer and we set the value to 0 for blocking socket and 1 for non-blocking sockets 
	u_long optval = 1;
	nret = ioctlsocket(nsocket, FIONBIO, &optval);
	if (nret != 0) {
		cout << endl << "ioctlsocket call failed";
	}
	else {
		cout << endl << "ioctlsocket call passed";
	}




	// Binding the socket to the local port ;  
	//nret = bind(nsocket, (sockaddr*)&srv, sizeof(sockaddr));
	//if (nret < 0) {
	//	cout << endl << "Fail to bind to local port";
	//	exit(EXIT_FAILURE);
	//}
	//else {
	//	cout << endl << "bind with local port is successful";
	//}

	//// listening to the request from client right ---> 
	//nret = listen(nsocket, 5);
	//if (nret < 0) {
	//	cout << endl << "listening to server failed at port 9909";
	//	exit(EXIT_FAILURE);
	//}
	//else {
	//	cout << endl << "client is listening to server at port 9909";
	//}

	//struct timeval tv;

	//tv.tv_sec = 1;
	//tv.tv_usec = 0;
	//nmaxfd = nsocket;

	//while (1) {
	//	FD_ZERO(&fr);
	//	FD_ZERO(&fe);

	//	FD_SET(nsocket, &fr);
	//	FD_SET(nsocket, &fe);

	//	//keep waiting for new request and proceed as per the request;

	//	nret = select(nmaxfd + 1, &fr, &fw, &fe, &tv);
	//	if (nret > 0) {

	//		cout << endl << "connected to client";
	//		// recieverqueue is non empty means there are someone to connect like ... 
	//	}
	//	else if (nret == 0) {

	//		cout << endl << "nothing is there in port 9909 to read";
	//		// no connection or any communication request is there ... 
	//	}

	//	else {
	//		// it failed and your application should show some usefull message

	//		cout << endl << "it failed";
	//		Sleep(2000);
	//	}

	//}









}