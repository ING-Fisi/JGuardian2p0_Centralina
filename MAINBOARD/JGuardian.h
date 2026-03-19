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
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQCqepcI7qfuwb6T
129KEqWB+o5GOo4KbeGzzr5zy3prJj10ev2ILMNafrfbd5lY+w0ApggHHMqDs2VW
zbjJIil+XfkSPt0IOJS/ks4+O738kyl+pDqzsShe3mB8ygxXRVmwEoUtzbn8RO+z
wp9QkLaDS58GGjrgsE+TIPdmDmkSb5g1MH68kFN9ZLStrPTjWB5/pN//WjM8kpOp
fjfGqeJkafscMoqjbKwCyXr4MoW6fX3CJafHIbncpz9M1kASJs00MVFtNqWBIep7
e6PEvsxdrANsEtzuLsULg7mteILwTzRcLiFCXm4PxGr4mkr77JV2MrPN4TAoF0v5
aDTya+kDAgMBAAECggEAPQOODbjYqqd1zVTj9EdTK/9gLztivdHQ3zklyaywHiw7
/3XLSpL2wesrY2VdIU8MusgxhFYmFte8c8JCGd5bqmn4rDKKihgyCJSCsxxPpVeI
GNavWcOUdsuxDciEfTGJZW5jct6361VC0vvbaAq6/6evfRAjNWp0uGwqj0CmE13+
opjqjyAD0O/zAB6U5HJgyPdg9BtDrOraQ8vrt1NpVQtmA0bTMXKqsUpNhbSXrHGT
eX19O8BJwxBa1oYxXYIWZanaxrR0h79kRW7wb2s+vy1mpegQBRA1b6q8RRNK6qbp
TAwQXg6ObJ44pSYvju7zUhL9Apd54lfqqZ8iyUVWUQKBgQDJodD/HrQKXbs4MwDG
RrLPRJBrMWuQvNWjHZhISwifapp1rvdSrMNtUX5PHHEdsmkyRat+cQ1E60Oowtyz
Newi4v0Z3yO3tc2gjsyR+h+2y+cXrSYjR3ngHdnlDxoxZfo11VghmAaAMFrwAjVO
bkufiqTkwy4d86FPf2sehZJacwKBgQDYclckVED1qwo/XSjStTX5zm6PXU+M75Iq
IOzdrG/tZbvoWK0Q2ssDHKhSQp8SREedXrQTX8QfQEPpEC0v2hzAEnR7IU+BjLQ1
cLpgzTH6UTnaXIe23HktP25svnYRbjJlgkZ4qOuEjxIFcyWHU7p269b89RKvm3So
+1jP77HDMQKBgEQXdXDyeXKWvMb50mUjMvdz/CF3CxBR9QOk1uxzCnJrmcXsVHGD
Dmw4fSNSQ5D30za6+HM20nhXyv2O8OFEcH5HkZnPFUzRBKQYFVWm1lbw/RWtz5dS
aAIbkp4cP4g3HAxaA+00Xd2kdtFerYnTDY7PT2hB0a0jvXIPYalpCkepAoGASvGs
QqP5qhaDAdWb4Pllqw1TMsi4VrBNB9FGsqqWRrjHC3hI1GEtkfJGRdVThtulgFPe
PicWnUt/OB+lxb/b3JWHR2sNQGobq7VQk1v5RhcB1R3cz/Ae9Q/ViEmaUAa75HHr
PLQgeFGhh8mK4QSYt7yJQCULR0qoZipBYh44isECgYEAyK0AO2YgLgNDAJGMxDK/
T67hF+uJXmw9xDMbyluHeI3bQ2Ods/8eex5UeyQqDoyI4Qvi5pMRl6+1Rgt3Ired
tZT5wnw31cJYO4Mcf89efL9PswxcjMshBkCDJWvvxHt8LCNPva0vp8aOd3+voDD0
XZEsT8QVPen2b2e5i5yGGKA=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAqnqXCO6n7sG+k9dvShKl
gfqORjqOCm3hs86+c8t6ayY9dHr9iCzDWn6323eZWPsNAKYIBxzKg7NlVs24ySIp
fl35Ej7dCDiUv5LOPju9/JMpfqQ6s7EoXt5gfMoMV0VZsBKFLc25/ETvs8KfUJC2
g0ufBho64LBPkyD3Zg5pEm+YNTB+vJBTfWS0raz041gef6Tf/1ozPJKTqX43xqni
ZGn7HDKKo2ysAsl6+DKFun19wiWnxyG53Kc/TNZAEibNNDFRbTalgSHqe3ujxL7M
XawDbBLc7i7FC4O5rXiC8E80XC4hQl5uD8Rq+JpK++yVdjKzzeEwKBdL+Wg08mvp
AwIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
