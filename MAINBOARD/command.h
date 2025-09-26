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

#define CURL_GETURI_MODBUS_EP1 "http://10.100.0.77/get_modbus"
#define CURL_GETURI_RELE_EP1 "http://10.100.0.77/get_rele_status"
#define CURL_SETURI_EP1 "http://10.100.0.77/set_rele"

#define CURL_GETURI_MODBUS_EP2 "http://10.100.0.78/get_modbus"
#define CURL_GETURI_RELE_EP2 "http://10.100.0.78/get_rele_status"
#define CURL_SETURI_EP2 "http://10.100.0.78/set_rele"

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

#define DEVICE "decbell_1"

#define ADDRESS_RT  "mqtt://mqtt.geiantincendio.it:1883"
#define CLIENTID    "projects/jguardian/locations/europe-west1/registries/j-guardian-v1/devices/Device-decbell_1"
#define TOPIC_RT    "/application/jguardian/devices/Device-decbell_1/events"
#define TOPIC_SUB   "/application/jguardian/devices/Device-decbell_1/commands/#"
#define QOS         1
#define TIMEOUT    200000L


#define REMOTE_START "{\"c\":\"start\"}"
#define REMOTE_STOP "{\"c\":\"stop\"}"

#define REMOTE_RELE_CAMERA_ON "{\"c\":\"2\",\"m\":\"decbell_1_rele_camera\",\"v\":\"1\"}"
#define REMOTE_RELE_CAMERA_OFF "{\"c\":\"2\",\"m\":\"decbell_1_rele_camera\",\"v\":\"0\"}"
#define REMOTE_RELE_LUCI_ON "{\"c\":\"2\",\"m\":\"decbell_1_rele_luci\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCI_OFF "{\"c\":\"2\",\"m\":\"decbell_1_rele_luci\",\"v\":\"0\"}"

#define REMOTE_START_EP1 "{\"c\":\"2\",\"m\":\"decbell_1_start_ep1\",\"v\":\"1\"}"
#define REMOTE_INIB_EP1_ON "{\"c\":\"2\",\"m\":\"decbell_1_inib_ep1\",\"v\":\"1\"}"
#define REMOTE_INIB_EP1_OFF "{\"c\":\"2\",\"m\":\"decbell_1_inib_ep1\",\"v\":\"0\"}"
#define REMOTE_STOP_EP1 "{\"c\":\"2\",\"m\":\"decbell_1_stop_ep1\",\"v\":\"1\"}"
#define REMOTE_RESET_EP1 "{\"c\":\"2\",\"m\":\"decbell_1_reset_ep1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP1_ON "{\"c\":\"2\",\"m\":\"decbell_1_evaux_ep1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP1_OFF "{\"c\":\"2\",\"m\":\"decbell_1_evaux_ep1\",\"v\":\"0\"}"

#define REMOTE_START_EP2 "{\"c\":\"2\",\"m\":\"decbell_1_start_ep2\",\"v\":\"1\"}"
#define REMOTE_INIB_EP2_ON "{\"c\":\"2\",\"m\":\"decbell_1_inib_ep2\",\"v\":\"1\"}"
#define REMOTE_INIB_EP2_OFF "{\"c\":\"2\",\"m\":\"decbell_1_inib_ep2\",\"v\":\"0\"}"
#define REMOTE_STOP_EP2 "{\"c\":\"2\",\"m\":\"decbell_1_stop_ep2\",\"v\":\"1\"}"
#define REMOTE_RESET_EP2 "{\"c\":\"2\",\"m\":\"decbell_1_reset_ep2\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP2_ON "{\"c\":\"2\",\"m\":\"decbell_1_evaux_ep2\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP2_OFF "{\"c\":\"2\",\"m\":\"decbell_1_evaux_ep2\",\"v\":\"0\"}"

#define REMOTE_START_JK "{\"c\":\"2\",\"m\":\"decbell_1_start_jk\",\"v\":\"1\"}"
#define REMOTE_STOP_JK "{\"c\":\"2\",\"m\":\"decbell_1_start_jk\",\"v\":\"0\"}"
#define REMOTE_INIB_JK_ON "{\"c\":\"2\",\"m\":\"decbell_1_inib_jk\",\"v\":\"1\"}"
#define REMOTE_INIB_JK_OFF "{\"c\":\"2\",\"m\":\"decbell_1_inib_jk\",\"v\":\"0\"}"

#define REMOTE_START_VPN "{\"c\":\"2\",\"m\":\"decbell_1_vpn\",\"v\":\"1\"}"
#define REMOTE_STOP_VPN "{\"c\":\"2\",\"m\":\"decbell_1_vpn\",\"v\":\"0\"}"

//********************************STATI RELE*******************************************//

#define RELE_CAMERA_STATO "decbell_1_rele_camera"
#define RELE_LUCI_STATO "decbell_1_rele_luci"

#define RELE_START_EP1_STATO "decbell_1_start_ep1"
#define RELE_STOP_EP1_STATO "decbell_1_stop_ep1"
#define RELE_INIB_EP1_STATO "decbell_1_inib_ep1"
#define RELE_RESET_EP1_STATO "decbell_1_reset_ep1"
#define RELE_EVAUX_EP1_STATO "decbell_1_evaux_ep1"

#define RELE_START_EP2_STATO "decbell_1_start_ep2"
#define RELE_STOP_EP2_STATO "decbell_1_stop_ep2"
#define RELE_INIB_EP2_STATO "decbell_1_inib_ep2"
#define RELE_RESET_EP2_STATO "decbell_1_reset_ep2"
#define RELE_EVAUX_EP2_STATO "decbell_1_evaux_ep2"

#define RELE_START_JK_STATO "decbell_1_start_jk"
#define RELE_INIB_JK_STATO "decbell_1_inib_jk"

#define LIVELLO_PRESSIONE1 "decbell_1_pressione2"
#define LIVELLO_PRESSIONE2 "decbell_1_livello"

#define VPN_STATE "decbell_1_vpn"
#define VPN_IP "decbell_1_vpn_ip"

//************************************************************************************************//



#endif // COMMAND_H
