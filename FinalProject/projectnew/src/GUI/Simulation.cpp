
#include <iostream>
#include <mutex>
#include <sstream>
#include <fstream> // For file operations
#include <chrono>  // For high_resolution_clock
#include <iomanip> // For std::fixed, std::setprecision
#include <ctime>   // For time_t, tm, localtime

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

#include <Eigen/Dense>
#include "../DAL/Globals.h"
#include "Simulation.h"

std::ofstream simulationLogFile;

void initializeSimulationLogger()
{
    std::lock_guard<std::mutex> lock(simulationFileMutex);
    if (!simulationLogFile.is_open())
    {
        simulationLogFile.open("../output/simulationData.jsonl", std::ios::app);
        if (!simulationLogFile.is_open())
            std::cerr << "ERROR: Could not open ../output/simulationData.jsonl for logging!\n";
        else
            std::cout << "Successfully opened simulationData.jsonl for logging." << std::endl;
    }
}

void closeSimulationLogger()
{
    std::lock_guard<std::mutex> lock(simulationFileMutex);
    if (simulationLogFile.is_open())
    {
        simulationLogFile.close();
        std::cout << "Simulation log file closed." << std::endl;
    }

#ifdef _WIN32

    WSACleanup();
#endif
}

double getCurrentTimestamp()
{
    return std::chrono::duration_cast<std::chrono::duration<double>>(
               std::chrono::high_resolution_clock::now().time_since_epoch())
        .count();
}

void simulation(Eigen::Vector3d position, int id, typeObject objType)
{

    std::lock_guard<std::mutex> simulation_lock(simulationMutex);
    static bool initialized = false; 
    static int sock = -1;            
    static sockaddr_in addr;        
    if (!initialized)
    {
#ifdef _WIN32
        WSADATA wsaData;
        WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
        sock = socket(AF_INET, SOCK_DGRAM, 0); 
        memset(&addr, 0, sizeof(addr));       
        addr.sin_family = AF_INET;
        addr.sin_port = htons(14785);                 
        addr.sin_addr.s_addr = inet_addr("127.0.0.1"); 
        initialized = true;                           

        initializeSimulationLogger();
    }

    double x = position.x();
    double y = position.y();
    double z = position.z();
    double timestamp = getCurrentTimestamp(); 

    std::ostringstream oss;
    oss << "{"
        << "\"id\":" << id << ","
        << "\"x\":" << x << ","
        << "\"y\":" << y << ","
        << "\"z\":" << z << ","
        << "\"type\":" << static_cast<int>(objType) << ","
        << "\"timestamp\":" << std::fixed << std::setprecision(6) << timestamp
        << "}";

    std::string msg = oss.str();

    sendto(sock, msg.c_str(), msg.size(), 0, (sockaddr *)&addr, sizeof(addr));

    std::cout << "Sending: " << msg << std::endl;
    {
        std::lock_guard<std::mutex> file_lock(simulationFileMutex); 
            simulationLogFile << msg << std::endl;
    }
}