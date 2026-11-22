#pragma once
#include <winsock.h>
//#include <ws2tcpip.h>
#include <string.h>
#include <iostream>
//#include <stdlib.h>
//#include <stdio.h>
#pragma comment(lib, "Ws2_32.lib")
#define BUFFERSIZE 1024

#define _WINSOCK_DEPRECATED_NO_WARNINGS
#pragma warning(disable:4996)
using namespace std;
struct udp_data_send
{
    double init_pos_x;
    double init_pos_y;
    double init_pos_z;
    double init_vel_x;
    double init_vel_y;
    double init_vel_z;
    double init_euler_ang_x;
    double init_euler_ang_y;
    double init_euler_ang_z;
    int Crash_state;
};
struct udp_data_receive
{
    double pos_x;
    double pos_y;
    double pos_z;
    double vel_x;
    double vel_y;
    double vel_z;
    double euler_ang_x;
    double euler_ang_y;
    double euler_ang_z;
    int decompositon_flag;
};

class UDPlinkxd
{
private:
    int len;
    SOCKET serSockeClient;
    sockaddr_in remoteAddrClient;
public:
    UDPlinkxd()
    {
        Startup();
        len = sizeof(SOCKADDR);
    }

    inline  void Startup(void)
    {
#ifdef _WIN32
        WSADATA wsa_data;
        if (WSAStartup(MAKEWORD(2, 2), &wsa_data) == -1)
        {
            return;
        }
        if (LOBYTE(wsa_data.wVersion) != 2 || HIBYTE(wsa_data.wVersion) != 2)
        {
            WSACleanup();
            return;
        }
#endif
    }

    int InitClient(string localIp, int localPort,string remoteIp, int remotePort) // 远程目标参数
    {
        serSockeClient = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (serSockeClient == INVALID_SOCKET)
        {
            cout << "Socket creation failed: " << WSAGetLastError() << endl;
            return 0;
        }
        // 绑定到本地地址（必须的，否则无法接收）
        sockaddr_in localAddr;
        localAddr.sin_family = AF_INET;
        localAddr.sin_port = htons(localPort);

        if (localIp == "0.0.0.0" || localIp == "ANY")
        {
            localAddr.sin_addr.s_addr = htonl(INADDR_ANY);
        }
        else
        {
            localAddr.sin_addr.s_addr = inet_addr(localIp.c_str());
        }

        if (::bind(serSockeClient, (sockaddr*)&localAddr, sizeof(localAddr)) == SOCKET_ERROR)
        {
			cout << "Bind failed: " << WSAGetLastError() << endl;
            closesocket(serSockeClient);
            return 0;
        }
        //cout << "Bound to local address: " << localIp << ":" << localPort << endl;

        remoteAddrClient.sin_family = AF_INET;
        remoteAddrClient.sin_port = htons(remotePort);
        remoteAddrClient.sin_addr.s_addr = inet_addr(remoteIp.c_str());

        if (remoteAddrClient.sin_addr.s_addr == INADDR_NONE)
        {
            cerr << "Invalid remote IP address: " << remoteIp << endl;
        }

        //cout << "Remote target set to: " << remoteIp << ":" << remotePort << endl;

        return 1;
    }

    int	UDPSendClient(char* buf, int size)
    {
        int nAddlen = sizeof(remoteAddrClient);
        sendto(serSockeClient, buf, size, 0, (sockaddr*)&remoteAddrClient, nAddlen);//发送
        return 0;
    }
    int	UDPSendClient(const std::string& message)
    {
        int nAddlen = sizeof(remoteAddrClient);
        int ret = sendto(serSockeClient, message.c_str(), static_cast<int>(message.size()), 0, (sockaddr*)&remoteAddrClient, nAddlen);//发送
        return (ret == SOCKET_ERROR) ? -1 : 0;
    }
    int UDPSendDoubleArray(double* data, int count, bool needConvertEndian = false)
    {
        if (count <= 0 || data == nullptr) {
            return -1;
        }

        int totalSize = count * sizeof(double);

        if (!needConvertEndian) {
            // 如果不需要字节序转换，直接发送
            return UDPSendClient((char*)data, totalSize);
        }

        // 需要字节序转换（如果发送方和接收方字节序不同）
        char* buffer = new char[totalSize];

        for (int i = 0; i < count; i++) {
            // 将每个 double 的字节序进行转换
            uint64_t temp;
            memcpy(&temp, &data[i], sizeof(double));

            // 字节序转换（假设是从小端转大端）
            //temp = htonll(temp); // 需要自己实现或使用系统相关的64位转换函数

            // 复制到缓冲区
            memcpy(buffer + i * sizeof(double), &temp, sizeof(double));
        }

        int result = UDPSendClient(buffer, totalSize);
        delete[] buffer;

        return result;
    }
    //发送结构体数据
    int	UDPSendStructClient(udp_data_send &data)
    {
        /*Json j;
        j["init_pos_x"] = data.init_pos_x;
        j["init_pos_y"] = data.init_pos_y;
        j["init_pos_z"] = data.init_pos_z;
        j["init_vel_x"] = data.init_vel_x;
        j["init_vel_y"] = data.init_vel_y;
        j["init_vel_z"] = data.init_vel_z;
        j["init_euler_ang_x"] = data.init_euler_ang_x;
        j["init_euler_ang_y"] = data.init_euler_ang_y;
        j["init_euler_ang_z"] = data.init_euler_ang_z;
        j["Crash_state"] = data.Crash_state;*/

        //std::string json_str = j.dump();

        //return UDPSendClient(json_str);
        /*data.init_pos_x = 108.85;
        data.init_pos_y = 34.1943;
        data.init_pos_z = 500;
        data.init_vel_x = 18.9225;
        data.init_vel_y = -46.2811;
        data.init_vel_z = 0;
        data.init_euler_ang_x = 0;
        data.init_euler_ang_y = 0;
        data.init_euler_ang_z = 292.238;
        data.Crash_state = 0;*/
        //data = {108.85,34.1943,500,18.9225,-46.2811,0,0,0,292.238,0};
        std::ostringstream oss;
        oss << data.init_pos_x << ","
            << data.init_pos_y << ","
            << data.init_pos_z << ","
            << data.init_vel_x << ","
            << data.init_vel_y << ","
            << data.init_vel_z << ","
            << data.init_euler_ang_x << ","
            << data.init_euler_ang_y << ","
            << data.init_euler_ang_z << ","
            << data.Crash_state;

        std::string message = oss.str();
        return UDPSendClient(message);
    }

    int	UDPRecvClient(char* buf, int bufSize)
    {
		if (serSockeClient == INVALID_SOCKET || !buf || bufSize <= 0)
        {
            return -1;
        }
        u_long mode = 1;  //0阻塞模式
        ioctlsocket(serSockeClient, FIONBIO, &mode);

        sockaddr_in senderAddr;
        int addrLen = sizeof(senderAddr);
        int ret = recvfrom(serSockeClient, buf, bufSize, 0,(sockaddr*)&senderAddr, &addrLen);

		if (ret == SOCKET_ERROR)
		{
			int err = WSAGetLastError();
			if (err == WSAEWOULDBLOCK)
				return 0;
			return -1;
		}
        return ret;
    }
    // 接收UDP数据并解析为结构体
    int ReceiveUDPData(udp_data_receive& out_data)
    {
        char buffer[BUFFERSIZE];
        int ret = UDPRecvClient(buffer, sizeof(udp_data_receive));

        if (ret > 0 && ret == sizeof(udp_data_receive))
        {
            memcpy(&out_data, buffer, sizeof(udp_data_receive));
            return ret;
        }
        return -1;
    }

};

