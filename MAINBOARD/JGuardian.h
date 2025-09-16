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

#ifdef ASTI_1


std::string rsa_priv_key = R"(-----BEGIN PRIVATE KEY-----
MIIEvAIBADANBgkqhkiG9w0BAQEFAASCBKYwggSiAgEAAoIBAQCt7sWCP1borAeJ
ZxJMz3H8W48j7LVgTZGL/cL2M2dSzHwFRTaEOpkBXYWmteyNy450IsGHgyWhI0kE
jz/fGF1ZikOz/cFB+cTCIse1aJ0PvdEUmgnRKMLEcQyNeYHf+Sy7MWfvJ7pZERzC
j+eD9MyGVFTq7jBIc+1xISOu8XOCtjF3tYo6I/fS3tOPcbgcgjQZJKJ9ckaFhZNg
8xxaMX2GA9z7hEGKMNChdR11ul4EW5EmG4SQMlVe7bI1xoyFyZGiqsh3KoKRViWm
RqoFlTpsEeVQootjGEZYkd17e9Aw2zNHv65o6Xy5uFS+HswnmKRBYMlkxrULY5YD
apOp7jJ1AgMBAAECggEAJt2DGEzXenPQVlFoCy5SieGarVwcFloW4wlv6mxHkv6a
2uGhoi/m1yGC9yLRKkkZOpW2mXWCb8yO6RwqWUtcNqEY6kwSRlANuZSkfAKVj/oq
EVivR2O8i8E4HRfQ38+RwX1zfELsFrFmdApMYRXPKtgGxp01QEdZQA136ARPe54j
2OBW8ws7R64EHB7aoAF3Ta4FZh22rlQW+mtNbd0Nz0K+LshmM7NGg/q/uU0KXGpC
S+bjGx/KgPJBGSlYrOK7UsKdAtE/dUkms6GCrgF9cXrhu6aYDnxp+ZiJRu2SLjZy
/lFx5FE+fhBl4XPC7jJQZMkaoh9lNmhFBF8gRdMpyQKBgQC3XLBWSMyDbgtUtRu0
UHuTEO/Zp3W+ABgnD8dSpI+Cob5tIcraFdSOQnqFP6YVKyLo58zfnDIe7R01ql4w
eScYwbzSxXAgCgZEU8Z+nigmaybZttzKVAesuhZ0fxmY5Ko+TkfQygoTnfjN3YYn
M/BqUUSL8CEDqDMqZELtWnQZ+QKBgQDy1dJkbLihuE6fxabkWKTCVw3bUwTsaI1p
r5zwJL5zGtaMxLb2HO6/nG8bpulsCx+1LltRcMitRPLXPSQAfvR7XHHLWNuHZnwT
z90kgMQ+txfsu4lD7TMky8V+WT4O+N1RjzAF1OeoBKBxGAtapN+gkrQeYzIxVhZV
1mtde/+bXQKBgD9Dx8O9knK2gUpUwp5QNpLjgR4D3WgU+EBh/U/SX4Ge9OkKg8cD
STdcUJGxCEi9fWoGsHVmmxR4k190zNLEumycS94dKTakvszMauw8/XVj+x+bLErS
+2LpQd4oDFjobKTatYSgcSGbm8DL8gGMtiK4r4Ho9DsiyaSSu1TRpMVhAoGAMpp+
SnEhlInM0Jymp6UVSG5Ns+u79evftCtlX+G4UlJAbXs8yVLEKefWe4Ov1tUGmYH8
g58mIn1gwZu7GeNa3S4phH+S18dyicpiQg4XVx5efPWjqCUQ6FUSZb8BIKuZqzpU
fpKcZ7X3HToue4gqFdMcd8yiFAflhaO2IfgKDv0CgYAp4oZ4R2odQW9AwmbpaQJF
7kaDisqymuABCHtjBzkUDhETy0vNMWfBPedBe7jpcPxs1c8AdNLdL+cX5Fimi0Ps
ucSuulYvL3NwFDiP49TpujmGE0rqcgdIGQNF24SmgZ4G2h8Jqf3eITuT+i9vrqvp
d6RuV3Qum4n8XR/bJe3RFg==
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAre7Fgj9W6KwHiWcSTM9x
/FuPI+y1YE2Ri/3C9jNnUsx8BUU2hDqZAV2FprXsjcuOdCLBh4MloSNJBI8/3xhd
WYpDs/3BQfnEwiLHtWidD73RFJoJ0SjCxHEMjXmB3/ksuzFn7ye6WREcwo/ng/TM
hlRU6u4wSHPtcSEjrvFzgrYxd7WKOiP30t7Tj3G4HII0GSSifXJGhYWTYPMcWjF9
hgPc+4RBijDQoXUddbpeBFuRJhuEkDJVXu2yNcaMhcmRoqrIdyqCkVYlpkaqBZU6
bBHlUKKLYxhGWJHde3vQMNszR7+uaOl8ubhUvh7MJ5ikQWDJZMa1C2OWA2qTqe4y
dQIDAQAB
-----END PUBLIC KEY-----)";


#endif


#ifdef ASTI_2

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


#endif

#endif // JGUARDIAN_H
