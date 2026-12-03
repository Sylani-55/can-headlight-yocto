# CAN Headlight Control – Yocto Layer

A beginner-friendly embedded Linux project demonstrating CAN-based headlight control using C++ applications and the Yocto Project.

## 1. Project Overview

This project implements a simple CAN-based headlight control system.

A CAN controller sends commands to a Headlight ECU. The ECU receives CAN messages and changes the headlight state based on the received command.

The custom Yocto layer packages both C++ applications into an embedded Linux image.

## 2. Architecture

```text
CAN Controller
      |
      | CAN message (ID: 0x100)
      |
      v
Headlight ECU
      |
      v
Headlight ON / OFF
```

### CAN Message Format

| Parameter | Value |
|---|---|
| CAN Interface | vcan0 |
| CAN ID | 0x100 |
| Command 0x01 | Headlight ON |
| Command 0x00 | Headlight OFF |

## 3. Technologies Used

- C++ – CAN controller and ECU applications
- Linux SocketCAN – CAN communication
- Yocto Project / Poky – Embedded Linux image creation
- BitBake – Application recipes and build automation
- QEMU – Virtual machine testing
- Linux kernel configuration fragment – CAN support configuration

## 4. Yocto Layer Structure

```text
meta-can-headlight/
├── conf/
│   └── layer.conf
├── recipes-apps/
│   ├── can-controller/
│   │   ├── files/
│   │   │   └── can_controller.cpp
│   │   └── can-controller_1.0.bb
│   └── headlight-ecu/
│       ├── files/
│       │   └── headlight_ecu.cpp
│       └── headlight-ecu_1.0.bb
├── recipes-kernel/
│   └── linux/
│       ├── files/
│       │   └── can.cfg
│       └── linux-yocto_%.bbappend
├── COPYING.MIT
└── README
```

## 5. Building the Image

The layer is intended for the Yocto Scarthgap release.

From the Yocto workspace:

```bash
cd ~/YoctoPractice
source poky/oe-init-build-env build
```

Add the custom layer:

```bash
bitbake-layers add-layer ../meta-can-headlight
```

Configure `build/conf/local.conf` for QEMU:

```conf
MACHINE = "qemux86-64"
DISTRO ?= "poky"

IMAGE_INSTALL:append = " headlight-ecu can-controller iproute2"
```

Build the image:

```bash
bitbake core-image-minimal
```

Launch the QEMU image:

```bash
runqemu qemux86-64
```

The required BSP and layer dependencies must be available in the Yocto workspace.

## 6. Testing and Validation

The project development included:

- Native C++ CAN application testing using a virtual CAN interface.
- Sending and receiving CAN messages between the controller and ECU.
- Docker-based application packaging and communication testing.
- Yocto image generation for the QEMU x86-64 target.
- QEMU testing of the generated embedded Linux image.

The QEMU target is x86-64. Physical automotive hardware validation on an NXP GoldBox2 or Raspberry Pi is not claimed.

## 7. Future Improvements

- Validate CAN communication inside the QEMU environment.
- Integrate and validate the application on NXP GoldBox2.
- Explore SOAFEE-compatible application deployment.
- Improve application startup and service management.

## 8. Project Goal

The goal is to understand how embedded C++ applications, Linux CAN communication, Yocto recipes, and embedded Linux images fit together in an automotive-oriented development workflow.

## 9. Author

**Syed Mohammed Sylani**

Electrical and Electronics Engineering graduate, interested in Embedded Software Engineering, C++, Linux, and Automotive Software Development.

Currently exploring embedded Linux development, Yocto, CAN communication, and SOAFEE architecture.

- **GitHub:** [Sylani-55](https://github.com/Sylani-55)
- **Focus Areas:** Embedded C++, Linux, Yocto, Automotive Software
