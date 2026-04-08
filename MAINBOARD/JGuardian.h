#ifndef JGUARDIAN_H
#define JGUARDIAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include "MQTTAsync.h"
#include <iostream>
#include <curl/curl.h>

#include <stdbool.h>
#include <vector>
#include <stdint.h>
#include <signal.h>
#include <errno.h>
#include <getopt.h>
#include <inttypes.h>
#include <sys/time.h>
#include "gpio.h"
#include "Logger.h"

#include <arpa/inet.h>
#include <cerrno>
#include <ifaddrs.h>
#include <iostream>
#include <net/if.h>
#include <sysexits.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <toml++/toml.hpp>
#include <sys/reboot.h>


std::string rsa_priv_key = R"(-----BEGIN PRIVATE KEY-----
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQCfcMk0XbPA4N+C
0oUVeqrOawPB/PPxPvrbQHLhadT8wjhZ7z7CIHV6thCaY4OdC64pbwLuobEh1dRs
8HEo0dFEptAknTzVTd8X6TlNFMPLFEVfqxrrGIi+yjLFQUmDHXQOD3PzqQ2fgokl
z7MZDCjlitRI+624lQeKLuYdigR8zYZSM8WffU8oU1ImITA2ptDoFeC4eNH5j7q1
cNTNMkJf6dR0IQi7IRd3O2lmvdPeboRPvRVnCAk7gzOa9C0dNuajsR0vPxrIZttt
bLzjITLZEOT3a6cryNt82BuFKy/3ntzpzpJkuehe7nuY0XGh/m1WS9b1K704B+Ko
D0DB2nNvAgMBAAECggEAE/LLlHFeKnVi4akEnPxdCeMvyYH5j3yJbGHdkxW9CpF4
9XT5OCv8Jt9H/S5oQCo+9Ht+4BZ7kA0t58y+4RQ8skc2EZlZYXgTFUMejTtaMpAV
t0je3v08gV/RBwcKczd91r3Y4b/hWXdpQMGCL1HAfX+83GjI19L66i9rUSonMj9e
IESC7cG1O0KOsGxQeOhL48Cj7aVjL709ffq+6PKFvfHJx9/5oomvvZ1zs+cz7ihj
KeRFgJwRS7TtIGJiFFibYpP/ocnlKM5piPmyUnF6F9//Ealct9fREf77GCSak+3S
91XTpSHRFWdc48s2g8YfQhcxA4yDgV/+BkhV/WJZUQKBgQDE8qsjNah1kzaROhsB
JQaMqKQ9vWNTNNE64tJn9lCj/xO36sb5g0Ejimg4Ssb8qJUO5NSqjE5O3N3F3cQK
YwSSerel5Z+gn27OqO+Uu+H5ryANLLsWsWpFHfu4S/xLt0r9Cjsgp/yYwbpQKFi/
t3QJlem56rx3M38OnXjSLH80mQKBgQDPPyChwoKCvNeXO4BynQC5baT+kC8/RZw2
L9YwXSin2CqdJ+YG8GvVhF1YInC2AusenXjScDFbzHFY4l3RZ9iRJjcO2a4UaRFz
81Vp9lyLLiRz4AgAfeQhvE2XYQfChs/FsegK9bFOGSLn5LwEptLaIlG4IgVm8t5p
rIoUsnblRwKBgQCPvrJL84jtr7G/E5LMJhL+rMObUFRjUYR4nz6EpJG88JqavN/X
EwaDAy0IEQPlOsH4aeoSRG+PPcMb/L1t+1FF/A14Jv14BYWhjkm2296WF0ykcQZo
DLuMkNK9c7BELxarU0FOl21UrOjoQlpsK2Ck8mbxzDMcKVjN+P9LHzEE2QKBgEK/
DxBp58SZc0nWtQi0vg36XSBLaZwUHDprb61F45kjCp5wwinL9r7ekX2YIfrMt9K1
XrtPvOXW006QIS0XJ+2fhC35N5KFQES6wvCMksOUidLz/T/DS9z9m3O8oVYqOvJt
2NDmzkLb350V0uQgoln0oaMO+fRtFeqs0g/WZmpzAoGAa82DRVGHgmDZsGi+dI9O
Mppd6UUVtafXXOB3mo5XlsA0500qCQyW3YEORpJEdYaPVezlF+iq1RyUO7UGGOdo
7zuIzUI+2ShK31ehiqvNr2ARHL50s3asiOCja4GDnEKaBbPOIRB+FPvdPmZM+EAu
dqDMLNER0McmKDickCTIzCk=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAn3DJNF2zwODfgtKFFXqq
zmsDwfzz8T7620By4WnU/MI4We8+wiB1erYQmmODnQuuKW8C7qGxIdXUbPBxKNHR
RKbQJJ081U3fF+k5TRTDyxRFX6sa6xiIvsoyxUFJgx10Dg9z86kNn4KJJc+zGQwo
5YrUSPutuJUHii7mHYoEfM2GUjPFn31PKFNSJiEwNqbQ6BXguHjR+Y+6tXDUzTJC
X+nUdCEIuyEXdztpZr3T3m6ET70VZwgJO4MzmvQtHTbmo7EdLz8ayGbbbWy84yEy
2RDk92unK8jbfNgbhSsv957c6c6SZLnoXu57mNFxof5tVkvW9Su9OAfiqA9Awdpz
bwIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
