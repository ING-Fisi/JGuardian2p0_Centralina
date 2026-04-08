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
MIIEvAIBADANBgkqhkiG9w0BAQEFAASCBKYwggSiAgEAAoIBAQC+H2oYSYDHaKcD
BdGw2QmSX+gFqxCIYKydatCFc2GJ4irNpTLyRsLSjIwj65+LgYIKFa9OjlKGKpi1
BAhleJKg19N4BCaDmOH/7lbTxMFd/XMU6ImyrLlBP1AEG0Ym/sDqODIyfJ+xpfIe
EzVCqEdYMGkyWMiK7RUeIcDLpx3krPIM7nyOXAf1I8633QXlEPvs8a7CCQG+Qzrv
HP42UO8w1lBvpIEMI5sQAyw/r/eWrvtMDj2wqWEuKBBS26dmrpBfYXXkbLY/bqw0
CmBpbmNThy9ko1OP8ocjWxRdm6PlEtfj3IQVFcjxq0UxT/sMVtLtQVw3m+M31b44
Wsl2C1D3AgMBAAECggEADg1sXhcwuYx2q7aGZTfliTglgiW+txXOLGR0vShmETby
Svjm5xlr1Pwmb5E+3aTY473ukzPZzajgWKDPrhBXZiQNsVU9M4TdT3liWYy1bikJ
lIYLh3VUzAnN9D+/06oIwEcfDrQ/aXYGi0qIKUEe5NnPLLV7PSmA4hVElsjnYLt3
GWwhZClj1RZr3Zm5IBbobqmsiUx7y1LMBa4PrdN8mBAOnyDPACILHOprYz9HckdC
xcaQktvvduxAW47CNVdze5/ZU7X3g8OSrPAYrk5rDam0a2mS6yhsPeIJbJT9rdGT
MGJFGeM1CIPFACfFf6jKZKYKv69amTScNF9Od+Wf4QKBgQDXlJWrcrTqSgU7Ktfs
of37dFDBegJR2EdA4mGyJdJ+//Sms+01dnjxaR69cIZ+0ebt7kPrAsAmrFP6oR5g
bpLcm8J2DKJtChz62qIINMobHXd5nm/rvvNSPM9glgkxg+ZHWq6aWLayCJBeMeQg
lW5+GI56uILyD+9KLZcZpbFeKwKBgQDhxOmvew59FpnFBCm8yU8CtqrnoMIjHoBY
TpOxwGtI5SrgGt/FTHf3tj5CihsqeFMYTd1vkLYoz2z2NNnvBfj9YO9Hh39ID1Dt
/iZNuGOF7zQr4qJD1ymEeY58rad3hBgBh2k8mDTeD1NDzen4FwY9tnI5xL8wi4Jj
gFN/PCh+ZQKBgCt/ED+6ciQ/cRTCDTTyblNY4Z5X5rXqxF2kD4ApP3JeZFdqQDck
Qzy6L/ibBpf58/UXuN5m/KwQ4xTTg1SDmuAmETNOU0ta2gQHLuAm/oxAAsYoIH7Z
VTDHkjPzscEq0sCc3FPKCHqdXbuTp2qnm9aXT9AVAF6ktmwqDK2hD8tnAoGARJob
EBFqY6QccXtEW3MoKQDsiZmVpCo+gZbO1jJL50iLcLF50W/c/E5KONnSS2NojHgM
kzv7vgbZay7AEhtUf1mXG7sWeAT/aHHTncYrp6T5y2QAPnEA0ppFK6lwu6ZNzRki
ZyEw31D00iOdtp74bIQlzVv1ZIDfy/BQbtcOzukCgYA4d3K1O5+slXl8tcqA0ALW
ogtkLGotDVw1G/YMpFb+osrbBbOKH3jfoV8XW4dwXwD+ojH+rjMVbaqj9CD6McC7
A5ogCH3uSaNwFFQwzty3zo/qoIKUf0CywI/7z+rcd1w9KZ0m3cTYGBChHDa+Ftfe
f/lTbwCGQLYUaeeSmp/jQw==
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAvh9qGEmAx2inAwXRsNkJ
kl/oBasQiGCsnWrQhXNhieIqzaUy8kbC0oyMI+ufi4GCChWvTo5ShiqYtQQIZXiS
oNfTeAQmg5jh/+5W08TBXf1zFOiJsqy5QT9QBBtGJv7A6jgyMnyfsaXyHhM1QqhH
WDBpMljIiu0VHiHAy6cd5KzyDO58jlwH9SPOt90F5RD77PGuwgkBvkM67xz+NlDv
MNZQb6SBDCObEAMsP6/3lq77TA49sKlhLigQUtunZq6QX2F15Gy2P26sNApgaW5j
U4cvZKNTj/KHI1sUXZuj5RLX49yEFRXI8atFMU/7DFbS7UFcN5vjN9W+OFrJdgtQ
9wIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
