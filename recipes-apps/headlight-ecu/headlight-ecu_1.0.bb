SUMMARY = "CAN Headlight ECU Application"
DESCRIPTION = "A C++ application that receives CAN messages and controls headlight state"
LICENSE = "CLOSED"

SRC_URI = "file://headlight_ecu.cpp"

S = "${WORKDIR}"

do_compile() {
    ${CXX} ${CXXFLAGS} ${LDFLAGS} headlight_ecu.cpp -o headlight-ecu
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 headlight-ecu ${D}${bindir}/headlight-ecu
}
