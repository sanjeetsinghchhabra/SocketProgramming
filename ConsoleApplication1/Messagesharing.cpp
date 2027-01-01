#include<iostream>
#include<winsock2.h>
using namespace std;
#define PORT 9909
int nsocket;
int nmaxfd;



fd_set fr, fw, fe;
struct sockaddr_in srv;
int nArrayclient[5]; // considering only five client request for instance (example)...


void Processnewmessage(int nclientsocket) {

	cout << endl << "processing message for client in socket : " << nclientsocket;
	char buff[256 + 1] = { 0, };
	int nret = recv(nclientsocket, buff, sizeof(buff), 0);
	if (nret < 0) {
		//there is some error in recieving some client message
		cout << endl << "something wrong happened , closing connection";
		closesocket(nclientsocket);
		for (int nIndex = 0;nIndex < 5;nIndex++) {
			if (nArrayclient[nIndex] == nclientsocket) {
				nArrayclient[nIndex] = 0;
				break;
			}
		}
	}
	else {
		// client ka message aajayega 
		cout << endl << "message recieved by client is : " << buff;

		// response send to client is 
		char response[] = "processed your request";
		send(nclientsocket, response, sizeof(response), 0);

		cout << endl << "response sent to the client";
		cout << endl << "**********************************";

	}
	

}




void ConnecTonewClient() {
	if (FD_ISSET(nsocket, &fr)) {
		int nlen = sizeof(struct sockaddr);
		int nclientsock = accept(nsocket, NULL, &nlen);
		if (nclientsock > 0) {
			// put it into the client fd set ...
			// client fd set as you can understand now the nclientsock become a mutual socket for client to read , like in this socket client can send it's query so ncliensocket should be read set descriptor but there will be no. of client's right 
			cout << endl << "new client connected " << nclientsock;

			if (nclientsock > nmaxfd) {
				nmaxfd = nclientsock;
			}

			char message[] = "Welcome to the server";
			send(nclientsock, message, sizeof(message), 0);


			int nIndex;
			for (nIndex = 0;nIndex < 5;nIndex++) {
				if (nArrayclient[nIndex] == 0) {
					nArrayclient[nIndex] = nclientsock;
					break;
				}
			}


		}
}



}




int main() {
	int nret = 0;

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

	nsocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (nsocket == INVALID_SOCKET) {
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
		FD_ZERO(&fw);

		FD_SET(nsocket, &fr);
		FD_SET(nsocket, &fe);

		for (int nIndex = 0; nIndex < 5; nIndex++) {
			if (nArrayclient[nIndex] != 0) {
				FD_SET(nArrayclient[nIndex], &fr);
			}
		}

		//keep waiting for new request and proceed as per the request;

		nret = select(nmaxfd + 1, &fr, &fw, &fe, &tv);
		if (nret > 0) {

			if (FD_ISSET(nsocket, &fe)) {
				cout << endl << "There is an exception , just get away from here ";
			}
			if (FD_ISSET(nsocket, &fw)) {
				cout << endl << "ready to write something";
			}
			if (FD_ISSET(nsocket, &fr)) {
				cout << endl << "ready to read something new ";
				ConnecTonewClient();
			}

			// Existing client se message check krna right .... 
			for (int nIndex = 0;nIndex < 5;nIndex++) {
				if (nArrayclient[nIndex] != 0) {
					if (FD_ISSET(nArrayclient[nIndex], &fr)) {
						Processnewmessage(nArrayclient[nIndex]);
					}
				}
			}





















			// recieverqueue is non empty means there are someone to connect like ... 
		}
	

	}









}