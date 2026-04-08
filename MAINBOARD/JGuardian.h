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
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQDKBJVa5HeGknrf
LeL8WDmE/wTY25R3SK8J39tNdvGw+0QqtsM6HwbrOzKRhLNYxP/+bauwDFvPn7MK
X0TaS/AlWs2Cxyf9sd4zl5Ixt/Op4qVNJUKypVZAQPGJOgeK5iAkUEOGPmUKdgcG
Oa83v5cWP5tdXYBouAtVLTpbd//bFGz3L6iVDt0SxTOrkBPWOciEdx5Adhpc4Sm0
76wp8kTVQXgDqmPSy5NYa8Otkc6HVkCYtJRCZlWgnpsOMAWtq0qeSbTpmTAz2gWI
Cb8RaDMQgm+xOFjeOohUfVnhU0mqgHP72rJ69aQtGqWzs3LJoI9U8X5a/VJhMv74
i01pl6bVAgMBAAECggEAEYPINzMrsb0tbgAad+pmQkOh9fNDsfvZQS/pYZP4bHG8
fT+POZDLFsXxInCw4/dggnybsA3CQAQGj9WmsI546aQvwTDnJLWxICP6Btl+BLKj
xkZ+u+Jd0gBPcKhZUw+UpdFXqWHrfLay8TU7Hcg8ny8wly2uHmYmhWIAd0G2KxY4
xvaUIzshxYCMbYnOuHaPt1Fn34Nzj397l1W6gZRD0VSJVhuMl1cDpbhuN7utvoxq
FCwyAOKQFnI8dbmjV7bvMb6fWIWlqhGFn+QOslrBR8N+4FH039wPi28JeTL+Xra8
Ofqby7yb1cOwmhkCuhdT7KUJUI7xhyavkecFk2OvmQKBgQDv3O+f4z53+Om6cBDC
VFvJfHgG9oP6hb1UkJPxTU0Io3GgJ+ReLun+Q4/6dB8hWT6Aj6oQtaYBquIIiqPq
9PuOkaKMxDe2kFfKIv9JWZdlS4vHeQOnKdDrSitBoC/I6Hu11qX4mo0LQrhRlEsL
QWUWlcg923dkuWCh04BiwUgVfwKBgQDXm9sm+tXYrrQCSNKoXDvhwE8k8atXH+aw
hVisYrFtUoFrEVk6lZJU+xV1amHCb4E9WcQ4h8UPV2Z6L6a6g5mG2r2ijYCN7RMN
GuU34nZCtSjRrZSbRp4VculByLtbMhCBMwuOba5zgONCHEV+uw0nplZ9EdlGf7aq
+PPfSQI1qwKBgBCJJKPbIKVYrZRCwYUEF8fOIuAoAnU03xaDWQ+biqH70ot99Iph
pZP3yGc1tiewZVSrksfQHf+jbi20kRRTizwK4i/eHxEg5kxzGTJPUNaU3LAFsbDG
ezadSFof1ut8y3p/r7VxwiNymA5XsMy312Y1MTbCeHqjJPxC/mjQdk21AoGAZaTk
PAwkpHI4CpuqNBTHZjXzGceUrw4rAyzaEOq2GoO6327eUfARfF6iTyhHzhIjK3kW
OFBJZmIdvZyZTXSc/CZDIE71O/N398WmKiJo/inJhJAAbvNrs1DpBkpLiUKg5Ufb
OtoaU/l/KbuKR6SHHxoby/qOI94xj4it76XLlOECgYEA0Ci/+MisemSaxiNKW/ym
saNAeOntUXZoHhu2TIpY8STro0IEdLMRrMQW56cfAkYVpNQSPNzN6RovT+njv5RV
QKG6KECepXERgbYuHPd3Zh5p1Ojmd5KFgxs5q+t85EPJql0agx6Dv78fzFrn7WSU
DEEE/9Q7fZiWpT3PmsHXBn4=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAygSVWuR3hpJ63y3i/Fg5
hP8E2NuUd0ivCd/bTXbxsPtEKrbDOh8G6zsykYSzWMT//m2rsAxbz5+zCl9E2kvw
JVrNgscn/bHeM5eSMbfzqeKlTSVCsqVWQEDxiToHiuYgJFBDhj5lCnYHBjmvN7+X
Fj+bXV2AaLgLVS06W3f/2xRs9y+olQ7dEsUzq5AT1jnIhHceQHYaXOEptO+sKfJE
1UF4A6pj0suTWGvDrZHOh1ZAmLSUQmZVoJ6bDjAFratKnkm06ZkwM9oFiAm/EWgz
EIJvsThY3jqIVH1Z4VNJqoBz+9qyevWkLRqls7NyyaCPVPF+Wv1SYTL++ItNaZem
1QIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
