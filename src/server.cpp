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
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1) {
		std::cerr << "socket() failed: " << strerror(errno) << "\n";
        return 1;
	}

    // specifying address
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // bind connecton
    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == -1) {
		std::cerr << "bind() failed: " << strerror(errno) << "\n";
        close(serverSocket);
        return 1;
    }

    // lisetning to the assigned socket
    if (listen(serverSocket, 5) == -1) {
        std::cerr << "listen() failed: " << strerror(errno) << "\n";
        close(serverSocket);
        return 1;
    }

    // accepting connection request
    int clientSocket = accept(serverSocket, nullptr, nullptr);
    if (clientSocket == -1) {
		std::cerr << "accept() failed: " << strerror(errno) << "\n";
        close(serverSocket);
        return 1;
    }

    // receiving data
    char buffer[1024] = {0};
    ssize_t bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (bytesReceived == -1) {
        std::cerr << "recv() failed: " << strerror(errno) << "\n";
    } else if (bytesReceived == 0){
        std::cerr << "client disconnected\n";
    } else {
        std::cout << "Message from client: " << buffer << std::endl;
    }
                    
    // closing sockets
    close(clientSocket);
    close(serverSocket);
    
    return 0;
}      
