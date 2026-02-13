
#pragma warning(disable : 4996)
#include <iostream>
#include <string>
#include <cstring>
#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <opencv2/opencv.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib") // Link the Winsock library
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#define SOCKET int
#define INVALID_SOCKET -1
#define closesocket close
#endif


using namespace std;
using namespace cv;



class TCPClient {
public:

    virtual int Connect(const sockaddr_in addr) const = 0;


    virtual int Send(char* buf, int len, int flags) const = 0;

    SOCKET GetclientSocket();

    virtual int SendServerImage(char* path)  = 0;

    virtual int RecvServerImage(char* path) =0;


};


class Client : public TCPClient {
private:
    SOCKET clientSocket;
    int _af;
    int _type;
    int _protocol;

public:
    // Constructor
    Client(int af, int type, int protocol) : _af(af), _type(type), _protocol(protocol) {

        clientSocket = socket(af, type, protocol);
        if (clientSocket == -1)
        {
            std::cerr << "Error in socket creation" << std::endl;
#ifdef _WIN32
            WSACleanup();
#endif
            ;
        }
    }

    SOCKET GetclientSocket()  {
        return clientSocket;
    }

    // Connect to the server
    int Connect(const sockaddr_in addr)  const override {

        if (connect(clientSocket, (struct sockaddr*)&addr, sizeof(addr)) == -1)
        {
            std::cerr << "Error in connection" << std::endl;
            closesocket(clientSocket);
#ifdef _WIN32
            WSACleanup();
#endif
            return 1;
        }
    }

    // Send a message to the server
    int Send(char* buf, int len, int flags) const override {

        while (true) {
            buf[len];
            std::cout << "Enter Message: ";
            std::cin.getline(buf, sizeof(buf));
            send(clientSocket, buf, strlen(buf), flags);

        }

        closesocket(clientSocket);

#ifdef _WIN32
        WSACleanup();
#endif

        return 0;

    }


    int SendServerImage(char* path)  override
    {


        char imagebuffer[4096];
        std::cout << "Connected to server\n";

        // Send the image as binary data
        std::ifstream imageFile(path, std::ios::binary);
      

        while (imageFile.read(imagebuffer, sizeof(imagebuffer))) {
         send(clientSocket, imagebuffer, imageFile.gcount(), 0);
        }

        // Close sockets
        closesocket(clientSocket);

        std::cout << "Image has been sent to server\n";

        return 0;

    }


    int RecvServerImage(char* path) override {

       

      
        std::cout << "Connection accepted\n";

        // Receive the image data
        char Imagebuffer[1024];
        std::ofstream ReceivedImage(path, std::ios::binary);

        while (true) {
            int bytesRead = recv(clientSocket, Imagebuffer, sizeof(Imagebuffer), 0);
            if (bytesRead <= 0) {
                break; // Connection closed or error
            }
            ReceivedImage.write(Imagebuffer, bytesRead);
        }

        ReceivedImage.close();
        std::cout << "Image received and saved as received_image.jpg\n";

      
         //Display both original and received images
     
        Mat ReceivedImageMat = imread("recieved_image.jpg");

        if (!ReceivedImageMat.empty()) {
          
           
            cv::imshow("Received Image", ReceivedImageMat);

            cv::waitKey(0);
            cv::destroyAllWindows();
        }
        else {
            std::cerr << "Error loading images for display\n";
        }

      
        closesocket(clientSocket);

        // Cleanup Winsock (for Windows)
        WSACleanup();
   
        return 0;

    }

};



    int main() {

#ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        {
            std::cerr << "Failed to initialize Winsock" << std::endl;
            return 1;
        }
#endif

     
       SOCKET ServerSockets;
        sockaddr_in serverAddr;
        char path[20] = "wooden.jpg";
        char recpath[50] = "received_image.jpg";
        
        char buffer[1024];
        Client client(AF_INET, SOCK_STREAM, 0);
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(12345);
        serverAddr.sin_addr.s_addr = inet_addr("127.0.1.1");
        client.Connect(serverAddr);
        //client.Send(buffer, 1024,0);
        client.SendServerImage(path);
        client.RecvServerImage(recpath);

    
}

