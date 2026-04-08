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



#endif // JGUARDIAN_H
