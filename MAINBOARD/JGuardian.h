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

#ifdef CUNEO_1


std::string rsa_priv_key = R"(-----BEGIN PRIVATE KEY-----
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQDCUokYWOxcgqlL
wcO52pXerC502TrtKbD0GA/LDwePEzwc/FZHnMyX9614KwEzlEwb4qroaC/ydF49
BrLiCWH+W6u7MTFFAJqZBpwnaXEwAEu6NQ/JOejr3Cv1szLbCklCuM/mp6VyK9w4
Ze/4kxx1gTugWLRg+FiY/PR9pZ+Ur6D6oXGuzvrMeeQM+S03VTokPwhon3w54BsG
qDJ7tdctza6NFyfVApxCrkLGMOvZXMmmJygPVPxCtw5nA9VW0MWYE/JdgoxxYIU1
ZVp2/hmVsJrSk6TfB+WMk8iTDzIHEUHnQkT653f3PkUdkvXuSeWbcXLonTRL4uKz
mwRJwDypAgMBAAECggEAChwEIN2jck6j4xqSBa2/BUYc5pxUifkUySYlUDGYeZON
GY7xKCmapT9P6YQHPHk3Gm5I6O1erTTroC4kiUjmrbZ0MTlmcEoPQO3MmupL5qzl
Q6s2Boh6OycJrG8lsqqO1CdMPZo0K8PnYZHAEcUJgn12LinfPHo/Fbp3N8AxlKkV
LFxft6ASIuGG6f3EebEuXbhz/HwasPF9WRuzI0hPkfu3SCfYYgOyHSR2V8s0PSXS
SsHR+5lnkp6jDAJn1AUhIaPNTW/GHHpJ9gYQCTRtZb8+lkKY8KAa/LTuQrQGo4Qy
WvMT3ifH0tGJT2x/OctkKq286uOas2qLXOq07H8uZwKBgQDtq+YIc2WTG1S8Iyu4
WgD4pKnaZgS0PjcfuFW+dKk61Z4evgaAkHJppXNktUSS56t5OTicU8AI85O1j40J
iua2Lb6flSawtcN+5vW2U0RoPiUKzuxal7d6xjpAzJ2IZytNJU/n4jQenf8WZyjK
7WUSOyUt1YWomC9CswWM3d62cwKBgQDRTtdWKSUFaQOvBrJHSppEglY+WH6JSLh2
9mUOQIe495F9Rc0mUi9nhfK2ZwD+QN1RbunCjONJurfZ8Cucf76TNKcra6lXfZBN
bOGKI+pzzBpZDVzxD8kuiKL3HXuV6WsNfKYhFiyTAYVzpJi/H3tfZzZ89x8VvjHu
9NPy2EHdcwKBgFHMxBNMhD0pPvSxti5w67yoD72XNy9B6n8EVp6CUGxrcUxrYpmF
HZu20gxrRvq4uY+zXgSP3pw2GTR3/7a1E8rH27/Y+cQACxT2MMNbzUODgARES5yy
cvfSmeILinyT5ZdbrDDG7eFLx6vSPXv6ULsBmD46KxJnrnxqWRKumiR5AoGBAKWi
NHn0eV18qvOY4v/To5zPX5xav1e4enF5rqLGoiDXmQR/dkb7BpRvxZBelsSdZAaL
NOVGRJ8V6WPH0Vs5JACtzBRqUEnyDX2XyitdHK2iOL97+a6yBUyTyBKx/Bi37IVx
vK22NHPo4kiPWmj0atcmgFIH5Ut5hV5J1Gf6hrTNAoGAaHwcntyQmYY3ma3pLfBl
9GC9SGub+fTtPIEw3ummAmgcKzrGo6Rk1nZGlT0QLrTvL57eYODa3t4JNaV2yWuI
N+hQxuHWVRX18Tx92d69ck+XitkKVs3XG2kfJAj2ON0wwwtLSoYQPB9vMWWx6je7
7COJcWrX6dY71i3R7kTbdFU=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAwlKJGFjsXIKpS8HDudqV
3qwudNk67Smw9BgPyw8HjxM8HPxWR5zMl/eteCsBM5RMG+Kq6Ggv8nRePQay4glh
/luruzExRQCamQacJ2lxMABLujUPyTno69wr9bMy2wpJQrjP5qelcivcOGXv+JMc
dYE7oFi0YPhYmPz0faWflK+g+qFxrs76zHnkDPktN1U6JD8IaJ98OeAbBqgye7XX
Lc2ujRcn1QKcQq5CxjDr2VzJpicoD1T8QrcOZwPVVtDFmBPyXYKMcWCFNWVadv4Z
lbCa0pOk3wfljJPIkw8yBxFB50JE+ud39z5FHZL17knlm3Fy6J00S+Lis5sEScA8
qQIDAQAB
-----END PUBLIC KEY-----)";


#endif


#ifdef CUNEO_2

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


#endif

#endif // JGUARDIAN_H
