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
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQCrVol57DOklGK1
CVXKHyfyzKSo6hTcWIidHmN0dlbaEp9McxtGRhtHWNst5fB5Sog7sqdLmtKcr+J8
EX6FbGlm3CioPJf7Y/3Q1UJ/GhEi+CUiiIEly4X5p1wbDgKGYiUqzQCIawICPOG0
9lu3na2TOAO34jUrmBjgRF2VuWqpcka/0QgBUjBX0IXAd/hknJrbb38SkghNSXwJ
rnWBg4l3bJN/T/RSuEFmQF5zb1OmJuDz/6LZESKL/u3uRMYEsjuX3ZfR1+pVPUkz
rM/eEzteO+ifYUh6T7bslncZNH4eyt2KMPoV8c4KSHY7xFGoIPyaurc8Mec2M2b6
eB4BEueXAgMBAAECggEAEjg0jEOCxliFGo0wkzq268m5JMEnkLrVZCfMGaFP4Qaj
6+Q9nT5tPiwDuqC97pfvXrHDunVvOfw2EE1n79Y0axy0MhenbbMXVXKoDI4ADoDm
qgJsAVHgIEkcsT/PIu0i2KdODDOc1hIVSkH8RM0+nO4S7yXd05Hr60U50mcSIYx5
xIinhE5caBCAzq+B6XjVRiaO6MAfb+0TeOHGfXCnrTRNxz59AMVOX5Sx7WFWGcNh
oSfWiejN84vwDLrW027G054SeHZNcz2Nm4/7sxBSx2NBHermuOZvi1eLkDlv0/Xp
Wkq1/quNTuHdXNubg+LS/XiCWFzlZFA9Fw5D4qUAWQKBgQDbYgWEZQPGsapvUqZc
/rOeuRpVKWDqNkY8QeWHb83EaLIVs8BdWhBtYJE9bI+nx8vW5a+wbcX4tE4tKP1W
SWECrwYBZZ6tUypzge0w00oNm+RWlgX5nwvdFZI23QA07/Dq7/gwAbbCNPNZU3Oe
AGoI4ZMnxPqJh1Daoi5s80a/rQKBgQDH750nX2fX31jb3i1F/fZBV3468baHZ6AN
a2O2vVz6qGNSbcTYWTfbe76462x0negCpxKAhBOXAN+alFEKVei0SPE5ig9dWdTL
4c/Pto2/rXnTKOkda3DMEqH9m6Oy0NJVCtilS0/NQlpbXZu8YTWdpPgbUTAHNA9G
igytrXwc0wKBgCMHI5pgBppTA8OCjs2KXWOaannugWrj/5LfcqaNU21oygZtDOna
14SfRpFoJAfF/uXxBnxFCrcLEvBi+xAr5zFmgK74ar2B6eVHeXeyRMCng23PxmR0
4JAMQaxA3SeWqADbD+WaYHPhwHkiufMgXc3NNpHDAb2zvVUrT/5VWZaBAoGAcPpU
mpAN1O1PgAafHKLyiV/QY6x8kS0cQxkA4p1Esht+7HA8wGhB6ROW5VWbFpa4KO+R
w+9eRoDm2amf1bBP67ggH3yFTCHb3k2+qUgl9z8mzQycFdTFi3un7/AH456ejBGx
9E2HTZyGBITz4NIpguhajs0kz506WIjfuzCCJqMCgYEA1LKBP/Xr2ngtoP7XB2nj
qowEyxxl0o/08HiZF0d5YzvqLsDrpfuiqt6SkXzwyMNdqAx+tFhI6MlrgBawMocY
Lue7myDhaTQXYb8c/4z7ABi/IuLNya9sZo+v3eGgr+o4NWn66Y+cjCaUbkG4Nsux
gg3fLoXvZxz3mMWO9SeKDLI=
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAq1aJeewzpJRitQlVyh8n
8sykqOoU3FiInR5jdHZW2hKfTHMbRkYbR1jbLeXweUqIO7KnS5rSnK/ifBF+hWxp
ZtwoqDyX+2P90NVCfxoRIvglIoiBJcuF+adcGw4ChmIlKs0AiGsCAjzhtPZbt52t
kzgDt+I1K5gY4ERdlblqqXJGv9EIAVIwV9CFwHf4ZJya229/EpIITUl8Ca51gYOJ
d2yTf0/0UrhBZkBec29Tpibg8/+i2REii/7t7kTGBLI7l92X0dfqVT1JM6zP3hM7
Xjvon2FIek+27JZ3GTR+HsrdijD6FfHOCkh2O8RRqCD8mrq3PDHnNjNm+ngeARLn
lwIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
