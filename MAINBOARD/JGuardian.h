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
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQC6531IRhijAoqM
KgkAPPmyj6YAqcwP6NK7gYdRCle5tds9fwALJp9QbhqffahIMsXTsIWcUwMlh4db
r3PeB8Q7cXH5MdoY7WVfliJ1CLXYAjzotTaSUcs5hdWyzLe6cAJ/3H2lz67GlYly
w42WX9Tvyb0zZ95FFXbh25KY5Jv5+5aD4CY2Vp3BIJTk7E+y5HlMX9fJeON0k0U/
B2PcdOOw5+UIpNvqTcHiJBewAhIdGtRp5svBPVQyNWJKYjrHhHj6zqNCgw0U+Vkk
PJU+GEMQckkrDrB+o91+c1jOGTq/mKrg5xrbhHM+govqchC9qZHTKKkezMkJQGvk
eb/SpxWZAgMBAAECggEACM4vbvc/mHZwVEXhkBsqvGQk/CBxeySvnFmUlgVBuH+r
1vm2CYdPALkxgebw6kAkZYcuwfx/yCps2faFbRO6l/5W9rPQ+1UXSbLZeikxUkd+
bR6CLPSO+X/MOt4ZVvVk1C4kHvz8Q/RAcQ9G5obhkb1UZnIGJgUPSXkHeA35u80K
qO8qoDGUnRl2fFTTXTFBbCgCX7VRpMGcq5uLn950eVViwS/1+yeCwlLmBqV6O4Rb
aQF2dO+EeCxJmZwrEso3QROGpgqiR+Jni5P8os/1aHl9R4J1hjuuSXfX5FUq9Inx
et7J4nv7hc7HeGzHtwWfsa+LtgWhdBisUo0xJqNJzQKBgQDc7ECQ1EFVJtpN7Hp4
AiEh8fa1MetipriDMNxNLDQRtTjbjO47AIthP+P89B5UuZ4ExVZZO2dIkTpvi/0l
aEU/8At6OlGhmvVfVRsP2hQqybEP/HwN+p/sCTQDG5unk8dGLJTS1X1pZEdtlsg5
oqREu8WE66OF6ETMrJ7E8fcNQwKBgQDYlH+44Ccya5mXhRMxY5o/jvowZA29j7In
i+HVXbNjtua2NvdtzjD9nSBX6gTC1nBnZBqc/RdGuWB576D/JJp7lc1Vgl8jLkts
UEDnVunvbG3zoTpLR/gmbVYPAVL1F5VvD260jsw0hc/vqlWNr0bWfPivBTLygzlw
u5LMmkUV8wKBgCJter5XJXtEm76K/KbZBhrJHz4rclgkTRq8sYghPFgKGrs0Iif1
tMLJ9xiDXnqrlnF94y/yruzDHQ0nDqMWtbv6B3/buL7rbBOYKqh0vrHQTpSELzzq
cqOQ55cYZVBfGi3YYrTcajfTVcJBPiClNN41ONm28vu6L4aJ3BAq+OoLAoGAbO7M
Cu3baTXLi/VoAOhrFdrRJfO9IYIcBl4KGapGZzoActfUvYr/AyC7utw+xszavnYQ
GLQHuA/XYZ1QaeQ8OzrOi1rGhUhssS7wZitGAKGV7/tA+cpaGuHVbjipRBM3myO0
9+X2+dfwDUisPVZSl+FFp6pCxM2R34zIulZBt1cCgYEAx484jRrPC35mjaqap8u3
vOwB7nQnVYq7+gWjH1JPQ8Nc0Z3wmygbnpVizytvWOJWQYYAmgGpeWUYRXdNw51H
MDhr6xvI7k7CmMTYIvPkLJKJ0xfydr+B53sb+dFN69Ak5CP7PZ5JvOgO5Al5wfOd
e9R8BvjDawjo9Xn4fFpYAPA=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAuud9SEYYowKKjCoJADz5
so+mAKnMD+jSu4GHUQpXubXbPX8ACyafUG4an32oSDLF07CFnFMDJYeHW69z3gfE
O3Fx+THaGO1lX5YidQi12AI86LU2klHLOYXVssy3unACf9x9pc+uxpWJcsONll/U
78m9M2feRRV24duSmOSb+fuWg+AmNladwSCU5OxPsuR5TF/XyXjjdJNFPwdj3HTj
sOflCKTb6k3B4iQXsAISHRrUaebLwT1UMjViSmI6x4R4+s6jQoMNFPlZJDyVPhhD
EHJJKw6wfqPdfnNYzhk6v5iq4Oca24RzPoKL6nIQvamR0yipHszJCUBr5Hm/0qcV
mQIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
