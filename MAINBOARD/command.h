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

#define CURL_GETURI_MODBUS_MP1 "http://10.100.0.66/get_modbus"
#define CURL_GETURI_RELE_MP1 "http://10.100.0.66/get_rele_status"
#define CURL_SETURI_MP1 "http://10.100.0.66/set_rele"

#define CURL_GETURI_RELE_JK "http://10.100.0.88/get_rele_status"
#define CURL_SETURI_JK "http://10.100.0.88/set_rele"

#define CURL_GETURI_RELE_SP "http://10.100.0.91/get_rele_status"
#define CURL_SETURI_SP "http://10.100.0.91/set_rele"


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

#ifdef CUNEO_1

#define DEVICE "obicuneo_1"

#define ADDRESS_RT  "mqtt://mqtt.geiantincendio.it:1883"
#define CLIENTID    "projects/jguardian/locations/europe-west1/registries/j-guardian-v1/devices/Device-obicuneo_1"
#define TOPIC_RT    "/application/jguardian/devices/Device-obicuneo_1/events"
#define TOPIC_SUB   "/application/jguardian/devices/Device-obicuneo_1/commands/#"
#define QOS         1
#define TIMEOUT    200000L

#define REMOTE_START "{\"c\":\"start\"}"
#define REMOTE_STOP "{\"c\":\"stop\"}"

#define REMOTE_RELE_CAMERA_ON "{\"c\":\"2\",\"m\":\"obicuneo_1_rele_camera\",\"v\":\"1\"}"
#define REMOTE_RELE_CAMERA_OFF "{\"c\":\"2\",\"m\":\"obicuneo_1_rele_camera\",\"v\":\"0\"}"
#define REMOTE_RELE_LUCI_ON "{\"c\":\"2\",\"m\":\"obicuneo_1_rele_luci\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCI_OFF "{\"c\":\"2\",\"m\":\"obicuneo_1_rele_luci\",\"v\":\"0\"}"

#define REMOTE_RELE_LUCE_ROSSA_ON "{\"c\":\"2\",\"m\":\"obicuneo_1_led_rosso\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCE_ROSSA_OFF "{\"c\":\"2\",\"m\":\"obicuneo_1_led_rosso\",\"v\":\"0\"}"

#define REMOTE_RELE_LUCE_VERDE_ON "{\"c\":\"2\",\"m\":\"obicuneo_1_led_verde\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCE_VERDE_OFF "{\"c\":\"2\",\"m\":\"obicuneo_1_led_verde\",\"v\":\"0\"}"

#define REMOTE_START_EP1 "{\"c\":\"2\",\"m\":\"obicuneo_1_start_ep1\",\"v\":\"1\"}"
#define REMOTE_INIB_EP1_ON "{\"c\":\"2\",\"m\":\"obicuneo_1_inib_ep1\",\"v\":\"1\"}"
#define REMOTE_INIB_EP1_OFF "{\"c\":\"2\",\"m\":\"obicuneo_1_inib_ep1\",\"v\":\"0\"}"
#define REMOTE_STOP_EP1 "{\"c\":\"2\",\"m\":\"obicuneo_1_stop_ep1\",\"v\":\"1\"}"
#define REMOTE_RESET_EP1 "{\"c\":\"2\",\"m\":\"obicuneo_1_reset_ep1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP1_ON "{\"c\":\"2\",\"m\":\"obicuneo_1_evaux_ep1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP1_OFF "{\"c\":\"2\",\"m\":\"obicuneo_1_evaux_ep1\",\"v\":\"0\"}"

#define REMOTE_START_MP1 "{\"c\":\"2\",\"m\":\"obicuneo_1_start_mp1\",\"v\":\"1\"}"
#define REMOTE_INIB_MP1_ON "{\"c\":\"2\",\"m\":\"obicuneo_1_inib_mp1\",\"v\":\"1\"}"
#define REMOTE_INIB_MP1_OFF "{\"c\":\"2\",\"m\":\"obicuneo_1_inib_mp1\",\"v\":\"0\"}"
#define REMOTE_STOP_MP1 "{\"c\":\"2\",\"m\":\"obicuneo_1_stop_mp1\",\"v\":\"1\"}"
#define REMOTE_RESET_MP1 "{\"c\":\"2\",\"m\":\"obicuneo_1_reset_mp1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP1_ON "{\"c\":\"2\",\"m\":\"obicuneo_1_evaux_mp1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP1_OFF "{\"c\":\"2\",\"m\":\"obicuneo_1_evaux_mp1\",\"v\":\"0\"}"

#define REMOTE_START_JK "{\"c\":\"2\",\"m\":\"obicuneo_1_start_jk\",\"v\":\"1\"}"
#define REMOTE_STOP_JK "{\"c\":\"2\",\"m\":\"obicuneo_1_start_jk\",\"v\":\"0\"}"
#define REMOTE_INIB_JK_ON "{\"c\":\"2\",\"m\":\"obicuneo_1_inib_jk\",\"v\":\"1\"}"
#define REMOTE_INIB_JK_OFF "{\"c\":\"2\",\"m\":\"obicuneo_1_inib_jk\",\"v\":\"0\"}"

#define REMOTE_START_SP1 "{\"c\":\"2\",\"m\":\"obicuneo_1_ev_spk1\",\"v\":\"1\"}"
#define REMOTE_STOP_SP1 "{\"c\":\"2\",\"m\":\"obicuneo_1_ev_spk1\",\"v\":\"0\"}"

#define REMOTE_START_SP2 "{\"c\":\"2\",\"m\":\"obicuneo_1_ev_spk2\",\"v\":\"1\"}"
#define REMOTE_STOP_SP2 "{\"c\":\"2\",\"m\":\"obicuneo_1_ev_spk2\",\"v\":\"0\"}"

#define REMOTE_START_SP3 "{\"c\":\"2\",\"m\":\"obicuneo_1_ev_spk3\",\"v\":\"1\"}"
#define REMOTE_STOP_SP3 "{\"c\":\"2\",\"m\":\"obicuneo_1_ev_spk3\",\"v\":\"0\"}"

#define REMOTE_START_SP4 "{\"c\":\"2\",\"m\":\"obicuneo_1_ev_spk4\",\"v\":\"1\"}"
#define REMOTE_STOP_SP4 "{\"c\":\"2\",\"m\":\"obicuneo_1_ev_spk4\",\"v\":\"0\"}"

#define REMOTE_START_VPN "{\"c\":\"2\",\"m\":\"obicuneo_1_vpn\",\"v\":\"1\"}"
#define REMOTE_STOP_VPN "{\"c\":\"2\",\"m\":\"obicuneo_1_vpn\",\"v\":\"0\"}"

//********************************STATI RELE*******************************************//

#define RELE_CAMERA_STATO "obicuneo_1_rele_camera"
#define RELE_LUCI_STATO "obicuneo_1_rele_luci"

#define RELE_START_EP1_STATO "obicuneo_1_start_ep1"
#define RELE_STOP_EP1_STATO "obicuneo_1_stop_ep1"
#define RELE_INIB_EP1_STATO "obicuneo_1_inib_ep1"
#define RELE_RESET_EP1_STATO "obicuneo_1_reset_ep1"
#define RELE_EVAUX_EP1_STATO "obicuneo_1_evaux_ep1"

#define RELE_START_MP1_STATO "obicuneo_1_start_mp1"
#define RELE_STOP_MP1_STATO "obicuneo_1_stop_mp1"
#define RELE_INIB_MP1_STATO "obicuneo_1_inib_mp1"
#define RELE_RESET_MP1_STATO "obicuneo_1_reset_mp1"
#define RELE_EVAUX_MP1_STATO "obicuneo_1_evaux_mp1"

#define RELE_START_JK_STATO "obicuneo_1_start_jk"
#define RELE_INIB_JK_STATO "obicuneo_1_inib_jk"

#define RELE_START_SP1_STATO "obicuneo_1_ev_spk1"
#define RELE_START_SP2_STATO "obicuneo_1_ev_spk2"
#define RELE_START_SP3_STATO "obicuneo_1_ev_spk3"
#define RELE_START_SP4_STATO "obicuneo_1_ev_spk4"

#define LIVELLO_PRESSIONE "obicuneo_1_pressione"
#define LIVELLO_LIVELLO "obicuneo_1_livello"

#define VPN_STATE "obicuneo_1_vpn"
#define VPN_IP "obicuneo_1_vpn_ip"

#define RELE_LED_ROSSO "obicuneo_1_led_rosso"
#define RELE_LED_VERDE "obicuneo_1_led_verde"
#define BUTTON_VALIDATE_STATE "obicuneo_1_btn_validate"

#endif

#ifdef CUNEO_2

#define DEVICE "obicuneo_2"

#define ADDRESS_RT  "mqtt://mqtt.geiantincendio.it:1883"
#define CLIENTID    "projects/jguardian/locations/europe-west1/registries/j-guardian-v1/devices/Device-obicuneo_2"
#define TOPIC_RT    "/application/jguardian/devices/Device-obicuneo_2/events"
#define TOPIC_SUB   "/application/jguardian/devices/Device-obicuneo_2/commands/#"
#define QOS         1
#define TIMEOUT    200000L

#define REMOTE_START "{\"c\":\"start\"}"
#define REMOTE_STOP "{\"c\":\"stop\"}"

#define REMOTE_RELE_CAMERA_ON "{\"c\":\"2\",\"m\":\"obicuneo_2_rele_camera\",\"v\":\"1\"}"
#define REMOTE_RELE_CAMERA_OFF "{\"c\":\"2\",\"m\":\"obicuneo_2_rele_camera\",\"v\":\"0\"}"
#define REMOTE_RELE_LUCI_ON "{\"c\":\"2\",\"m\":\"obicuneo_2_rele_luci\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCI_OFF "{\"c\":\"2\",\"m\":\"obicuneo_2_rele_luci\",\"v\":\"0\"}"

#define REMOTE_RELE_LUCE_ROSSA_ON "{\"c\":\"2\",\"m\":\"obicuneo_2_led_rosso\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCE_ROSSA_OFF "{\"c\":\"2\",\"m\":\"obicuneo_2_led_rosso\",\"v\":\"0\"}"

#define REMOTE_RELE_LUCE_VERDE_ON "{\"c\":\"2\",\"m\":\"obicuneo_2_led_verde\",\"v\":\"1\"}"
#define REMOTE_RELE_LUCE_VERDE_OFF "{\"c\":\"2\",\"m\":\"obicuneo_2_led_verde\",\"v\":\"0\"}"

#define REMOTE_START_EP1 "{\"c\":\"2\",\"m\":\"obicuneo_2_start_ep1\",\"v\":\"1\"}"
#define REMOTE_INIB_EP1_ON "{\"c\":\"2\",\"m\":\"obicuneo_2_inib_ep1\",\"v\":\"1\"}"
#define REMOTE_INIB_EP1_OFF "{\"c\":\"2\",\"m\":\"obicuneo_2_inib_ep1\",\"v\":\"0\"}"
#define REMOTE_STOP_EP1 "{\"c\":\"2\",\"m\":\"obicuneo_2_stop_ep1\",\"v\":\"1\"}"
#define REMOTE_RESET_EP1 "{\"c\":\"2\",\"m\":\"obicuneo_2_reset_ep1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP1_ON "{\"c\":\"2\",\"m\":\"obicuneo_2_evaux_ep1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_EP1_OFF "{\"c\":\"2\",\"m\":\"obicuneo_2_evaux_ep1\",\"v\":\"0\"}"

#define REMOTE_START_MP1 "{\"c\":\"2\",\"m\":\"obicuneo_2_start_mp1\",\"v\":\"1\"}"
#define REMOTE_INIB_MP1_ON "{\"c\":\"2\",\"m\":\"obicuneo_2_inib_mp1\",\"v\":\"1\"}"
#define REMOTE_INIB_MP1_OFF "{\"c\":\"2\",\"m\":\"obicuneo_2_inib_mp1\",\"v\":\"0\"}"
#define REMOTE_STOP_MP1 "{\"c\":\"2\",\"m\":\"obicuneo_2_stop_mp1\",\"v\":\"1\"}"
#define REMOTE_RESET_MP1 "{\"c\":\"2\",\"m\":\"obicuneo_2_reset_mp1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP1_ON "{\"c\":\"2\",\"m\":\"obicuneo_2_evaux_mp1\",\"v\":\"1\"}"
#define REMOTE_EVAUX_MP1_OFF "{\"c\":\"2\",\"m\":\"obicuneo_2_evaux_mp1\",\"v\":\"0\"}"

#define REMOTE_START_JK "{\"c\":\"2\",\"m\":\"obicuneo_2_start_jk\",\"v\":\"1\"}"
#define REMOTE_STOP_JK "{\"c\":\"2\",\"m\":\"obicuneo_2_start_jk\",\"v\":\"0\"}"
#define REMOTE_INIB_JK_ON "{\"c\":\"2\",\"m\":\"obicuneo_2_inib_jk\",\"v\":\"1\"}"
#define REMOTE_INIB_JK_OFF "{\"c\":\"2\",\"m\":\"obicuneo_2_inib_jk\",\"v\":\"0\"}"

#define REMOTE_START_SP1 "{\"c\":\"2\",\"m\":\"obicuneo_2_ev_spk1\",\"v\":\"1\"}"
#define REMOTE_STOP_SP1 "{\"c\":\"2\",\"m\":\"obicuneo_2_ev_spk1\",\"v\":\"0\"}"

#define REMOTE_START_SP2 "{\"c\":\"2\",\"m\":\"obicuneo_2_ev_spk2\",\"v\":\"1\"}"
#define REMOTE_STOP_SP2 "{\"c\":\"2\",\"m\":\"obicuneo_2_ev_spk2\",\"v\":\"0\"}"

#define REMOTE_START_SP3 "{\"c\":\"2\",\"m\":\"obicuneo_2_ev_spk3\",\"v\":\"1\"}"
#define REMOTE_STOP_SP3 "{\"c\":\"2\",\"m\":\"obicuneo_2_ev_spk3\",\"v\":\"0\"}"

#define REMOTE_START_SP4 "{\"c\":\"2\",\"m\":\"obicuneo_2_ev_spk4\",\"v\":\"1\"}"
#define REMOTE_STOP_SP4 "{\"c\":\"2\",\"m\":\"obicuneo_2_ev_spk4\",\"v\":\"0\"}"

#define REMOTE_START_VPN "{\"c\":\"2\",\"m\":\"obicuneo_2_vpn\",\"v\":\"1\"}"
#define REMOTE_STOP_VPN "{\"c\":\"2\",\"m\":\"obicuneo_2_vpn\",\"v\":\"0\"}"

//********************************STATI RELE*******************************************//

#define RELE_CAMERA_STATO "obicuneo_2_rele_camera"
#define RELE_LUCI_STATO "obicuneo_2_rele_luci"

#define RELE_START_EP1_STATO "obicuneo_2_start_ep1"
#define RELE_STOP_EP1_STATO "obicuneo_2_stop_ep1"
#define RELE_INIB_EP1_STATO "obicuneo_2_inib_ep1"
#define RELE_RESET_EP1_STATO "obicuneo_2_reset_ep1"
#define RELE_EVAUX_EP1_STATO "obicuneo_2_evaux_ep1"

#define RELE_START_MP1_STATO "obicuneo_2_start_mp1"
#define RELE_STOP_MP1_STATO "obicuneo_2_stop_mp1"
#define RELE_INIB_MP1_STATO "obicuneo_2_inib_mp1"
#define RELE_RESET_MP1_STATO "obicuneo_2_reset_mp1"
#define RELE_EVAUX_MP1_STATO "obicuneo_2_evaux_mp1"

#define RELE_START_JK_STATO "obicuneo_2_start_jk"
#define RELE_INIB_JK_STATO "obicuneo_2_inib_jk"

#define RELE_START_SP1_STATO "obicuneo_2_ev_spk1"
#define RELE_START_SP2_STATO "obicuneo_2_ev_spk2"
#define RELE_START_SP3_STATO "obicuneo_2_ev_spk3"
#define RELE_START_SP4_STATO "obicuneo_2_ev_spk4"

#define LIVELLO_PRESSIONE "obicuneo_2_pressione"
#define LIVELLO_LIVELLO "obicuneo_2_livello"

#define VPN_STATE "obicuneo_2_vpn"
#define VPN_IP "obicuneo_2_vpn_ip"

#define RELE_LED_ROSSO "obicuneo_2_led_rosso"
#define RELE_LED_VERDE "obicuneo_2_led_verde"
#define BUTTON_VALIDATE_STATE "obicuneo_2_btn_validate"


#endif

#endif // COMMAND_H
