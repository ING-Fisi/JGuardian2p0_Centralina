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
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQDLyUYj9ccM0APP
VMg5Gl5Y5s3YtH6gYknyGW8NJ5qy/yE5IvBnrEY3fa3oFeWo31xietiscf5sgr9G
MDnn2/fWjWQegiqgJ/VpD3e5GEP59vgZUvyYvxf2VjTZw2bedm/l61F1XY8lLiNX
KAB6xnAP1QP+InBh0QbFzk8py6O3Ry6xwiD3zL7KxfXH4cGNNX37bRz2ctVmsvj1
9FTAkb92M8yK8QriJc4r+jN9DT2DHZBN03CmyH+AS3cAAAbN0w4qwFZSwyQKrlUE
kSyuvd1ptZU/DYaOPeLfOpS6akWI42K78AdfeAcBBXZdFn7+D028dYOIvUh5YkHc
UqdLyI2/AgMBAAECggEAP7Y2LSD2se1I+6W0kZHKZH4IZlOL8UW5e6zy+Mhkh8jX
EL95LNiB/XBYEiLicekfP5TLsCJVmoRIG8ARIom1kwkSf61PeVH02nthAWfyPLC3
gWdeHL1F1xi9nkWGoE+kDVyEU67EBapGl0Wk3L20pGaDQI1w2EwbE3W8b0NA9JgI
N+wFZkhNudd76YFN/vr2tHbEG3opaE61uZxiASDygZ/BpP3Bh0w6gMFE7Mnp6MkJ
k+TU5lds7r7D2eCTXLv3y2W0ObplG888f8xWO8c+A0JZYa7+rgBIpW1em1YoA+AE
y/aVHsnlBOBRSQ9410zggMdkSbXQWkzy3Ug9SEYHCQKBgQDtK7+ddKxlLt20vPpC
bJzPcuoj9O8q7pavhZB2bo0xJQ6flcW59yPiughXjnmmLg6GY4yXdmh87RudXhgh
b2P46PNpSKL8brhN6HqsctV3p3teebF4VazeunOPgP2VaCcvFwArG8nATQ7esUFl
PIIkFBdaU1gGPUD0dwxvps5ySQKBgQDb9wRT3jZ7wPzHZJXA1K6gInP8KFyXenbU
+5fK/EbkaEsvlaos/YCAQFOuI9QvBzVBA/QW4H7a1cKDG7mqF65tpIk0sDwLOEcp
SYTUoYRos3k1PW/Ktv7ra9aIEtOhLZwqGVQGgK1in8fpf05dRXZmlwiOXEHrB7gp
Wmpf8b//xwKBgFrHnQ9qwjX0i14L24qjQh5RcPeUYBtBuaGzcQkz5Y1DDubckBNP
WogFBv5khYGrLVoZLo4m/3WZ2DES/A+IMG7s04agC+qtgpQngRUS20xyadFOqTRT
LtkN6v+psuaGOEFY/3KAr2eQ1zk8Bbj3QSUIH6wuLIou1fb8vmDaKzkpAoGBAMQZ
EbibMENfp3szRvZkJVIJpRE2AmXg/bOeoJKMGb9i4zSG3vHBBiBQOMnUk0Nhz64o
kiEa/rylOQWdYAYtmomQ1+kq/DycbYR3UH4niF23MuWt4c39GoJS3yzsa9MTUFeP
wQMTEIAOJjEaF4i7dnS7TRttUC7x8NKdEpx6b0rdAoGAWPRVahIMPxymQDKDvBPy
ecTkMmBlZUWDQBIo6WfFSRHW10z56vBW7/43tKbkHP/ADCE93yM4UakTGE5yuoLs
xTDv4+DD/0QaCRNZrN1M5h+iugf3MKvO3Ck6vMhJxiZHtSz8Aau1FcOMlZoQUhKM
0fa0mFvKeJED4UMwaVGLVJ8=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAy8lGI/XHDNADz1TIORpe
WObN2LR+oGJJ8hlvDSeasv8hOSLwZ6xGN32t6BXlqN9cYnrYrHH+bIK/RjA559v3
1o1kHoIqoCf1aQ93uRhD+fb4GVL8mL8X9lY02cNm3nZv5etRdV2PJS4jVygAesZw
D9UD/iJwYdEGxc5PKcujt0cuscIg98y+ysX1x+HBjTV9+20c9nLVZrL49fRUwJG/
djPMivEK4iXOK/ozfQ09gx2QTdNwpsh/gEt3AAAGzdMOKsBWUsMkCq5VBJEsrr3d
abWVPw2Gjj3i3zqUumpFiONiu/AHX3gHAQV2XRZ+/g9NvHWDiL1IeWJB3FKnS8iN
vwIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
