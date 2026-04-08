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

//*******************************************************************************************//

#define CURL_GETURI_MODBUS_EP1 "http://10.100.0.77/get_modbus"
#define CURL_GETURI_RELE_EP1 "http://10.100.0.77/get_rele_status"
#define CURL_SETURI_EP1 "http://10.100.0.77/set_rele"

#define CURL_GETURI_MODBUS_EP2 "http://10.100.0.78/get_modbus"
#define CURL_GETURI_RELE_EP2 "http://10.100.0.78/get_rele_status"
#define CURL_SETURI_EP2 "http://10.100.0.78/set_rele"

#define CURL_GETURI_MODBUS_EP3 "http://10.100.0.79/get_modbus"
#define CURL_GETURI_RELE_EP3 "http://10.100.0.79/get_rele_status"
#define CURL_SETURI_EP3 "http://10.100.0.79/set_rele"


#define CURL_GETURI_MODBUS_MP1 "http://10.100.0.66/get_modbus"
#define CURL_GETURI_RELE_MP1 "http://10.100.0.66/get_rele_status"
#define CURL_SETURI_MP1 "http://10.100.0.66/set_rele"

#define CURL_GETURI_MODBUS_MP2 "http://10.100.0.67/get_modbus"
#define CURL_GETURI_RELE_MP2 "http://10.100.0.67/get_rele_status"
#define CURL_SETURI_MP2 "http://10.100.0.67/set_rele"


#define CURL_GETURI_RELE_JK1 "http://10.100.0.88/get_rele_status"
#define CURL_SETURI_JK1 "http://10.100.0.88/set_rele"

#define CURL_GETURI_RELE_JK2 "http://10.100.0.89/get_rele_status"
#define CURL_SETURI_JK2 "http://10.100.0.89/set_rele"


#define CURL_GETURI_RELE_SP1 "http://10.100.0.91/get_rele_status"
#define CURL_SETURI_SP1 "http://10.100.0.91/set_rele"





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

#define DEVICE "obilatina_1"

#define ADDRESS_RT  "mqtt://mqtt.geiantincendio.it:1883"
#define CLIENTID    "projects/jguardian/locations/europe-west1/registries/j-guardian-v1/devices/Device-obilatina_1"
#define TOPIC_RT    "/application/jguardian/devices/Device-obilatina_1/events"
#define TOPIC_SUB   "/application/jguardian/devices/Device-obilatina_1/commands/#"
#define QOS         1
#define TIMEOUT    200000L

#define REMOTE_START "{\"c\":\"start\"}"
#define REMOTE_STOP "{\"c\":\"stop\"}"

#define REMOTE_RELE_CAMERA_ON "{\"c\":\"2\",\"m\":\"obilatina_1_rele_camera\",\"v\":\"1\"}"
#define REMOTE_RELE_CAMERA_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_rele_camera\",\"v\":\"0\"}"
#define REMOTE_RELE_LUCI_ON "{\"c\":\"2\",\"m\":\"obilatina_1_rele_luci\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCI_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_rele_luci\",\"v\":\"0\"}"

#define REMOTE_RELE_LUCE_ROSSA_ON "{\"c\":\"2\",\"m\":\"obilatina_1_led_rosso\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCE_ROSSA_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_led_rosso\",\"v\":\"0\"}"

#define REMOTE_RELE_LUCE_VERDE_ON "{\"c\":\"2\",\"m\":\"obilatina_1_led_verde\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCE_VERDE_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_led_verde\",\"v\":\"0\"}"

#define REMOTE_START_EP1 "{\"c\":\"2\",\"m\":\"obilatina_1_start_ep1\",\"v\":\"1\"}"
#define REMOTE_INIB_EP1_ON "{\"c\":\"2\",\"m\":\"obilatina_1_inib_ep1\",\"v\":\"1\"}"
#define REMOTE_INIB_EP1_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_inib_ep1\",\"v\":\"0\"}"
#define REMOTE_STOP_EP1 "{\"c\":\"2\",\"m\":\"obilatina_1_stop_ep1\",\"v\":\"1\"}"
#define REMOTE_RESET_EP1 "{\"c\":\"2\",\"m\":\"obilatina_1_reset_ep1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP1_ON "{\"c\":\"2\",\"m\":\"obilatina_1_evaux_ep1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP1_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_evaux_ep1\",\"v\":\"0\"}"

#define REMOTE_START_EP2 "{\"c\":\"2\",\"m\":\"obilatina_1_start_ep2\",\"v\":\"1\"}"
#define REMOTE_INIB_EP2_ON "{\"c\":\"2\",\"m\":\"obilatina_1_inib_ep2\",\"v\":\"1\"}"
#define REMOTE_INIB_EP2_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_inib_ep2\",\"v\":\"0\"}"
#define REMOTE_STOP_EP2 "{\"c\":\"2\",\"m\":\"obilatina_1_stop_ep2\",\"v\":\"1\"}"
#define REMOTE_RESET_EP2 "{\"c\":\"2\",\"m\":\"obilatina_1_reset_ep2\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP2_ON "{\"c\":\"2\",\"m\":\"obilatina_1_evaux_ep2\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP2_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_evaux_ep2\",\"v\":\"0\"}"

#define REMOTE_START_EP3 "{\"c\":\"2\",\"m\":\"obilatina_1_start_ep3\",\"v\":\"1\"}"
#define REMOTE_INIB_EP3_ON "{\"c\":\"2\",\"m\":\"obilatina_1_inib_ep3\",\"v\":\"1\"}"
#define REMOTE_INIB_EP3_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_inib_ep3\",\"v\":\"0\"}"
#define REMOTE_STOP_EP3 "{\"c\":\"2\",\"m\":\"obilatina_1_stop_ep3\",\"v\":\"1\"}"
#define REMOTE_RESET_EP3 "{\"c\":\"2\",\"m\":\"obilatina_1_reset_ep3\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP3_ON "{\"c\":\"2\",\"m\":\"obilatina_1_evaux_ep3\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP3_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_evaux_ep3\",\"v\":\"0\"}"

#define REMOTE_START_MP1 "{\"c\":\"2\",\"m\":\"obilatina_1_start_mp1\",\"v\":\"1\"}"
#define REMOTE_INIB_MP1_ON "{\"c\":\"2\",\"m\":\"obilatina_1_inib_mp1\",\"v\":\"1\"}"
#define REMOTE_INIB_MP1_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_inib_mp1\",\"v\":\"0\"}"
#define REMOTE_STOP_MP1 "{\"c\":\"2\",\"m\":\"obilatina_1_stop_mp1\",\"v\":\"1\"}"
#define REMOTE_RESET_MP1 "{\"c\":\"2\",\"m\":\"obilatina_1_reset_mp1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP1_ON "{\"c\":\"2\",\"m\":\"obilatina_1_evaux_mp1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP1_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_evaux_mp1\",\"v\":\"0\"}"

#define REMOTE_START_MP2 "{\"c\":\"2\",\"m\":\"obilatina_1_start_mp2\",\"v\":\"1\"}"
#define REMOTE_INIB_MP2_ON "{\"c\":\"2\",\"m\":\"obilatina_1_inib_mp2\",\"v\":\"1\"}"
#define REMOTE_INIB_MP2_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_inib_mp2\",\"v\":\"0\"}"
#define REMOTE_STOP_MP2 "{\"c\":\"2\",\"m\":\"obilatina_1_stop_mp2\",\"v\":\"1\"}"
#define REMOTE_RESET_MP2 "{\"c\":\"2\",\"m\":\"obilatina_1_reset_mp2\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP2_ON "{\"c\":\"2\",\"m\":\"obilatina_1_evaux_mp2\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP2_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_evaux_mp2\",\"v\":\"0\"}"


#define REMOTE_START_JK1 "{\"c\":\"2\",\"m\":\"obilatina_1_start_jk1\",\"v\":\"1\"}"
#define REMOTE_STOP_JK1 "{\"c\":\"2\",\"m\":\"obilatina_1_start_jk1\",\"v\":\"0\"}"
#define REMOTE_INIB_JK1_ON "{\"c\":\"2\",\"m\":\"obilatina_1_inib_jk1\",\"v\":\"1\"}"
#define REMOTE_INIB_JK1_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_inib_jk1\",\"v\":\"0\"}"


#define REMOTE_START_JK2 "{\"c\":\"2\",\"m\":\"obilatina_1_start_jk2\",\"v\":\"1\"}"
#define REMOTE_STOP_JK2 "{\"c\":\"2\",\"m\":\"obilatina_1_start_jk2\",\"v\":\"0\"}"
#define REMOTE_INIB_JK2_ON "{\"c\":\"2\",\"m\":\"obilatina_1_inib_jk2\",\"v\":\"1\"}"
#define REMOTE_INIB_JK2_OFF "{\"c\":\"2\",\"m\":\"obilatina_1_inib_jk2\",\"v\":\"0\"}"


#define REMOTE_START_SP1 "{\"c\":\"2\",\"m\":\"obilatina_1_ev_spk1\",\"v\":\"1\"}"
#define REMOTE_STOP_SP1 "{\"c\":\"2\",\"m\":\"obilatina_1_ev_spk1\",\"v\":\"0\"}"

#define REMOTE_START_SP2 "{\"c\":\"2\",\"m\":\"obilatina_1_ev_spk2\",\"v\":\"1\"}"
#define REMOTE_STOP_SP2 "{\"c\":\"2\",\"m\":\"obilatina_1_ev_spk2\",\"v\":\"0\"}"

#define REMOTE_START_SP3 "{\"c\":\"2\",\"m\":\"obilatina_1_ev_spk3\",\"v\":\"1\"}"
#define REMOTE_STOP_SP3 "{\"c\":\"2\",\"m\":\"obilatina_1_ev_spk3\",\"v\":\"0\"}"

#define REMOTE_START_SP4 "{\"c\":\"2\",\"m\":\"obilatina_1_ev_spk4\",\"v\":\"1\"}"
#define REMOTE_STOP_SP4 "{\"c\":\"2\",\"m\":\"obilatina_1_ev_spk4\",\"v\":\"0\"}"

#define REMOTE_START_VPN "{\"c\":\"2\",\"m\":\"obilatina_1_vpn\",\"v\":\"1\"}"
#define REMOTE_STOP_VPN "{\"c\":\"2\",\"m\":\"obilatina_1_vpn\",\"v\":\"0\"}"

#define REMOTE_REBOOT "{\"c\":\"2\",\"m\":\"obilatina_1_reboot\",\"v\":\"1\"}"



//********************************STATI RELE*******************************************//

#define RELE_CAMERA_STATO "obilatina_1_rele_camera"
#define RELE_LUCI_STATO "obilatina_1_rele_luci"

#define RELE_START_EP1_STATO "obilatina_1_start_ep1"
#define RELE_STOP_EP1_STATO "obilatina_1_stop_ep1"
#define RELE_INIB_EP1_STATO "obilatina_1_inib_ep1"
#define RELE_RESET_EP1_STATO "obilatina_1_reset_ep1"
#define RELE_EVAUX_EP1_STATO "obilatina_1_evaux_ep1"
#define STATUS_EP1_STATO "obilatina_1_status_ep1"

#define RELE_START_EP2_STATO "obilatina_1_start_ep2"
#define RELE_STOP_EP2_STATO "obilatina_1_stop_ep2"
#define RELE_INIB_EP2_STATO "obilatina_1_inib_ep2"
#define RELE_RESET_EP2_STATO "obilatina_1_reset_ep2"
#define RELE_EVAUX_EP2_STATO "obilatina_1_evaux_ep2"
#define STATUS_EP2_STATO "obilatina_1_status_ep2"

#define RELE_START_EP3_STATO "obilatina_1_start_ep3"
#define RELE_STOP_EP3_STATO "obilatina_1_stop_ep3"
#define RELE_INIB_EP3_STATO "obilatina_1_inib_ep3"
#define RELE_RESET_EP3_STATO "obilatina_1_reset_ep3"
#define RELE_EVAUX_EP3_STATO "obilatina_1_evaux_ep3"
#define STATUS_EP3_STATO "obilatina_1_status_ep3"


#define RELE_START_MP1_STATO "obilatina_1_start_mp1"
#define RELE_STOP_MP1_STATO "obilatina_1_stop_mp1"
#define RELE_INIB_MP1_STATO "obilatina_1_inib_mp1"
#define RELE_RESET_MP1_STATO "obilatina_1_reset_mp1"
#define RELE_EVAUX_MP1_STATO "obilatina_1_evaux_mp1"
#define STATUS_MP1_STATO "obilatina_1_status_mp1"



#define RELE_START_MP2_STATO "obilatina_1_start_mp2"
#define RELE_STOP_MP2_STATO "obilatina_1_stop_mp2"
#define RELE_INIB_MP2_STATO "obilatina_1_inib_mp2"
#define RELE_RESET_MP2_STATO "obilatina_1_reset_mp2"
#define RELE_EVAUX_MP2_STATO "obilatina_1_evaux_mp2"
#define STATUS_MP2_STATO "obilatina_1_status_mp2"



#define RELE_START_JK1_STATO "obilatina_1_start_jk1"
#define RELE_INIB_JK1_STATO "obilatina_1_inib_jk1"
#define STATUS_JK1_STATO "obilatina_1_status_jk1"


#define RELE_START_JK2_STATO "obilatina_1_start_jk2"
#define RELE_INIB_JK2_STATO "obilatina_1_inib_jk2"
#define STATUS_JK2_STATO "obilatina_1_status_jk2"


#define RELE_START_SP1_STATO "obilatina_1_ev_spk1"
#define RELE_START_SP2_STATO "obilatina_1_ev_spk2"
#define RELE_START_SP3_STATO "obilatina_1_ev_spk3"
#define RELE_START_SP4_STATO "obilatina_1_ev_spk4"
#define STATUS_SP_STATO "obilatina_1_status_sp"


#define LAST_COMMAND_RECEIVED "obilatina_1_last_command_recv"




#define LIVELLO_PRESSIONE "obilatina_1_pressione"
#define LIVELLO_LIVELLO "obilatina_1_livello"

#define VPN_STATE "obilatina_1_vpn"
#define VPN_IP "obilatina_1_vpn_ip"

#define RELE_LED_ROSSO "obilatina_1_led_rosso"
#define RELE_LED_VERDE "obilatina_1_led_verde"
#define BUTTON_VALIDATE_STATE "obilatina_1_btn_validate"





#endif // COMMAND_H
