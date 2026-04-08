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
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQCw2rYl+Ew8crvH
wHEEID0RXpN6NnrDpXzx1gpxA2HJOMUcOPqctTbWeRRbb2uW3FPfv0GDWYo7TqQq
DHEAgv6DlCsMyk2UCeIHH7260+eZN9vabWEyOIzrNkpiIJRORrTWc/37RJWynL0e
lEmw//OQfAUkihT4rClao+pkw8jHFxFUFzXx3fz3+KMyAjuSkx6f5nBwLN2hByXd
CUjAYjg7u0b5bsWPRhQi7wljUSEPazCYq7WID9vGuQM3BSQ/BJg/CfSiwnC3S3jr
ypAzZHGHEVrQbfy1s7rwmV06iAlHsQpqr1RYuEuvemz/4OuZOTECdN6F2wLaUJpY
Ckug2Ot3AgMBAAECggEABrZudnd7sUmrjfPkdkMg/kFIOLnLpBRqbyVwJQT7V69j
b+RLwtnv+GkFGElc3I+FUXdJbcpewEyGV6A8Q8g1D9p2Xdhp5GYRobKXOXmkj0C7
BAnlyAm0c5MOdLYG2we9AmzJpZlfUzW2yevX9jNo08GZUl85V4z1Tt7s3SE/RCsw
ItXQMBP4pbSps706Icv6dCThhPpeGawYiMwipHS7+IpGCbQ/LgPYOH8UT6z6kmtp
QUPoTUsbiZ8EpkucXzrTKIOueQfRhYCweDymerq2sN1/gYXMCmMrLO2at72FJkOs
AHGAgFNYnbwO/ExVokfn61GqdGz3Nn30OrpAPf//yQKBgQD3r4Bp24AOj2zPf7/H
sVACdSBjbhAmw3df3MwIC5fCGAWatUIqf5TiTT2VSZ+dpqdidoBFQq00kl2qawYT
BnWpTHEvFxi4eLREXxjV1RZham1aVB0RytRes6AKzi6naubXpnuwEjpYRtZsTafP
QskjygEJxHI9d1+eKxnsz6mLvwKBgQC2yoSuj+SFNiM5SHh+/gPyN4AnrXn/kg24
OKuihGHbOY3JFa3TsFbc5SakPPaYT7T3sVvNLqaK7lFWFryrjsfOImrFKd05HKiZ
xg6I4PyQE/ny5hTB8EEFD0BEPKzbemwBC/v4eiu6YsGrwURjBzB7Noov01MX4Hre
KEIjnYxuSQKBgQDbSK/iCIlZWrW1B58dBuiVJGlmXj1CdG+tmWex/8F9/5KGo89O
nOGNcWECWMpN4wvyaoOpzhxWnPb8OACKu39UQe87B7HFMGg42BC+0AcefAEQpcOO
ywo2RcV9i4lWg5iYeDatbZXmLeEMxbu6DaDSZLeClD+oF5W6DOLI/BlZNQKBgFSV
/LYmwhHezof4gEIL29mfUz+JKFZayNyB5PLMndfrlzABRzIZfOi1ZZ9E0rwCznR8
b0XQm6LYy2yyEta0uMMr7AqW59dA6shV/W3b5yPpCpYbYGmqevwTZaLuDPN3gDkv
yYbfShLzFjobskC9F/M8ds/Q07fN2i2ppYmDo3N5AoGARiPvtyZPnM89HjipQyAE
ryEHaLuS7POIuXkrY8ozL5cptWk0WWi333pl1qvymzmhCduiJuvvj9cGBYf0S8k4
PEssShkWVseXV3QVJK8+9mSYk368sWD6wcqI9doMd3x/xhhtNLZBTXQ83iQR9I48
ID4hnMtMRz2nM2mV5slVO9w=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAsNq2JfhMPHK7x8BxBCA9
EV6TejZ6w6V88dYKcQNhyTjFHDj6nLU21nkUW29rltxT379Bg1mKO06kKgxxAIL+
g5QrDMpNlAniBx+9utPnmTfb2m1hMjiM6zZKYiCUTka01nP9+0SVspy9HpRJsP/z
kHwFJIoU+KwpWqPqZMPIxxcRVBc18d389/ijMgI7kpMen+ZwcCzdoQcl3QlIwGI4
O7tG+W7Fj0YUIu8JY1EhD2swmKu1iA/bxrkDNwUkPwSYPwn0osJwt0t468qQM2Rx
hxFa0G38tbO68JldOogJR7EKaq9UWLhLr3ps/+DrmTkxAnTehdsC2lCaWApLoNjr
dwIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
