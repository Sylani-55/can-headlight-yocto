
#include<iostream>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>
#include <cstring>
#include <cstdio>

using namespace std;

int main() {

    int can_socket = socket(PF_CAN, SOCK_RAW, CAN_RAW);

    if (can_socket < 0) {
        perror("Socket creation failed");
        return 1;
    }

    struct ifreq ifr{};
    strncpy(ifr.ifr_name, "vcan0", IFNAMSIZ - 1);

    if (ioctl(can_socket, SIOCGIFINDEX, &ifr) < 0) {
        perror("Getting interface index failed");
        close(can_socket);
        return 1;
    }

    struct sockaddr_can addr{};
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;

    if (bind(can_socket, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Binding socket failed");
        close(can_socket);
        return 1;
    }

    cout << "CAN Controller successfully connected to vcan0!" << endl;

    int command;

    while (true) {

        cout << "\nEnter command (1 = ON, 0 = OFF, -1 = Quit): ";
        cin >> command;

        if (command == -1) {
            cout << "Exiting CAN Controller..." << endl;
            break;
        }

        if (command != 0 && command != 1) {
            cout << "Invalid command!" << endl;
            continue;
        }

        // Create CAN frame
        struct can_frame frame{};

        frame.can_id = 0x100;
        frame.can_dlc = 1;

        if (command == 1) {
            frame.data[0] = 0x01;
        }
        else {
            frame.data[0] = 0x00;
        }

        // Send CAN frame
        int bytes_sent = write(can_socket, &frame, sizeof(frame));

        if (bytes_sent != sizeof(frame)) {
            perror("CAN write failed");
            close(can_socket);
            return 1;
        }

        if (command == 1) {
            cout << "Headlight ON command sent!" << endl;
        }
        else {
            cout << "Headlight OFF command sent!" << endl;
        }
    }

    close(can_socket);
    return 0;
}
