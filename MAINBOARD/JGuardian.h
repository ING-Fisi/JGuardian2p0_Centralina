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
MIIEvgIBADANBgkqhkiG9w0BAQEFAASCBKgwggSkAgEAAoIBAQDP1WBztcly8CZm
QpJnRwkUA22VA0epBo6fYo55KDQ9FZMoZjZuPwPtXcm4GINmDVTq/MNlpDrfzl1A
JgFYi0fFfqqvHZIOSuNqMq5wjwLpCPKaG245LQegIcNXkGGg8Q8Ey1dzFQDuUysI
VL3VxajhlWZjoGduulTxnTsFAFQnHeDIwsZAJnkfx0rHSAEikNGpBbwe92PZLuWU
lPEEgX4C8QbpTJQ0rs5nvP5ACF9JXDXnsfBxGB2vu/96lZXlM0VLOidn4lmp0C3k
s4oKoa+GvwlsNg/CtD8aXPe4UKflEfoSOyuJO8bHQf37znzgp7JgoxDWBUmoHxQB
OzKh7U5HAgMBAAECggEAKu0HXt7NHNA9HiHh2zLwzRFoML7criyMiJ7yjlOfdn5e
RpnV5C9fwEb+wudNPGbEg0Rxlyy0fEVDPVycKo2Z5VCkMEcLQ6h0EBsnrFfdYgRX
Fz1TJrwGNyzCC/PmNjeTwom9JifQaWkEGlRmYSDSIMWawDkBI/2YTc8LwZyvxOQn
V3jYBySgQ8VFq3H5L5KeI3Dw7hERi0buWRUlB8a0UcdrsmaeGy2FPzuViZZxMON+
8zDGD4n3wo6JOPCdA4UAh5FJ2kQLyMgRP8E35vVRD7kQ3fe8VApPcQWfXIRrW+Im
Op0OPtAHDRpk5s8R101HS3m2m064YXHZebiwgZQEAQKBgQD5PkT4eFXcddp94+aH
1jwQWKAcnhwG9bESzmCCLWtZeMJB5HGSTEFKC8Vbu41AxqulxF5nPnxX2Cb1+tCt
vNnRCUqfrbmLOardls3iMa9PJRjYZiLK+ECaWD+R0PSqihvwgvn7yaytqaNhYjA1
8gmrbm4LFXtBYsrCWjEpGHKNFwKBgQDVd7oH4Uvuz/KsfxNQuHBVxrstI54+spzP
JIzT94ugJJbpcqfbvw3jInUfsj/ogkxnxAMr/aciM3QiK8NIAPkmjdqft3nJ9YUM
X7Qv3O7lbiq4JzLY16P+apFJazi9MsMpF1zbtBfDOz9BMSVgOuOm2zC/JrenvPc2
zgiiJ/TmUQKBgQD0u5b/nzE30yUiXgg7szmxF0TINNvyXYdsnuaWjECPTwr3pnd6
HpQxP9OfWk69nxZmI6ZKnEl9/AltmMUVA42hOw1iMzQwKATFplEs3Hp2LUfzHH7n
a9ILe8GXzWSgnBIJHKKYAJQkxaBefAo4vhuOkFVPXt1y+616HxOMdavtKwKBgQCF
8w8FCta/EDXTEBpquJGlAYNKm+McrK/BO8oy6E7xOoSIEK5MMeLg+CpOrWd02u5e
3pyu6ggKagchuhxb/mBZVQIu3s7JcAsA7L0Am748sZiU3eQGNapuZyirzWBZOJVG
H6bhJm0S0QasPc6aR9m6RiicigsMcoMeHMNGHZSLQQKBgCy/vEzscqck4KL611Vn
7zrE11xxV+hwDYuLMQQZ/v37i8OQ+7/vNwLWWlc+WHoA1OMcJVfK57IxWXGqnc63
zwStPQKNTG1xiZ6vqSlaSScO7ZWqvS5ypVOjdT0xSyK7ZqY5Ns9o82FjonpWeh2F
1T7S+HQx4zrHaQElav9y/J7O
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAz9Vgc7XJcvAmZkKSZ0cJ
FANtlQNHqQaOn2KOeSg0PRWTKGY2bj8D7V3JuBiDZg1U6vzDZaQ6385dQCYBWItH
xX6qrx2SDkrjajKucI8C6QjymhtuOS0HoCHDV5BhoPEPBMtXcxUA7lMrCFS91cWo
4ZVmY6BnbrpU8Z07BQBUJx3gyMLGQCZ5H8dKx0gBIpDRqQW8Hvdj2S7llJTxBIF+
AvEG6UyUNK7OZ7z+QAhfSVw157HwcRgdr7v/epWV5TNFSzonZ+JZqdAt5LOKCqGv
hr8JbDYPwrQ/Glz3uFCn5RH6EjsriTvGx0H9+8584KeyYKMQ1gVJqB8UATsyoe1O
RwIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
