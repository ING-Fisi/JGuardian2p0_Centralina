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
MIIEvgIBADANBgkqhkiG9w0BAQEFAASCBKgwggSkAgEAAoIBAQDDmM5gV6BCEvO7
nj65kgOUMVg6NKYuQSrOnj47vilWqg/KBE44UNLH+4mvBDaEUntiK+cdok2b83ap
jRkx2OGivikqa5YS7UBOveYZF9f8oBdt6+0XCHsP3b9WxWZjCEQuA1GQABDdy/kY
mkuvOqVRwA9S+/fOtm5I13AhoIcqmddTYTAQZP1X6DnJvqraFqvCgaK753gn0q3m
NgEkPnyFXji5IM0C1WJIqk03sEtc5MP2sC/z0oWlXQIk22RFQepoE7sqdZtni7n+
lplKc/BYrp9MqqI0aJP/7Vv0kKtCA9DThgasKBT2d6E5ttpJlPtJITimHoifofgi
eHNgs/P1AgMBAAECggEAIuLZRFO8sKxCrp793wlM/ByE+PS1AyD6apnMzckQBHYW
lNiJvv+jaKnTl9SviJBRk2PzN9Tf9MXKz1jsOnjNXcJ/AyLnRH7ublzucmFPU66W
HzPqOKZ5lI3fd7GDnnw19OMApCdu2rBrwFic0Scrn1YbJZjtTQA60WEjjcvc79rq
jf9EvkYgVwHKd6eRqausRF16Tbhu+Isa4JvBVs5miw9lw6si+l74XVGkxMrs46xQ
hgswoBTNT9VTXJbt2ghi2K2Pwi7Y+CGzZDm7mjU7Cwowv5KiYYWMQ0BoY+mfgONe
hjH/mGsRCnOoeCKf9bVyVPaGL8sjR7aweAOLFOKmDQKBgQDRX/N7FR6zkRng9MYR
OkngWylxSk72T0PN2b7NYieUSQN55Wt8cLxTQ2LWizfO2RPsh8uIczYGYpsk5FKc
NXcmQ2Ym4t+L7o0HC1HVmwuK35SbADSJ6V8fVBxxzA9acpKhP7iyuMYaKkElpcon
CbX4hQXed17xtXdy2NpgHAgFTwKBgQDvJ2dAeoWXILTdprzIHVnFr8xihPY//YZ0
vYrvokuHB4JCL/UIQ7zLvBBsswD63sQRqO/aWbS1/8rLquD9IOQ3vChpeAonaSrz
CLT3ddV6u6GtAboZKm2R02BaCwa0g5ocErp5zuzSUDz9MSvWp+96uvow5HQNNHRp
EFMKY5RpewKBgGvtsT42UeAwoQ10QBGrYV+0vnU23+NaUtJvN0r6GPr4dEFGwRSh
rIKjTvTXSQponjukeIe7FBNQizcGN4tsiCICRksvUhr4+luyOxoIVXfd7uXDwlGB
Klak7hC/Jv7x5qIWjegbFYtxUqnMf5uGBva346GdGSUx7QQXwuIeMQhDAoGBALDg
rL4EoD9ZQkvZITDEfHv4fKq0+kfzo3k+Ir7/gurYg9+eBpVZPA5XBrLOZcAl+E+z
acpNpJkjGYMu2/57UC9kq2LuFFx3rPtZCjcn4H9IvNfvOguY1LcQ5edS1l+2Icn3
lBG5GHCoRaNhtbGqPTXBin+Ux7xoelymZTR+1+p3AoGBAMNdrRNE5rcfJMst+uO1
dIzm65VQmVLl4LKNGcWuDOcuZB6u+irGqsnUbVYzVnZq+eqRgNALLgq4AwRKE9Mn
v/bh6N6RxFTEelk1IQk/cUAcAXmrZ2MRbyYgSIcQ+brxFkH1ben9LW8kQC6VOq7Y
O5Qs5vQ9gXQ1NQCSnjQW/LwH
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAw5jOYFegQhLzu54+uZID
lDFYOjSmLkEqzp4+O74pVqoPygROOFDSx/uJrwQ2hFJ7YivnHaJNm/N2qY0ZMdjh
or4pKmuWEu1ATr3mGRfX/KAXbevtFwh7D92/VsVmYwhELgNRkAAQ3cv5GJpLrzql
UcAPUvv3zrZuSNdwIaCHKpnXU2EwEGT9V+g5yb6q2harwoGiu+d4J9Kt5jYBJD58
hV44uSDNAtViSKpNN7BLXOTD9rAv89KFpV0CJNtkRUHqaBO7KnWbZ4u5/paZSnPw
WK6fTKqiNGiT/+1b9JCrQgPQ04YGrCgU9nehObbaSZT7SSE4ph6In6H4InhzYLPz
9QIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
