#include <cerrno>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

// implementing using the geeksforgeeks socket programming in cpp article
// available at www.geeksforgeeks.org/cpp/socket-programming-in-cpp/

int main()
{
	// creating socket
	int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (clientSocket == -1) {
		std::cerr << "socket() failed: " << strerror(errno) << "\n";
		return 1;
	}

	// specifying address
	sockaddr_in serverAddress;
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(8080);
	serverAddress.sin_addr.s_addr = INADDR_ANY;

	// sending connecton
	if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == -1) {
		std::cerr << "connect() failed: " << strerror(errno) << "\n";
		close(clientSocket);
        return 1;
	}

	// sending data
	const char* message = "Hello, server!";
	if (send(clientSocket, message, strlen(message), 0) == -1) {
		std::cerr << "send() failed: " << strerror(errno) << "\n";
		close(clientSocket);
        return 1;
	}

	// closing socket
	close(clientSocket);

	return 0;
}
