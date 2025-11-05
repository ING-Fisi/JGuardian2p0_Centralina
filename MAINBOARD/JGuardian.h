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


std::string rsa_priv_key = R"(-----BEGIN PRIVATE KEY-----
MIIEvgIBADANBgkqhkiG9w0BAQEFAASCBKgwggSkAgEAAoIBAQDEtF/pEkxkQxDr
rz8IqMQa5G9bHnYONDOkylkwAkMXpKXHyvHHnrYS1KDDnZfukldyNQpGISRX18te
9TvFVEl+DgGjBjF5+3UgtKjVchTqPVo8uzSu00hwID/TadGA/8Sn9vxDFcGn0ohO
Qpe3J3Bk/m4/19QXSo6C/+dRTUNwuYyAFoyCyLzNGbiCRvZt3bLXLFLlmj5gxfDC
vvHoCoD2sod/N9I5Ok/dP1KeFXwGNzkgBpju8pT4b5ob5hGoweal/NND15nF3MO/
c+KvSAxqtB0r0y5+0uP+4RldisvDttmUDbXRJVKHomtjH8+Jl5nkgLEf/HE1amGK
qL/pcp2hAgMBAAECggEAAUJMHq+lFnCxSBLjxu7z7LNOLPxU94UObg/0p23M8bbW
RUu3cFvD5lBe/uAwYmC50iOEWfEjxzNR7B0KyYSUi6vJsfo2i5rIM9dYK8qPwfU2
fERF+MGl2WrewbWFYjYbiKgtkpKDc2r8apolmAYMI6dXEQ31H8OJ8I0e/8UW87Qc
wyPggT8+olDUqQFzWxs5U6RjDw8E5i8e8Tde/qljor9Dxt2vY4fvXmrgSQhHQU9X
9WKvlAujXqPtRIW492Mn7VNYGikef4RyItB0MuZAxWuyzK/cgr8NddY8SKMwzJNT
AFI6fcsGum/zKXuXZCT6m2qLNewuE6cEHpuviBwSmQKBgQD7ScKSYNy8s47Ns7jX
fGeNI5s5aHeg3YAN+hQyfnli3NwZBSBRtKKjReRLL4Ct3l+L+uKXG66vlQysdHgv
ZZ4LdMP5zyJoicQ4VVyE65LF+BmqxL56n78t/kcrNfwZbvBPTbFHsm15XSD42hYn
D55+64hMzK9SEs6jt8Tx89D5eQKBgQDIZJnr+AOe6/gGZWmPsFahRPhZLB6mCOs6
fQAqBM8pkBHfE2egu4a5EMJ66bK2jc5Olcgz7tn1CRU4f71VNqFc64gu3v7kZ6Ph
sOIiUsDx6lGvem+yQSVVsQonZdmmpi1BIHU2FdudYLbxCbWjp0qoP0r19LgNt2qs
okKY3DbjaQKBgQDfRGD5V9CoZM1L3RQteZ4z2+AN+NDZgBRH1ttdJdxKR7vTCyf1
EI60jOPTHaiyUvMH12i+I91oqgCxtWYXjq0Gtr9tVGnZAhbyin2CqCAnf1Gm1dn7
77WYcuXe8b9FBbnEbF5IOrNj8qfaE0M9f3YuhKz8t5xKSuWItz3oT95r2QKBgHPq
JVLmaonB6v0gKjiQgvvUHmfOaogWPqLdbXvgvkhHat8DpXzHHH3uYOCiT9rjGgRB
BcZskiz4LQs6cLVa3WoXX/XkzcIm5RgGrje2cJ8+sDN1+ig9ILB5sOrrMkQAecrj
UImRiTB2oju5JxVcDoZV3jF5dgGRKCZl0WoEb8eJAoGBALReOAig6K3JJINg7bb1
6WAZ3Sg5uta7NLk1K/VjcuGAwcQGSqcuCcWmO8x4PDKUsW92jF2bIpmht8IHISiQ
t9ibPs7lUyEm7ECNCC3mo8y4E2V+E4W8VBovI2m0mAzAcIt43JOpuknVUljVdcyV
YBFrk5c5qddWClC0Euibt8Un
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAxLRf6RJMZEMQ668/CKjE
GuRvWx52DjQzpMpZMAJDF6Slx8rxx562EtSgw52X7pJXcjUKRiEkV9fLXvU7xVRJ
fg4BowYxeft1ILSo1XIU6j1aPLs0rtNIcCA/02nRgP/Ep/b8QxXBp9KITkKXtydw
ZP5uP9fUF0qOgv/nUU1DcLmMgBaMgsi8zRm4gkb2bd2y1yxS5Zo+YMXwwr7x6AqA
9rKHfzfSOTpP3T9SnhV8Bjc5IAaY7vKU+G+aG+YRqMHmpfzTQ9eZxdzDv3Pir0gM
arQdK9MuftLj/uEZXYrLw7bZlA210SVSh6JrYx/PiZeZ5ICxH/xxNWphiqi/6XKd
oQIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
