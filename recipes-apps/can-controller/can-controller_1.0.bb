SUMMARY = "CAN Headlight Controller Application"
DESCRIPTION = "A C++ application that sends CAN commands to control the headlight"
LICENSE = "CLOSED"

SRC_URI = "file://can_controller.cpp"

S = "${WORKDIR}"

do_compile() {
    ${CXX} ${CXXFLAGS} ${LDFLAGS} can_controller.cpp -o can-controller
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 can-controller ${D}${bindir}/can-controller
}
