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
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQCuA6oXOyCl5Sfy
W/sDe+gOPt98psAqfd8idwxFIwPxyUpyZuQIIfJ6rqLI+EtyLiKwQlIpVQ1gKr2U
PQgUYhKoCCzIvJCws11WhOZRE1+NJmq2m9oDb5kK2d7Ni5jcXWVJlLJobWVKcx9C
z2+G/OASMuISMnDHpkS56PLcz/0Xl4kBiOdidfvDzRyFj+id42xVUmstzsMG1xka
rql9jpnWtYl13YvBnW94tvvWsqKzFhi4J1pRmUBBzcNVA1BI2mi9TZJJg7BQolDO
IWlEulwLEiCBDE9sjYi78clKk7x6fbtJSB3r0qClPNp1ihXEBFmqNEfGYqbHpJB+
mUvDBMyrAgMBAAECggEAUiZCtyLfv9GV8TGBJ9zn6Um/Qd6K28R+gYvIDB+CrjOD
5Mw0HK7CBS7KhKvLGkUzdRhqJz8SyHKE+yVw2gaOnir10XJLsE+M4dptzJqjwkP/
nuOmoXaevmOqbkjXyjiBJ6J+MxRp/CKrAGRjV0usEIta9JJBcc9JpKaXeKzr46WK
U/hXgcPm3FG5+C17udKK96OLuZ7Ib9EwZzycQyPNaPbmYT1ruxtYcPQ/ifzIVFsC
Q4c5OEI7yQp3DzkLwN/RSSdWPjMsGjn9do00LnWAwTI5TgFWxXAm1VeUzkPRvejU
F3pPrf/j6Q6yRvDMcGN6DcUBe1vNY3W4kRCOSLtWiQKBgQDvijLwq9Q7IKAd/eFR
YIxpcxdKIVbs9YZdpQFlraWEy0bsSIra5Jg7yMCz8rWz8AgLCVE+0crRfGNSkbx8
tRPb7q2uknnYtbUB3xi7RjHkHGGsrWV+2Dk7PhrerAseO3TTwSETAZvJTGxZoAvp
8rTYOzAzdru1i7K6/lhxDxA3tQKBgQC5+MpptZo51pRUhq1TWrYrASf+7IZhzMHZ
WfMJz6Ds5CSWvQqyLtHjXaSkXNtk5MUigUpSnFUjgWPrYgcD0T2w5mqbkyYwB6Jz
8L29ugHvIpYNmoUsUaWhBnhp+JQFKBGZyrVApVvR611azL8J9Rsojo6n8GMgvCm8
OYG0q/Lu3wKBgEr29yY2wD6Y4UNBlug+zPKbYCiE8o1J8XkRELTfeTNr4pBDy6Dh
dXsQQq6OQKtFbV721YRRZ6XTxcmrbk+g48wqkBRYJuXZSAKD7Vt+hlKbRz4hLeha
ht6xevtA4GHfvZofkNg/4p9G2Yna+p+Go24gZ99TQz93rsGyo78ONccZAoGAQld5
RbqN+QIOShT9MdYTVEYGUY9o5OyZXoMTCzXxT3CXiNqJPUUshLJ8MFIbxeNCW+vJ
aqzwRkk7LtX6cKctHbUk5Ljaj5m5nyiLV2pKlFc/Nj0gMs4xir73J76Qd0Jy/Ozu
OdCDb+BJnkGaCOBSPuaUB17ezeex776IAb6xW/sCgYEAvuJt7jz5h93DqDxKoR5Y
FiLZcdz2ESjI96H5VVLaDaCuxlPxnzbHYv2CrFpZVZUUkQq0NToapb69ILiyIosG
gF1hFxfWsaN5/9FCxQo5kc3Bw5uy+lGVkohRozAKV+L5+34oHyWFP1oBjwosaCxG
AkX5u5mtiaM+0SBm41wKQoY=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEArgOqFzsgpeUn8lv7A3vo
Dj7ffKbAKn3fIncMRSMD8clKcmbkCCHyeq6iyPhLci4isEJSKVUNYCq9lD0IFGIS
qAgsyLyQsLNdVoTmURNfjSZqtpvaA2+ZCtnezYuY3F1lSZSyaG1lSnMfQs9vhvzg
EjLiEjJwx6ZEuejy3M/9F5eJAYjnYnX7w80chY/oneNsVVJrLc7DBtcZGq6pfY6Z
1rWJdd2LwZ1veLb71rKisxYYuCdaUZlAQc3DVQNQSNpovU2SSYOwUKJQziFpRLpc
CxIggQxPbI2Iu/HJSpO8en27SUgd69KgpTzadYoVxARZqjRHxmKmx6SQfplLwwTM
qwIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
