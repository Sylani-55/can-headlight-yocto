# 🚘 CAN Headlight Control | Embedded Linux & Yocto

<p align="center">
  <img src="assets/can-headlight-banner.png" alt="CAN Headlight Control - Automotive Embedded Systems" width="100%">
</p>

<p align="center">
  <strong>A C++ based CAN communication project demonstrating automotive headlight control using Linux SocketCAN and the Yocto Project.</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" />
  <img src="https://img.shields.io/badge/Platform-Embedded%20Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black" />
  <img src="https://img.shields.io/badge/Build-Yocto%20%7C%20BitBake-orange?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Virtualization-QEMU-0078D4?style=for-the-badge" />
</p>

---

## ⚙️ 1. Project Overview

This project implements a simple CAN-based automotive headlight control system using two C++ applications:

- **CAN Controller:** Sends commands over a CAN interface.
- **Headlight ECU:** Receives CAN messages and changes the headlight state based on the received command.

The applications are packaged into an embedded Linux image using custom Yocto BitBake recipes.

The goal is to understand how embedded C++ applications, Linux CAN communication, kernel configuration and Yocto image generation work together in an automotive-oriented development workflow.

## 🏗️ 2. System Architecture

```mermaid
flowchart TD
    A["CAN Controller<br/>C++ Application"] -->|"CAN Message<br/>ID: 0x100"| B["Linux SocketCAN<br/>vcan0"]
    B --> C["Headlight ECU<br/>C++ Application"]
    C --> D{"Received Command"}
    D -->|"0x01"| E["Headlight ON"]
    D -->|"0x00"| F["Headlight OFF"]
```

### CAN Message Specification

| Parameter | Value |
|:---|:---|
| Communication Protocol | CAN |
| Linux Interface | `vcan0` |
| CAN Identifier | `0x100` |
| Command `0x01` | Headlight ON |
| Command `0x00` | Headlight OFF |
| Example Unknown Command | `0x05` |

## 🧰 3. Technologies & Tools

| Technology | Purpose |
|:---|:---|
| C++ | CAN Controller and Headlight ECU |
| Linux SocketCAN | CAN communication |
| Virtual CAN (`vcan`) | CAN testing without physical CAN hardware |
| Yocto Project / Poky | Embedded Linux image generation |
| BitBake | Application packaging and build automation |
| Linux Kernel Configuration | CAN kernel options |
| Docker | Application containerization and communication testing |
| QEMU | Virtual embedded Linux testing |

## 📁 4. Repository Structure

```text
meta-can-headlight/
│
├── .gitignore
├── COPYING.MIT
├── README.md
│
├── conf/
│   └── layer.conf
│
├── recipes-apps/
│   ├── can-controller/
│   │   ├── files/
│   │   │   └── can_controller.cpp
│   │   └── can-controller_1.0.bb
│   │
│   └── headlight-ecu/
│       ├── files/
│       │   └── headlight_ecu.cpp
│       └── headlight-ecu_1.0.bb
│
└── recipes-kernel/
    └── linux/
        ├── files/
        │   └── can.cfg
        └── linux-yocto_%.bbappend
```

## 🔧 5. Yocto Integration

A custom Yocto layer named `meta-can-headlight` is used to package the two C++ applications.

### Application Recipes

Two BitBake recipes are included:

- `headlight-ecu_1.0.bb`
- `can-controller_1.0.bb`

Each recipe:
1. Fetches its corresponding C++ source file from the layer.
2. Compiles the application using the Yocto cross-compiler.
3. Installs the resulting executable into `/usr/bin`.

### Kernel Configuration

The layer includes a CAN configuration fragment:

`recipes-kernel/linux/files/can.cfg`

```text
CONFIG_CAN=y
CONFIG_CAN_RAW=y
CONFIG_CAN_DEV=y
CONFIG_CAN_VCAN=y
```

The `linux-yocto_%.bbappend` recipe adds this configuration fragment to the Linux kernel build.

## 🚀 6. Build Instructions

**Yocto configuration:** Scarthgap  
**Target machine:** QEMU x86-64 (`qemux86-64`)  
**Image:** `core-image-minimal`

### Step 1: Initialize the Yocto environment

From the Yocto workspace:

```bash
cd ~/YoctoPractice

source poky/oe-init-build-env build
```

### Step 2: Add the custom layer

```bash
bitbake-layers add-layer ../meta-can-headlight
```

### Step 3: Configure the build

Edit:

`build/conf/local.conf`

Set the target machine and install the applications:

```conf
MACHINE = "qemux86-64"
DISTRO ?= "poky"

IMAGE_INSTALL:append = " headlight-ecu can-controller iproute2"
```

### Step 4: Build the image

```bash
bitbake core-image-minimal
```

### Step 5: Launch using QEMU

```bash
runqemu qemux86-64
```

The generated image is intended to run in a virtual QEMU x86-64 environment.

## 🧪 7. Testing & Validation

The following development activities have been performed:

| Test / Activity | Status |
|:---|:---|
| Native C++ CAN application testing | Completed |
| Virtual CAN (`vcan0`) communication | Completed |
| CAN Controller and ECU ON/OFF testing | Completed |
| Docker application packaging | Completed |
| Docker container CAN communication | Completed |
| Yocto image generation for QEMU x86-64 | Completed |
| QEMU image testing | Completed |
| CAN runtime validation inside QEMU | Future work |
| NXP GoldBox2 hardware validation | Not yet performed |
| Physical CAN hardware validation | Not yet performed |

**Validation scope:** The Yocto image was built for QEMU x86-64 and tested in the virtual environment. Native virtual CAN and Docker communication tests were performed separately. Successful CAN runtime communication inside QEMU is not yet claimed.

## 🔭 8. Future Improvements

- Validate CAN communication inside the QEMU environment.
- Integrate the application with NXP GoldBox2.
- Explore SOAFEE-compatible application deployment.
- Investigate Embedded Linux and Yocto integration with automotive middleware.
- Implement application startup and service management.
- Extend the project towards physical CAN hardware testing.

## 🎯 9. Project Objective

The objective is to gain practical experience in:

- Embedded C++ application development.
- Linux SocketCAN communication.
- Yocto custom layer development.
- BitBake application recipes.
- Linux kernel configuration.
- Containerized application deployment.
- QEMU-based embedded Linux testing.

## 👨‍💻 10. Author

**Syed Mohammed Sylani**

Electrical and Electronics Engineering graduate interested in Embedded Software Engineering, Automotive Software and Linux-based systems.

Currently exploring Embedded C++, Linux, Yocto, CAN communication and SOAFEE architecture.

<p>
  <a href="https://github.com/Sylani-55">
    <img src="https://img.shields.io/badge/GitHub-Sylani--55-181717?style=for-the-badge&logo=github" />
  </a>
</p>

**Areas of Interest:** Embedded C++ | Linux | Yocto | Automotive Software | SOAFEE

---

<p align="center">
  <strong>Built to learn. Engineered to understand. Driven by embedded systems.</strong>
</p>
