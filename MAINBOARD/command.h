#ifndef COMMAND_H
#define COMMAND_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include "MQTTAsync.h"
#include <iostream>
#include <curl/curl.h>
//#include <string>


//*******************************************************************************************//

#define CURL_GETURI_MODBUS_MP1 "http://10.100.0.66/get_modbus"
#define CURL_GETURI_RELE_MP1 "http://10.100.0.66/get_rele_status"
#define CURL_SETURI_MP1 "http://10.100.0.66/set_rele"

#define CURL_GETURI_MODBUS_MP2 "http://10.100.0.67/get_modbus"
#define CURL_GETURI_RELE_MP2 "http://10.100.0.67/get_rele_status"
#define CURL_SETURI_MP2 "http://10.100.0.67/set_rele"

#define CURL_GETURI_RELE_JK "http://10.100.0.88/get_rele_status"
#define CURL_SETURI_JK "http://10.100.0.88/set_rele"


#define RESET_GPIO "RELE[0][0]"
#define SET_RELE1_ON "RELE[1][1]"
#define SET_RELE1_OFF "RELE[1][0]"
#define SET_RELE2_ON "RELE[2][1]"
#define SET_RELE2_OFF "RELE[2][0]"
#define SET_RELE3_ON "RELE[3][1]"
#define SET_RELE3_OFF "RELE[3][0]"
#define SET_RELE4_ON "RELE[4][1]"
#define SET_RELE4_OFF "RELE[4][0]"
#define SET_RELE5_ON "RELE[5][1]"
#define SET_RELE5_OFF "RELE[5][0]"
#define SET_RELE6_ON "RELE[6][1]"
#define SET_RELE6_OFF "RELE[6][0]"

//***********************************************************************************************//

#define DEVICE "decpad_1"

#define ADDRESS_RT  "mqtt://mqtt.geiantincendio.it:1883"
#define CLIENTID    "projects/jguardian/locations/europe-west1/registries/j-guardian-v1/devices/Device-decpad_1"
#define TOPIC_RT    "/application/jguardian/devices/Device-decpad_1/events"
#define TOPIC_SUB   "/application/jguardian/devices/Device-decpad_1/commands/#"
#define QOS         2
#define TIMEOUT    200000L

#define REMOTE_START "{\"c\":\"start\"}"
#define REMOTE_STOP "{\"c\":\"stop\"}"

#define REMOTE_RELE_CAMERA_ON "{\"c\":\"2\",\"m\":\"decpad_1_rele_camera\",\"v\":\"1\"}"
#define REMOTE_RELE_CAMERA_OFF "{\"c\":\"2\",\"m\":\"decpad_1_rele_camera\",\"v\":\"0\"}"
#define REMOTE_RELE_LUCI_ON "{\"c\":\"2\",\"m\":\"decpad_1_rele_luci\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCI_OFF "{\"c\":\"2\",\"m\":\"decpad_1_rele_luci\",\"v\":\"0\"}"

#define REMOTE_RELE_LUCE_ROSSA_ON "{\"c\":\"2\",\"m\":\"decpad_1_led_rosso\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCE_ROSSA_OFF "{\"c\":\"2\",\"m\":\"decpad_1_led_rosso\",\"v\":\"0\"}"

#define REMOTE_RELE_LUCE_VERDE_ON "{\"c\":\"2\",\"m\":\"decpad_1_led_verde\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCE_VERDE_OFF "{\"c\":\"2\",\"m\":\"decpad_1_led_verde\",\"v\":\"0\"}"



#define REMOTE_START_MP1 "{\"c\":\"2\",\"m\":\"decpad_1_start_mp1\",\"v\":\"1\"}"
#define REMOTE_INIB_MP1_ON "{\"c\":\"2\",\"m\":\"decpad_1_inib_mp1\",\"v\":\"1\"}"
#define REMOTE_INIB_MP1_OFF "{\"c\":\"2\",\"m\":\"decpad_1_inib_mp1\",\"v\":\"0\"}"
#define REMOTE_STOP_MP1 "{\"c\":\"2\",\"m\":\"decpad_1_stop_mp1\",\"v\":\"1\"}"
#define REMOTE_RESET_MP1 "{\"c\":\"2\",\"m\":\"decpad_1_reset_mp1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP1_ON "{\"c\":\"2\",\"m\":\"decpad_1_evaux_mp1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP1_OFF "{\"c\":\"2\",\"m\":\"decpad_1_evaux_mp1\",\"v\":\"0\"}"

#define REMOTE_START_MP2 "{\"c\":\"2\",\"m\":\"decpad_1_start_mp2\",\"v\":\"1\"}"
#define REMOTE_INIB_MP2_ON "{\"c\":\"2\",\"m\":\"decpad_1_inib_mp2\",\"v\":\"1\"}"
#define REMOTE_INIB_MP2_OFF "{\"c\":\"2\",\"m\":\"decpad_1_inib_mp2\",\"v\":\"0\"}"
#define REMOTE_STOP_MP2 "{\"c\":\"2\",\"m\":\"decpad_1_stop_mp2\",\"v\":\"1\"}"
#define REMOTE_RESET_MP2 "{\"c\":\"2\",\"m\":\"decpad_1_reset_mp2\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP2_ON "{\"c\":\"2\",\"m\":\"decpad_1_evaux_mp2\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP2_OFF "{\"c\":\"2\",\"m\":\"decpad_1_evaux_mp2\",\"v\":\"0\"}"

#define REMOTE_START_JK "{\"c\":\"2\",\"m\":\"decpad_1_start_jk\",\"v\":\"1\"}"
#define REMOTE_STOP_JK "{\"c\":\"2\",\"m\":\"decpad_1_start_jk\",\"v\":\"0\"}"
#define REMOTE_INIB_JK_ON "{\"c\":\"2\",\"m\":\"decpad_1_inib_jk\",\"v\":\"1\"}"
#define REMOTE_INIB_JK_OFF "{\"c\":\"2\",\"m\":\"decpad_1_inib_jk\",\"v\":\"0\"}"


#define REMOTE_START_VPN "{\"c\":\"2\",\"m\":\"decpad_1_vpn\",\"v\":\"1\"}"
#define REMOTE_STOP_VPN "{\"c\":\"2\",\"m\":\"decpad_1_vpn\",\"v\":\"0\"}"

//********************************STATI RELE*******************************************//

#define RELE_CAMERA_STATO "decpad_1_rele_camera"
#define RELE_LUCI_STATO "decpad_1_rele_luci"

#define RELE_START_MP1_STATO "decpad_1_start_mp1"
#define RELE_STOP_MP1_STATO "decpad_1_stop_mp1"
#define RELE_INIB_MP1_STATO "decpad_1_inib_mp1"
#define RELE_RESET_MP1_STATO "decpad_1_reset_mp1"
#define RELE_EVAUX_MP1_STATO "decpad_1_evaux_mp1"
#define RELE_EVAUX_MP1_STATO "decpad_1_evaux_mp1"
#define STATUS_MP1_STATO "decpad_1_status_mp1"


#define RELE_START_MP2_STATO "decpad_1_start_mp2"
#define RELE_STOP_MP2_STATO "decpad_1_stop_mp2"
#define RELE_INIB_MP2_STATO "decpad_1_inib_mp2"
#define RELE_RESET_MP2_STATO "decpad_1_reset_mp2"
#define RELE_EVAUX_MP2_STATO "decpad_1_evaux_mp2"
#define STATUS_MP2_STATO "decpad_1_status_mp2"


#define RELE_START_JK_STATO "decpad_1_start_jk"
#define RELE_INIB_JK_STATO "decpad_1_inib_jk"
#define STATUS_JK_STATO "decpad_1_status_jk"


#define LIVELLO_PRESSIONE "decpad_1_pressione"
#define LIVELLO_LIVELLO "decpad_1_livello"

#define VPN_STATE "decpad_1_vpn"
#define VPN_IP "decpad_1_vpn_ip"

#define RELE_LED_ROSSO "decpad_1_led_rosso"
#define RELE_LED_VERDE "decpad_1_led_verde"
#define BUTTON_VALIDATE_STATE "decpad_1_btn_validate"


#endif // COMMAND_H
