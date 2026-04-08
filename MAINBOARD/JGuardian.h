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
MIIEvAIBADANBgkqhkiG9w0BAQEFAASCBKYwggSiAgEAAoIBAQCu9F1HYLEu9Q4f
PLJt0NyW76Avr9ms/L5fzxkjZzeQAhyuAjimcbR32iIYQ9epNMYJdo4uUMXxHfTu
0P5p/2oZkEAowuAtZnN/PMsrbKLebq0z0o8c2p0bVMTeK3I1i/r9LkEbTmnE0zHx
cEieEQ4qDjHAhfEiYekJ4345axkqm0EMLr1I82pYOwg6sy/NiK8RB9SutDUSHviM
K6eDfbJacrbkKJd8NuA2ALKOmEk45j59rprFtixFE+u74Kqqh5RVtJI6MeFQMHKC
eeFmyU5gDJHw8yWvizRj4kqzGkVDV/vW/ujXQwTcK8O+/texZzFN3tYvLtMRvbU7
OCbSDOcdAgMBAAECggEAOJ9g0xmRrrNj+ysfSlhXFEiAjP56UjjIemSh66nbuzFb
y9tvLztMn5+K+lR2p04rq+NhV88PiR5bZ7FfLboawiREB40ulbL7PVpVHPw/aALk
7ok+hSWhxDc2sfrYr0jbFfbS3n4N0ERT/SKMdg/qCCVo57jR1oFetTMZ5oZpcjab
rNealSq/4o9MYoaRgAjz3oMjHJZnfyxq/4aDiI8mIedpcXRnI286UeWX4yXjLavN
t/3iw7v0xinwxBzQ5ChKbZ/+qO/LqarwVisao1Z4/lOwqxduuIq6YIS6PSVtJkN4
vssEFVyTbGQD8wSbvQNzsqpPBR/zOvU6tcL3tpXTFwKBgQC2z9aYY0UpWkP9+UAp
9lFeTTrafDoA8YngQYXM4atyyq1D1X15pw8/Lf/jf3TdA1U3XgLKG63rHJWNprm7
S8338uev3xDRv84Xyk1tyfbrRFwEGQJ6F1DDpU/pKxmnYeDuLJs6WX7enmDCLUJm
CFgNktvZkOB5eg5lj9YrPb6dEwKBgQD0/z03zouk23rxM5aLA6T65Zhe9nGJZbYi
EAIR/nbqhn1DfjdvctH5jCQaRfd96JA4crtuD55WrTghQ4i/BRtaygy8AxOh3WRy
yOJzKSJnZS9EBele2d/37QIG17UVDwOMWAMOAr731zJueltXgRtYZn61fNTokaBc
cfQ2A1zhDwKBgGPoIfcWCW4YDqB130MPglhvDILq8Sgi2J7eMClQC0qoyRgRTIl3
azW0Bexmc491itS/Y/bgOaQL8w9+1nItc1rWPRg4aBC5KgCGZtphTbg1m7QBlwDy
TQkfBxT+oP6A11RSvGKfFl7DX02/PlJUrQp9//he3M6GjeejPABVth5RAoGAByEC
NASDlbl5O1mH8OWbQF278E91gE0AXr9egA2KgkqFjJg4nrqVl5BXYJhWmkhRIgNc
ptg3gEgsEPO5H+3THPIyKqpgQN6DVL+5ryYsRRvxoyYU41itprYzz+Uo9MLqFIRf
GmJEEkwlwIc47zPnisv4tek6/MV4CBicxZGVe0sCgYAYMTbiOmtIPFPsQMnZ20TD
WpTKaSyGhOFVa5/NlysiWjEumvSaRiTpv3KjFV4pfTJsIlA0E3UxXwidkx10+wYT
SN9Bx27D8RIZsAl5kI8CYcmuWwAuAEek3juxpE7afSr2ignlaXD2RGAJeoA0/WR8
MCf8JsI9FxZsXaUQMZMCKg==
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEArvRdR2CxLvUOHzyybdDc
lu+gL6/ZrPy+X88ZI2c3kAIcrgI4pnG0d9oiGEPXqTTGCXaOLlDF8R307tD+af9q
GZBAKMLgLWZzfzzLK2yi3m6tM9KPHNqdG1TE3ityNYv6/S5BG05pxNMx8XBInhEO
Kg4xwIXxImHpCeN+OWsZKptBDC69SPNqWDsIOrMvzYivEQfUrrQ1Eh74jCung32y
WnK25CiXfDbgNgCyjphJOOY+fa6axbYsRRPru+CqqoeUVbSSOjHhUDBygnnhZslO
YAyR8PMlr4s0Y+JKsxpFQ1f71v7o10ME3CvDvv7XsWcxTd7WLy7TEb21Ozgm0gzn
HQIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
