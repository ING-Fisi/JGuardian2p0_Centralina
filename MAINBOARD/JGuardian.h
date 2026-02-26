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
MIIEvwIBADANBgkqhkiG9w0BAQEFAASCBKkwggSlAgEAAoIBAQC1YPMaEwynTY92
hwG3kGTFDIufwaaf+t7C5WxKrXUXf7BaX6o02OUgUFLbRAe49CADVeyi2G8pB15/
BnLPJbXLlf8jOhgaL0l9rWE8+mGyoUKxeIWdr/DQ/sxoRfBbPZ1cezLkDaOqcvxj
b9NpKp+BtgY1gzo5HrXHeMMg+ZVlpnKe/F6FNdwvBjf4jt0y2rWNmbBs92oNrzqi
l3Goe+NPAn6fK/CUtI9b5KSarA4sSTzmv/SqEzcJqCtSGVC4GFAvrYARu6OT3Kb0
rUUKJr6dDYeLAIxrusa1HG3Tfg4bKxutSKZy5938BWyNM9x3iOeZxdBLVD9hVC3k
lh6E3wtBAgMBAAECggEAIgCg0lyL3LlfkbrRiZYaLg6iBjsJf6hKJoNX/8/wyYz4
hJi2kd2vZpVoUw632+Z4MefjysuEW060Wl/dGhRZtmbSQ8paRl5jCpp8RjAyLIiq
thaABgW7wZJiw5GI87HjVDkMW1BrREL2KbYHDgodiPWUyGdnfNnS/igXfJENftaa
a9owmEUI79anFykW9K9sZgsMtR8EJ2MYis7+BycQqAT8UjjyQk87MMKn6xpt4wg2
JbJq+zNdUhn4E9HOyCpmQg6YlIPdTqOtIQpLtzwcwEy5asSbwTvvxbSrdTsaX/uU
FRF/dRE94nQaAjJbwNIfFsM5f1Sz881HMi2f0ZIo+QKBgQDkeXEUU8Q/asRuK5Jt
QZDUQ6HI3bu7GE1xCGzREAnYeU3nCcXu8KaFVLqa6aAq3NJRxFgrnkuKKOqAWalY
VEMmYEntexegCDkrAkQGka0TKt5GQCnIa1d93/idt4oI/LG7/0G/OqgV5Xw2RYxe
nrVAHPV63lyML/FI1h8oyuN5LwKBgQDLOv5B7qYjL93LWLahvzsa5Iv0ZDCyXgom
U9+Dq80E+lgHPkZIavkL0fNOdTI09b1Scd1qVIjc0EDEz/mQP6KwHTeYBkZLQUXO
nLNoMgz8U1tvT3bSjIAZ/8M7Nkd1XVw+HoMpmAALBZ3qAuKrPxiVggQ2M17l+3oW
CL0DVCzGjwKBgQCxCSEEHTxt329B5uVZX3q334gXOyliehxXv62B+amHYcdphPso
gLSnj9Xgf7MqQ119GmUvt0LVVYsP1WoRFYnKzMW8DKtrx7N0jhbj+DFiLs95I/K8
Z+CtmsTsgPGmsRePkuUBJpRkEyRCcXWpQ9UyTr4wbOjNf8C5LaGLXFsS5QKBgQDD
wQEjVNImVnbW5Y6U4fP2hWnhb5gQVtCD9on29Ea4osKjx3I/UvqsTgCD9BL2PDWt
8guJ3f8uYlHgwUrrjMARzzK7dl/DIQ4yY3HTzVIAwfHyl6ImUDsbz+WnZTMTc2fk
VdOU/tobw79Fpp3awR3W9LNF2dlwwPfpvWUCjdPLNQKBgQCR0I43mXtqoBbj32Us
9gh2h8PS430xibcIwrlbHlVF6lplGbX3TQBEwcno1s+kLzc4M2OPIzjD5n8f7/TQ
w9HTIJh7IVqsHGO//wne3BYQySLpG4s3o18LOw8aWo+J5gfNP6gGLvuXbTacg4XG
Ml2bz2AxwQAQKi/+niQTgOnMZg==
-----END PRIVATE KEY-----)";

std::string rsa_publ_key = R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAtWDzGhMMp02PdocBt5Bk
xQyLn8Gmn/rewuVsSq11F3+wWl+qNNjlIFBS20QHuPQgA1XsothvKQdefwZyzyW1
y5X/IzoYGi9Jfa1hPPphsqFCsXiFna/w0P7MaEXwWz2dXHsy5A2jqnL8Y2/TaSqf
gbYGNYM6OR61x3jDIPmVZaZynvxehTXcLwY3+I7dMtq1jZmwbPdqDa86opdxqHvj
TwJ+nyvwlLSPW+SkmqwOLEk85r/0qhM3CagrUhlQuBhQL62AEbujk9ym9K1FCia+
nQ2HiwCMa7rGtRxt034OGysbrUimcufd/AVsjTPcd4jnmcXQS1Q/YVQt5JYehN8L
QQIDAQAB
-----END PUBLIC KEY-----)";



#endif // JGUARDIAN_H
