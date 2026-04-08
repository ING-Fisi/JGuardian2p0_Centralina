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
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQDdSHoJfksw3PMg
4s9ANmPrbkQUDCQSQGkGlnrmjsDi+HC0oXpqPcvVdYGbqzGyPsbFXWfUQOIXVGXE
y8aXhtqsFV7QfwXLcAj7BqayojraB2Kp34Y6YKLwBwvZUFAT+9iYp4t+mKa3gP7S
tgdq5wHUxraFgl3JXBqdumsJdmbIUAzyemvrdpfjLkZ1tDfdvjwh/fCsPfj3NJh8
7Sus2HJlzEhMak+Hu3MLoJfDF0/GA7RTxxv5d6L/Ds529wAuTd7Z4k8pXV9d56Lm
WGAfYF70ND8HHbe/h9gwmQi/H5DdTxpcpbY1358pdCfJuu9+Wrjetm27yzKyl28t
zm/SThE7AgMBAAECggEAB+QKvgXr5n0qilSsMUz/OSkAcnqQWrpDRIHfNhOHG1Di
q/5KIDm96Am9qnBrYEDO08Dl7/K0XUKcMm1V0pdzesl0TRkKetuu5kyxaxNP5/B1
eztGTRSfGtIVgRVVFbFYYvEuj0AgSdDmxVrKXuyH6y9+2LnyYDjRlihMotS/C4uG
QPhaKa1VsCtUpzlD0xlMi8GjdJHR29KxapGvVZdBCxfKMGGHE5eGDrt+PBq/ID1B
VXSyVZJOfSvE/7tTjp/rcRmMmfZXgVY8ltlzveraJxfullrYURTLA1kFNO5N7Icy
WOlOCsmmBCr2YNq1hi3gueNFzksW+6GbNK7sIiRe0QKBgQDr7Qxakd8VJrT4N2EY
8XNU24IHBTSKGehxJEQag5FecuVUdhiii/Izfff7+dC3mMVk1d9VgfRYL2BIov3c
ZVrvMZ2fo+HY9Y1ouhbo0yZPGAdg1FyuAn4n6FCF6eAHIGVrSCGFYK2Dc2LER8WI
HMaNtJCB0mOBr92Vw2FCNVYyaQKBgQDwHHoaVEeBQcjaSYHHzBLbVEQh7zHqr6rh
phh7Yw0rkmnvG7C1S6+nXwr7Icmw709yI4eeyID8N5vhydwUWEmTo8cu3OdDZyz+
kpBFhnArCE+8wajBct2kb7b6dVfDRBMav4y9eYr36Tn4ER7g/DVQw2XRczhy0j5p
wrQScIxqAwKBgFtrUJUr3yjABfIE65ARx6IDKQB1aOV2opZs+iLYBpV1qh2vYV5j
IigH0PcH13O9NAgdw9vLbpZZTVL4LaygbbswG6cHhvVeOTxyl3wCjd6qLfm8cGlR
N/dY0xMBDDlWuVX37l1TmAjOxl/Oe+GBXQL+C9zyXHKdZhypR9+y8UK5AoGBAKfW
H/ubgcf2JeF/lDoGif/J7T4TJr83P6kvItnMqP4V//plTqXLW+MQamqUeZk2DkBo
WXpCCPdEH7A6G54VAIk06Bv3yaexzR+9bx9KE8ngq2vzqnReSFOSy0JTF5+kS/5c
epJPDTaxThX6Ua1OXi4wB1HaylBoabwfnyNsjJnlAoGAafICKrO/V89lYIXpKdi6
7S/26PT3EXHEos2pxvCOwx4XgXjNOIGn/VYoCtfAugVltvGEVTvvTYA9WOwrAd80
xl3TQzfmYMLCwNO0vueuEbetrZrO7MzFuTIJKkOSu8KxmSQXCYu7AZfc0IvytG44
XFgo50hzEjP/lyAkAkXNoVo=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEA3Uh6CX5LMNzzIOLPQDZj
625EFAwkEkBpBpZ65o7A4vhwtKF6aj3L1XWBm6sxsj7GxV1n1EDiF1RlxMvGl4ba
rBVe0H8Fy3AI+wamsqI62gdiqd+GOmCi8AcL2VBQE/vYmKeLfpimt4D+0rYHaucB
1Ma2hYJdyVwanbprCXZmyFAM8npr63aX4y5GdbQ33b48If3wrD349zSYfO0rrNhy
ZcxITGpPh7tzC6CXwxdPxgO0U8cb+Xei/w7OdvcALk3e2eJPKV1fXeei5lhgH2Be
9DQ/Bx23v4fYMJkIvx+Q3U8aXKW2Nd+fKXQnybrvflq43rZtu8syspdvLc5v0k4R
OwIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
