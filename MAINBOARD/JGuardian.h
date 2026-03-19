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
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQC14wScPUMhsbip
cNE0wfQ1mcP6oWvZ711lr2DKFlfLPbASuY4bzY2d5+xMg3nVWNQAGa2FzXbRiLhW
keqs2B5owkCjGO7E1CfCIllUEM52dOcbUPvC8UPaRV4RfYlTv3YUKYldDJh7fb9A
3NpUvAy11i1o0cJXIJuAmvro6RVg5noeqeCSGD/jdZ0y9E9TJPqW1eTjpwBPlyGW
szmoiWDA7bUZM5L8Ulnq0QyKmGBFObDwOKOnedqzyyHxt7i0bIDx2pBtssRT/4UP
n+NeJWe96gYtIdcTRcDZedogwwPSId8zpJlJqC02gsDZVsUh4CE4ehQEawvyYVk6
DNBnp1lVAgMBAAECggEACqkl98didCrfxTSq2nIEz5B1626DLQip24AqRuYE2tGA
jLRqByim5Iq3r6tkHHRipqfaoxVOIc1m6pIOZHedXqwGEFkxg4Fg3DDZtgLvKwPC
mPgH7Z7pCHXY4+MNBcba06c0mSrYFCLkbxeSx3UnNJA7ZKGox6UOYD0VOEoTGfUH
BsnKB/9WTLpcZMbrebJ1RqQO48ctg26hFudeDc/iJEcHLh+ZlQrC0hBsWFhrTfSI
hdLehYfw5A0C2z8gcAfiDBcXh7xI6C6+AlynW7mHUKDRc5pYrCHxdEbYzCRdoK7M
mSPqoV0rHXsVmfyLbrRUvrPyNoqgqPwYO66WlHlE8QKBgQDVT7AtRZawJl2l+c9p
zjWMd/CNcbzlwF0KoQSO5w4qMfAiFRsax3ErpN9dKQgDaZzq5qt5JFxGQX3zYEz3
AEkHLGNlQ+6q8j/vLrnZCHcUsDdWQdW2u8W5q8ImPJiXnyo5x7HJka9n6pDF12P+
Tzw5VYARb/+ZJU5BpMRUA/h9sQKBgQDaSWXYCNH7br3jDc3TIlal+q91A1AI0xhm
Msgtni4ob45dAb6NQcTqcLbCo+h1F3hrk4fHM350G4lJAkgJ/H5fzFqer+J60abp
/oLss9MTlJQbxcoqvWR/dUYzjOqkYKhJX1F6rXjQUQN8aSeudtG6RBDKphdcxHXc
s1XUrFYK5QKBgFpJF12iFazLIFovCR5UfI/O+E818+ke6YKlMoO1wmYTqvsSCd3k
yr7ZUv1gb5baLeOy7KMiw7es4r2PZiQpx780h4GGJk/Op0b6dQkqrxRfnZxx0x48
De2PiGacwU1zvfCk2FhjxGVsgAhtKVKrgOcXjFRVHk9Y3e2k6sBQye2RAoGAYtD/
TcEQbeZAB91j48STvSey7iHFxXjqfrlWbXBCLQPzSp9Th9bSMd88nPheb0NkvC5Z
NRBWmnEswORLgFnRS8TS8StmN3tZOGyDEGyHjUGhmsD7OEXsjNamJQgR4L/w7uY7
mHGXU5aZIWTpFc2sO8o8X8C4qsI1KOf2XwR1HxECgYEA06QsKDk8Itn6mgTYt65l
XL7hPDCncsmbPaUQvsxHuVkaBB3FSQOF8M8Jw87cid/gi5ftipc2VYoXN3Ad4xAx
R2NextCSNTenMxZ1lN3ziJWmgWWGRXCxPvrVU/96cgap6RNMwzxAoCMaUElhPS4h
K9gBdJQCBEjj5oIgdg7Gsls=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAteMEnD1DIbG4qXDRNMH0
NZnD+qFr2e9dZa9gyhZXyz2wErmOG82NnefsTIN51VjUABmthc120Yi4VpHqrNge
aMJAoxjuxNQnwiJZVBDOdnTnG1D7wvFD2kVeEX2JU792FCmJXQyYe32/QNzaVLwM
tdYtaNHCVyCbgJr66OkVYOZ6Hqngkhg/43WdMvRPUyT6ltXk46cAT5chlrM5qIlg
wO21GTOS/FJZ6tEMiphgRTmw8Dijp3nas8sh8be4tGyA8dqQbbLEU/+FD5/jXiVn
veoGLSHXE0XA2XnaIMMD0iHfM6SZSagtNoLA2VbFIeAhOHoUBGsL8mFZOgzQZ6dZ
VQIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
