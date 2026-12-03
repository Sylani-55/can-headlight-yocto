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

    // STEP 1: Create a CAN socket
    int can_socket = socket(PF_CAN, SOCK_RAW, CAN_RAW);

    if (can_socket < 0) {
        perror("Socket creation failed");
        return 1;
    }

    cout<< "CAN socket created successfully!" << endl;

    // STEP 2: Get the interface of vcan0
    struct ifreq ifr{};

    strncpy(ifr.ifr_name, "vcan0", IFNAMSIZ - 1);

    if (ioctl(can_socket, SIOCGIFINDEX, &ifr) < 0) {
        perror("Getting interface index failed");
        close(can_socket);
        return 1;
    }

    // STEP 3: Prepeare CAN address
    struct sockaddr_can addr{};

    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;

    // STEP 4: Bind socket to vcan0
    if(bind(can_socket, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Binding socket failed");
        close(can_socket);
        return 1;
    }

    cout<<"CAN socket successfully connected to vcan0!"<<endl;

    cout<<"Waiting for CAN messages..."<<endl;

    struct can_frame frame{};

    while(true) {
        int bytes_read = read(can_socket, &frame, sizeof(frame));

        if (bytes_read < 0) {
            perror("CAN read failed");
            break;
        }

        if(bytes_read < sizeof(struct can_frame)) {
            cerr << "Incomplete CAN frame received" <<endl;
            continue;
        }

        if(frame.can_id == 0x100) {
            cout<< "Headlight ECU message received!" <<endl;

            cout<< "Data Length: " << dec << (int)frame.can_dlc <<endl;

            if (frame.can_dlc > 0) {
                cout<< "Data: 0x" << hex << (int)frame.data[0] <<endl;
                if(frame.data[0] == 0x01) {
                    cout<< "HEADLIGHT ON!" <<endl;
                }else if(frame.data[0] == 0x00) {
                    cout<< "HEADLIGHT OFF!" <<endl;
                }else {
                    cout<< "Unknown headlight command! "<<endl;
                }
            }else {
                cout<< "Empty CAN message!" <<endl;
            }
        }else {
            cout<< "Message ignored. Not for Headlight ECU." << endl;
        }

    }
    close(can_socket);
    return 0;
}