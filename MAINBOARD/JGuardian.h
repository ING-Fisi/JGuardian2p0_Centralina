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
MIIEvgIBADANBgkqhkiG9w0BAQEFAASCBKgwggSkAgEAAoIBAQDrs52Q5gTIA7XM
fxQadh7nL+MZEVY3d9XCxuzZG+JBgHNPshB7txQcRiJ8DhsdbGeSQm/V8nVhW8JR
YdLWLF2+UOxjYVgR15vs2ElRyBqPJlIY9DJ2caV0ieGynG3T+gVMU8UNOtcb6Wk4
rQCVqS6I/Kr+yy6psWXF1JWVVB/tAUPGxE2TNGz3Lr8GCy3BTcrcprghPGVs81I2
A2b2HmYZmfL9k5EM5IGhO/M4veBe+TUcAUra/T6VL9tZRB3sXgA5Rr5gs+gETp30
Ub/y88orwTp3ILm6dl3XCMIqLg17BiRY3d5TP/Cf2ARzBOoZ2hHrZvqcyuc++nh8
ufg7nFCDAgMBAAECggEASZG+1MN3Kpc9356qv7eu3aps0B5BMv8MkcdVlk7FyHw3
geCqlHMIq+qYSPB+NijoCxcBoV4UlVb2yEAodwFSIV1Q65Qu0SLjYIICIKy83YGw
jmlqdt3yLvX6pK1++nNHxBNBpmd/TQ8F8NLPI+eyxr9XAECbSAw/IAjCx+GCNY9e
D1/SxRikMpgBGcnIbQGlUoeK61UCzfz4z4kqzsjaISZiRzZBolKGV/EY8t6pioOS
RFdPHA7TQ34cGOW34qQ6V8RXvo/t7LX5K8t92vNfnkZD2O9/aJaDZ6mXz2gk9V0f
aaL76X8waqW4eOZRqEtOoik/dVA3qUDL6HXXz1M0wQKBgQDtHkYcJ5rHmRVNhuDm
KjHSDe/TQpGNyfafAKPNSOXIvN8Pik6/whYTc0hnw2ei1LQWLjn50n/Gkim/BV/a
A9aCq3Auv24O4xXmfFJlyNrzO2sHLSo/H9EdGSNxhX+U8A0Purv+c01N8RssnCTk
s6wepxssZeHveTwn/ISuSOiotQKBgQD+eHaOqwgox/iPAkhjIz9iYQZrSpg+a2y/
EOfuRsFdD9VgbUFNh9NtjETUMamVOmmakycV6/uGZlK0nlsx4fhcQ94tFALp5DOJ
fiV5688FX2Sw2JaP7ZGUdnMWdm2KS3j4gBEvgxmoRCLS2csqKNh2pwNmgs2S1fTp
9waH2yLvVwKBgQDsDuOFS/hPFRucHtbuzLrkf3NuQitdmN6o1J491IDOIxl+Axb6
2GHZ4z8F7gbSmCbgngyhpOoH6aMdxF/0TzXSyJHaOEF9GJ3I46O0KQ2wcErQzins
xeQMr+YVMe4dfA3ExwY4/tjK62k+NASWmjiUG5B11sfi/DLjLAV67KKSsQKBgQDQ
tgzHRxASIrGC2eR1K1u5XMrfBPeJeqJes4cGr5G4ulvQEswUwupuVzW8tF7avmYP
GdJc8IgD27jJ23gAmc4SHrgDUP5yx3BdvNEQBpBtX6g+Q+Z5deiJU/1g1xFQ9EXr
y15NEcHheMD3Hxq7IXUpHCJ12aKyZDnUC3+XvewRUQKBgAk+nczvF+6K01w+i+m8
KF4aaN0eUIi01pMYaDuJnNiCjwmeumZLhEqt3XI8ywmXc+q6UJK78z0xbg/Hdl8J
zatOLyOBuaXzInOxyODqdoY8wJ4wM9VNEOmUYSQCwWxK6X8eizKMUybeiIId3rry
uMDBQCQmY7IARBOdBzOy9MzP
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEA67OdkOYEyAO1zH8UGnYe
5y/jGRFWN3fVwsbs2RviQYBzT7IQe7cUHEYifA4bHWxnkkJv1fJ1YVvCUWHS1ixd
vlDsY2FYEdeb7NhJUcgajyZSGPQydnGldInhspxt0/oFTFPFDTrXG+lpOK0Alaku
iPyq/ssuqbFlxdSVlVQf7QFDxsRNkzRs9y6/BgstwU3K3Ka4ITxlbPNSNgNm9h5m
GZny/ZORDOSBoTvzOL3gXvk1HAFK2v0+lS/bWUQd7F4AOUa+YLPoBE6d9FG/8vPK
K8E6dyC5unZd1wjCKi4NewYkWN3eUz/wn9gEcwTqGdoR62b6nMrnPvp4fLn4O5xQ
gwIDAQAB
-----END PUBLIC KEY-----)";


#endif // JGUARDIAN_H
