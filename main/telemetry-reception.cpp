#include <iostream>
#include <mutex>
#include <vector>
#include <cstring>
#include <cerrno>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "F1_25.hpp"
#include "env.hpp"

#define BUFFER_SIZE 1500
#define PORT 20777

std::mutex g_buffer_mutex;
char buffer[BUFFER_SIZE];
int received_bytes = 0;

int s = -1; // Sous Linux, les descripteurs de fichier/socket sont des int (-1 = invalide)

void ProcessPacket(const char* raw_buffer, int size) {

    if (size < static_cast<int>(sizeof(PacketHeader))) {
        return;
    }
    const PacketHeader* header = reinterpret_cast<const PacketHeader*>(raw_buffer);
    //std::cout << *header << std::endl;
    switch (header->m_packetId) {
        case 6:
            std::cout << "Size:" << size << " Expected: "<< sizeof(PacketCarTelemetryData) << std::endl;
            if (size < static_cast<int>(sizeof(PacketCarTelemetryData))) break;
            const auto* telemetry = reinterpret_cast<const PacketCarTelemetryData*>(raw_buffer);
            uint8_t playerIdx = telemetry->m_header.m_playerCarIndex;

            std::cout << "[TELEMETRY] Vitesse: "
                << +telemetry->m_carTelemetryData[playerIdx].m_speed << " km/h"
                << " | RPM: " << telemetry->m_carTelemetryData[playerIdx].m_engineRPM
                << " | Rapport: " << +(int)telemetry->m_carTelemetryData[playerIdx].m_gear
                << " | Accelerateur: " << +telemetry->m_carTelemetryData[playerIdx].m_throttle
                << " | Frein: " << +telemetry->m_carTelemetryData[playerIdx].m_brake
                << std::endl;
            break;
    }
    return;
}



int InitSocket() {
    s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s < 0) {
        std::cerr << "Could not create socket: " << strerror(errno) << std::endl;
        return -1;
    }

    sockaddr_in local{};
    local.sin_family = AF_INET;
    local.sin_port = htons(PORT);
    local.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(s, (sockaddr*)&local, sizeof(local)) < 0) {
        std::cerr << "Bind failed with error: " << strerror(errno) << std::endl;
        close(s);
        s = -1;
        return -1;
    }

    std::cout << "UDP Socket bound successfully to 0.0.0.0:" << PORT << std::endl;
    return 0;
}

void CloseSocket() {
    if (s >= 0) {
        close(s);
        s = -1;
    }
}

int ReceiveData(char *dest_buffer) {
    sockaddr_in sender{};
    socklen_t sender_len;
    char temp_buffer[BUFFER_SIZE];

    std::cout << "Waiting for UDP packets on " << SERVER << ":" << PORT << "..." << std::endl;

    while (true) {
        sender_len = sizeof(sender);
        received_bytes = recvfrom(s, temp_buffer, BUFFER_SIZE - 1, 0, (sockaddr*)&sender, &sender_len);
        
        if (received_bytes < 0) {
            std::cerr << "recvfrom failed with error: " << strerror(errno) << std::endl;
            break;
        }

        if (received_bytes > 0) {
            std::lock_guard<std::mutex> lock(g_buffer_mutex);
            // Dynamic/Safe copy into the target buffer
            std::memcpy(dest_buffer, temp_buffer, received_bytes);
            dest_buffer[received_bytes] = '\0'; // Null-termination si chaîne de texte
        }

        char ip_str[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &sender.sin_addr, ip_str, INET_ADDRSTRLEN);
	    ProcessPacket(temp_buffer,received_bytes);
        //std::cout << "Received " << received_bytes << " bytes from "
        //          << ip_str << ":" << ntohs(sender.sin_port) << std::endl;
    }

    return 0;
}

int main() {
    if (InitSocket() == 0) {
        ReceiveData(buffer);
    }
    CloseSocket();
    return 0;
}
