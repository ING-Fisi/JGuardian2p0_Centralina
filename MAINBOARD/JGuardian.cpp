//******************************************************************************************************************//
#include <stdexcept>
#include <iostream>
#include "JGuardian.h"
#include "command.h"
#include "CppTimer.h"


using namespace std;
using namespace CPlusPlusLogging;

Logger* pLogger = NULL; // Create the object pointer for Logger Class

#define TIMER_CMD 3
#define TIMEOUT_RESPONSE_HUB 1000



bool mqtt_connection_status = false;
#define TIMER_LOST_CONNECTION 30
int countdown_lost_connection = TIMER_LOST_CONNECTION;

//****************************************************************//
bool toggle = true;
typedef struct JGuardian_param
{
    bool RealTime_data;
    struct timeval tp;
    char id_dev[20];

    struct modules
    {
        char id_dev[20];
        char payload[50];
    }m;

}JGuardian_param;


JGuardian_param JGuardian_param_istance;

//*****************************************************************************//
MQTTAsync client;
MQTTAsync_connectOptions conn_opts;

#include "jwt/jwt_all.h"
using json = nlohmann::json;
volatile MQTTAsync_token deliveredtoken;

bool start_remote_test = false;


bool mqtt_connection(void);

pid_t pid_vpn;
int start_vpn(void);
int stop_vpn(void);
bool vpn_state = false;
//bool vpn_show_ip = false;

std::string vpn_ip_tunnel;
int grab_network_interface(void);

std::string last_command_recv;

//********************************************************************************//
std::vector<std::string> split(const std::string& s, char seperator)
{
    std::vector<std::string> output;

    std::string::size_type prev_pos = 0, pos = 0;

    while((pos = s.find(seperator, pos)) != std::string::npos)
    {
        std::string substring( s.substr(prev_pos, pos-prev_pos) );

        output.push_back(substring);

        prev_pos = ++pos;
    }

    output.push_back(s.substr(prev_pos, pos-prev_pos)); // Last word

    return output;
}
//**************************CURL *********************************//

typedef enum machine_type
{
    ELETTROPOMPA1_MB,
    ELETTROPOMPA1_RELE,

    ELETTROPOMPA2_MB,
    ELETTROPOMPA2_RELE,

    ELETTROPOMPA3_MB,
    ELETTROPOMPA3_RELE,

    MOTOPOMPA1_MB,
    MOTOPOMPA1_RELE,

    MOTOPOMPA2_MB,
    MOTOPOMPA2_RELE,

    JOKEY1,
    JOKEY2,

    SPRINKLER,
}machine_type;


std::string response_string_modbus_EP1;
std::string response_string_rele_EP1;
std::string response_string_modbus_EP2;
std::string response_string_rele_EP2;
std::string response_string_modbus_EP3;
std::string response_string_rele_EP3;

std::string response_string_modbus_MP1;
std::string response_string_rele_MP1;
std::string response_string_modbus_MP2;
std::string response_string_rele_MP2;

std::string response_string_JOKEY1;
std::string response_string_JOKEY2;

std::string response_string_SPRINKLER;


CURL* curl_EP1_GET_MODBUS;
CURL* curl_EP1_GET_RELE_STATUS;
CURL* curl_EP1_RESET_GPIO;
CURL* curl_EP1_SET_START_ON;
CURL* curl_EP1_SET_START_OFF;
CURL* curl_EP1_SET_INIBIZIONE_ON;
CURL* curl_EP1_SET_INIBIZIONE_OFF;
CURL* curl_EP1_SET_STOP_ON;
CURL* curl_EP1_SET_STOP_OFF;
CURL* curl_EP1_SET_RESET_ON;
CURL* curl_EP1_SET_RESET_OFF;
CURL* curl_EP1_SET_EVAUX_ON;
CURL* curl_EP1_SET_EVAUX_OFF;

CURL* curl_EP2_GET_MODBUS;
CURL* curl_EP2_GET_RELE_STATUS;
CURL* curl_EP2_RESET_GPIO;
CURL* curl_EP2_SET_START_ON;
CURL* curl_EP2_SET_START_OFF;
CURL* curl_EP2_SET_INIBIZIONE_ON;
CURL* curl_EP2_SET_INIBIZIONE_OFF;
CURL* curl_EP2_SET_STOP_ON;
CURL* curl_EP2_SET_STOP_OFF;
CURL* curl_EP2_SET_RESET_ON;
CURL* curl_EP2_SET_RESET_OFF;
CURL* curl_EP2_SET_EVAUX_ON;
CURL* curl_EP2_SET_EVAUX_OFF;

CURL* curl_EP3_GET_MODBUS;
CURL* curl_EP3_GET_RELE_STATUS;
CURL* curl_EP3_RESET_GPIO;
CURL* curl_EP3_SET_START_ON;
CURL* curl_EP3_SET_START_OFF;
CURL* curl_EP3_SET_INIBIZIONE_ON;
CURL* curl_EP3_SET_INIBIZIONE_OFF;
CURL* curl_EP3_SET_STOP_ON;
CURL* curl_EP3_SET_STOP_OFF;
CURL* curl_EP3_SET_RESET_ON;
CURL* curl_EP3_SET_RESET_OFF;
CURL* curl_EP3_SET_EVAUX_ON;
CURL* curl_EP3_SET_EVAUX_OFF;




CURL* curl_MP1_GET_MODBUS;
CURL* curl_MP1_GET_RELE_STATUS;
CURL* curl_MP1_RESET_GPIO;
CURL* curl_MP1_SET_START_ON;
CURL* curl_MP1_SET_START_OFF;
CURL* curl_MP1_SET_INIBIZIONE_ON;
CURL* curl_MP1_SET_INIBIZIONE_OFF;
CURL* curl_MP1_SET_STOP_ON;
CURL* curl_MP1_SET_STOP_OFF;
CURL* curl_MP1_SET_RESET_ON;
CURL* curl_MP1_SET_RESET_OFF;
CURL* curl_MP1_SET_EVAUX_ON;
CURL* curl_MP1_SET_EVAUX_OFF;

CURL* curl_MP2_GET_MODBUS;
CURL* curl_MP2_GET_RELE_STATUS;
CURL* curl_MP2_RESET_GPIO;
CURL* curl_MP2_SET_START_ON;
CURL* curl_MP2_SET_START_OFF;
CURL* curl_MP2_SET_INIBIZIONE_ON;
CURL* curl_MP2_SET_INIBIZIONE_OFF;
CURL* curl_MP2_SET_STOP_ON;
CURL* curl_MP2_SET_STOP_OFF;
CURL* curl_MP2_SET_RESET_ON;
CURL* curl_MP2_SET_RESET_OFF;
CURL* curl_MP2_SET_EVAUX_ON;
CURL* curl_MP2_SET_EVAUX_OFF;


CURL* curl_JOKEY1_GET_RELE_STATUS;
CURL* curl_JOKEY1_RESET_GPIO;
CURL* curl_JOKEY1_SET_START_ON;
CURL* curl_JOKEY1_SET_START_OFF;
CURL* curl_JOKEY1_SET_INIBIZIONE_ON;
CURL* curl_JOKEY1_SET_INIBIZIONE_OFF;

CURL* curl_JOKEY2_GET_RELE_STATUS;
CURL* curl_JOKEY2_RESET_GPIO;
CURL* curl_JOKEY2_SET_START_ON;
CURL* curl_JOKEY2_SET_START_OFF;
CURL* curl_JOKEY2_SET_INIBIZIONE_ON;
CURL* curl_JOKEY2_SET_INIBIZIONE_OFF;





CURL* curl_SPRINKLER_GET_RELE_STATUS;
CURL* curl_SPRINKLER_RESET_GPIO;
CURL* curl_SPRINKLER1_SET_START_ON;
CURL* curl_SPRINKLER1_SET_START_OFF;
CURL* curl_SPRINKLER2_SET_START_ON;
CURL* curl_SPRINKLER2_SET_START_OFF;
CURL* curl_SPRINKLER3_SET_START_ON;
CURL* curl_SPRINKLER3_SET_START_OFF;
CURL* curl_SPRINKLER4_SET_START_ON;
CURL* curl_SPRINKLER4_SET_START_OFF;

//***************************RELE *******************************//

struct gpiod_chip *chip;
struct gpiod_line *line_rele0;
struct gpiod_line *line_rele1;

bool line_rele_camera_status = false;
bool line_rele_luci_status = false;



bool line_rele_start_ep1_status = false;
bool line_rele_inib_ep1_status = false;
bool line_rele_stop_ep1_status = false;
bool line_rele_reset_ep1_status = false;
bool line_rele_evaux_ep1_status = false;
bool line_ep1_status = false;

bool line_rele_start_ep2_status = false;
bool line_rele_inib_ep2_status = false;
bool line_rele_stop_ep2_status = false;
bool line_rele_reset_ep2_status = false;
bool line_rele_evaux_ep2_status = false;
bool line_ep2_status = false;

bool line_rele_start_ep3_status = false;
bool line_rele_inib_ep3_status = false;
bool line_rele_stop_ep3_status = false;
bool line_rele_reset_ep3_status = false;
bool line_rele_evaux_ep3_status = false;
bool line_ep3_status = false;


bool line_rele_start_mp1_status = false;
bool line_rele_inib_mp1_status = false;
bool line_rele_stop_mp1_status = false;
bool line_rele_reset_mp1_status = false;
bool line_rele_evaux_mp1_status = false;
bool line_mp1_status = false;


bool line_rele_start_mp2_status = false;
bool line_rele_inib_mp2_status = false;
bool line_rele_stop_mp2_status = false;
bool line_rele_reset_mp2_status = false;
bool line_rele_evaux_mp2_status = false;
bool line_mp2_status = false;





bool line_rele_start_jk1_status = false;
bool line_rele_inib_jk1_status = false;
bool line_jk1_status = false;


bool line_rele_start_jk2_status = false;
bool line_rele_inib_jk2_status = false;
bool line_jk2_status = false;




bool line_rele_start_sp1_status = false;
bool line_rele_start_sp2_status = false;
bool line_rele_start_sp3_status = false;
bool line_rele_start_sp4_status = false;
bool line_sp_status = false;


bool line_rele_luce_rossa = false;
bool line_rele_luce_verde = false;

bool button_validate_state = false;

std::string get_teltonika_status(void);

bool send_curl_request(machine_type mt,CURL* curl_req)
{

    switch(mt)
    {

    case ELETTROPOMPA1_MB:
        if (curl_req) {
            response_string_modbus_EP1.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_ep1_status = true;
            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() ELETTROPOMPA1 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() ELETTROPOMPA1 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_ep1_status = false;
            }
            return true;
        }
        break;

    case ELETTROPOMPA1_RELE:
        if (curl_req) {
            response_string_rele_EP1.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_ep1_status = true;
            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() ELETTROPOMPA1 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() ELETTROPOMPA1 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_ep1_status = false;

            }
            return true;
        }
        break;

    case ELETTROPOMPA2_MB:
        if (curl_req) {
            response_string_modbus_EP2.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_ep2_status = true;
            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() ELETTROPOMPA2 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() ELETTROPOMPA2 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_ep2_status = false;

            }
            return true;
        }
        break;

    case ELETTROPOMPA2_RELE:
        if (curl_req) {
            response_string_rele_EP2.clear();
            line_ep2_status = true;

            CURLcode res = curl_easy_perform(curl_req);
            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() ELETTROPOMPA2 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() ELETTROPOMPA2 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_ep2_status = false;

            }
            return true;
        }
        break;

    case ELETTROPOMPA3_MB:
        if (curl_req) {
            response_string_modbus_EP3.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_ep3_status = true;

            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() ELETTROPOMPA3 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() ELETTROPOMPA3 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_ep3_status = false;
            }
            return true;
        }
        break;

    case ELETTROPOMPA3_RELE:
        if (curl_req) {
            response_string_rele_EP3.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_ep3_status = true;

            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() ELETTROPOMPA3 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() ELETTROPOMPA3 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_ep3_status = false;

            }
            return true;
        }
        break;






    case MOTOPOMPA1_MB:
        if (curl_req) {
            response_string_modbus_MP1.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_mp1_status = true;

            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() MOTOPOMPA1 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() MOTOPOMPA1 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_mp1_status = false;

            }
            return true;
        }
        break;


    case MOTOPOMPA1_RELE:
        if (curl_req) {
            response_string_rele_MP1.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_mp1_status = true;

            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() MOTOPOMPA1 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() MOTOPOMPA1 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_mp1_status = false;

            }
            return true;
        }
        break;

case MOTOPOMPA2_MB:
        if (curl_req) {
            response_string_modbus_MP2.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_mp2_status = true;

            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() MOTOPOMPA2 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() MOTOPOMPA2 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_mp2_status = false;

            }
            return true;
        }
        break;


    case MOTOPOMPA2_RELE:
        if (curl_req) {
            response_string_rele_MP2.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_mp2_status = true;

            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() MOTOPOMPA2 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() MOTOPOMPA2 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_mp2_status = false;

            }
            return true;
        }
        break;




    case JOKEY1:

        if (curl_req){
            response_string_JOKEY1.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_jk1_status = true;

            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() JOKEY1 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() JOKEY1 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_jk1_status = false;

            }
            return true;
        }
        break;

    case JOKEY2:

        if (curl_req){
            response_string_JOKEY2.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_jk2_status = true;

            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() JOKEY2 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() JOKEY2 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_jk2_status = false;

            }
            return true;
        }
        break;


    case SPRINKLER:

        if (curl_req) {
            response_string_SPRINKLER.clear();
            CURLcode res = curl_easy_perform(curl_req);
            line_sp_status = true;

            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() SPRINKLER failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() SPRINKLER failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
                line_sp_status = false;

            }
            return true;
        }
        break;

    }

    return false;
}



//RELE 1 -> LUCE ESTERNA
//RELE 2 -> ALIM NVR
//RELE 3 -> LED ROSSO
//RELE 4 -> LED VERDE


#define RELE1_LUCI_LAMPEGGIANTE "/dev/gpiochip5"
#define RELE1_LUCI_LAMPEGGIANTE_OFFSET 5

#define RELE2_ALIM_NVR "/dev/gpiochip8"
#define RELE2_ALIM_NVR_OFFSET 7

#define RELE3_LUCE_VERDE  "/dev/gpiochip2"
#define RELE3_LUCE_VERDE_OFFSET 7

#define RELE4_LUCE_ROSSO "/dev/gpiochip7"
#define RELE4_LUCE_ROSSO_OFFSET 11



#define LED_EXT "/dev/gpiochip5"
#define LED_EXT_OFFSET 0

#define USER_LED "/dev/gpiochip7"
#define USER_LED_OFFSET 7

#define USER_PUSH_BUTTON_CH1 "/dev/gpiochip0"
#define OFFSET_USER_PUSH_BUTTON_CH1 8

#define USER_PUSH_BUTTON_CH2 "/dev/gpiochip3"
#define OFFSET_USER_PUSH_BUTTON_CH2 7


//*************************** ADC *********************************//
#include "Analog.h"
#define SENSORE_PRESSIONE_A_OFFSET 10479
#define SENSORE_PRESSIONE_B_OFFSET 10479

//0bar 10479 -> 9.2bar 34200
// 34200 - 10479 =

#define SENSORE_PRESSIONE_A_2_20m 19500
#define SENSORE_PRESSIONE_B_16BAR 59478


float sensore_pressione = 0;
float sensore_livello = 0;
//***********************************************************************//


void reset_settimanale(void)
{
    gpio_write(RELE1_LUCI_LAMPEGGIANTE, RELE1_LUCI_LAMPEGGIANTE_OFFSET, 0);
    start_remote_test = false;
    line_rele_luci_status = false;

        //********************** RESET RELE ***************************//
    if(line_rele_luce_rossa == false)
        {
            send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_RESET_GPIO);
            send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_RESET_GPIO);
            send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_RESET_GPIO);

            send_curl_request(MOTOPOMPA1_RELE,curl_MP1_RESET_GPIO);

            send_curl_request(JOKEY1,curl_JOKEY1_RESET_GPIO);
            send_curl_request(JOKEY2,curl_JOKEY2_RESET_GPIO);

        //gpio_write(RELE2_ALIM_NVR, RELE2_ALIM_NVR_OFFSET, 0);
        //line_rele_camera_status = false;
    }
}


int messageArrived(void *context, char *topicName, int topicLen, MQTTAsync_message *message) {
    printf("Message arrived\n");
    //printf("Topic: %s\n", topicName);

    char *messagePayload = (char*)malloc(message->payloadlen + 1);
    strncpy(messagePayload, (char*)message->payload, message->payloadlen);
    printf("message: %s\n", messagePayload);

    // json j = json::parse(messagePayload);

    messagePayload[message->payloadlen] = '\0';

    last_command_recv.clear();
    last_command_recv.append(messagePayload);


    //  START SETTIMANNALE ////
    if(strcmp(messagePayload,REMOTE_START) == 0 )
    {
        gpio_write(RELE1_LUCI_LAMPEGGIANTE, RELE1_LUCI_LAMPEGGIANTE_OFFSET, 1);
        start_remote_test = true;
        line_rele_luci_status = true;

    }

    //  stop SETTIMANNALE ////

    if(strcmp(messagePayload,REMOTE_STOP) == 0 )
    {
        reset_settimanale();
        gpio_write(RELE2_ALIM_NVR, RELE2_ALIM_NVR_OFFSET, 0);
        line_rele_camera_status = false;
    }


    if(strcmp(messagePayload,REMOTE_START_VPN) == 0 )
    {
        start_vpn();
    }

    //  stop SETTIMANNALE ////

    if(strcmp(messagePayload,REMOTE_STOP_VPN) == 0 )
    {
        stop_vpn();
    }


    if(strcmp(messagePayload,REMOTE_REBOOT) == 0 )
    {
        sync();
        setuid(0);
        reboot(RB_AUTOBOOT);
    }


    //********************************************************************************************************//
    if(strcmp(messagePayload,REMOTE_RELE_CAMERA_ON) == 0 )
    {
        printf("COMANDO ATTIVAZIONE RELE CAMERA\r\n");

        gpio_write(RELE2_ALIM_NVR, RELE2_ALIM_NVR_OFFSET, 1);

        line_rele_camera_status = true;

    }

    else if(strcmp(messagePayload,REMOTE_RELE_CAMERA_OFF) == 0 )
    {
        printf("COMANDO DISATTIVAZIONE RELE CAMERA\r\n");

        gpio_write(RELE2_ALIM_NVR, RELE2_ALIM_NVR_OFFSET, 0);

        line_rele_camera_status = false;
    }

    //************************************************************************************************//
    if(strcmp(messagePayload,REMOTE_RELE_LUCI_ON) == 0 )
    {
        printf("COMANDO ATTIVAZIONE RELE LUCI\r\n");

        gpio_write(RELE1_LUCI_LAMPEGGIANTE, RELE1_LUCI_LAMPEGGIANTE_OFFSET, 1);

        line_rele_luci_status = true;
    }

    else if(strcmp(messagePayload,REMOTE_RELE_LUCI_OFF) == 0 )
    {
        printf("COMANDO DISATTIVAZIONE RELE LUCI\r\n");

        gpio_write(RELE1_LUCI_LAMPEGGIANTE, RELE1_LUCI_LAMPEGGIANTE_OFFSET, 0);

        line_rele_luci_status = false;
    }

    //********************** LUCE ROSSA **********************************//

    if(strcmp(messagePayload,REMOTE_RELE_LUCE_ROSSA_ON) == 0 )
    {
        printf("COMANDO ATTIVAZIONE LUCE ROSSA\r\n");

        gpio_write(RELE4_LUCE_ROSSO, RELE4_LUCE_ROSSO_OFFSET, 1);

        line_rele_luce_rossa = true;
    }

    else if(strcmp(messagePayload,REMOTE_RELE_LUCE_ROSSA_OFF) == 0 )
    {
        printf("COMANDO DISATTIVAZIONE LUCE ROSSA\r\n");

        gpio_write(RELE4_LUCE_ROSSO, RELE4_LUCE_ROSSO_OFFSET, 0);

        line_rele_luce_rossa = false;
    }


    //********************** LUCE VERDE **********************************//

    if(strcmp(messagePayload,REMOTE_RELE_LUCE_VERDE_ON) == 0 )
    {
        printf("COMANDO ATTIVAZIONE LUCE VERDE\r\n");

        gpio_write(RELE3_LUCE_VERDE, RELE3_LUCE_VERDE_OFFSET, 1);

        line_rele_luce_verde = true;
    }

    else if(strcmp(messagePayload,REMOTE_RELE_LUCE_VERDE_OFF) == 0 )
    {
        printf("COMANDO DISATTIVAZIONE LUCE VERDE\r\n");

        gpio_write(RELE3_LUCE_VERDE, RELE3_LUCE_VERDE_OFFSET, 0);

        line_rele_luce_verde = false;
    }





    //*********************************ELETTROPOMPA 1***************************************************//
    if(strcmp(messagePayload,REMOTE_START_EP1) == 0 )
    {
        printf("COMANDO curl_EP1_SET_START_ON\r\n");
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_START_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_EP1_SET_START_OFF\r\n");
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_START_OFF);
    }

    if(strcmp(messagePayload,REMOTE_INIB_EP1_ON) == 0 )
    {
        printf("COMANDO curl_EP1_SET_INIBIZIONE_ON\r\n");
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_INIBIZIONE_ON);
    }

    else if(strcmp(messagePayload,REMOTE_INIB_EP1_OFF) == 0 )
    {
        printf("COMANDO curl_EP1_SET_INIBIZIONE_OFF\r\n");
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_INIBIZIONE_OFF);
    }

    if(strcmp(messagePayload,REMOTE_STOP_EP1) == 0 )
    {
        printf("COMANDO curl_EP1_SET_STOP_ON\r\n");
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_STOP_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_EP1_SET_STOP_OFF\r\n");
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_STOP_OFF);
    }

    if(strcmp(messagePayload,REMOTE_RESET_EP1) == 0 )
    {
        printf("COMANDO curl_EP1_SET_RESET_ON\r\n");
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_RESET_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_EP1_SET_RESET_OFF\r\n");
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_RESET_OFF);
    }

    if(strcmp(messagePayload,REMOTE_EVAUX_EP1_ON) == 0 )
    {
        printf("COMANDO curl_EP1_SET_EVAUX_ON\r\n");
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_EVAUX_ON);
    }

    else if(strcmp(messagePayload,REMOTE_EVAUX_EP1_OFF) == 0 )
    {
        printf("COMANDO curl_EP1_SET_EVAUX_OFF\r\n");
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_EVAUX_OFF);
    }
    //*******************************************************************************************//

    //*********************************ELETTROPOMPA 2***************************************************//
    if(strcmp(messagePayload,REMOTE_START_EP2) == 0 )
    {
        printf("COMANDO curl_EP2_SET_START_ON\r\n");
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_SET_START_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_EP2_SET_START_OFF\r\n");
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_SET_START_OFF);
    }

    if(strcmp(messagePayload,REMOTE_INIB_EP2_ON) == 0 )
    {
        printf("COMANDO curl_EP2_SET_INIBIZIONE_ON\r\n");
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_SET_INIBIZIONE_ON);
    }

    else if(strcmp(messagePayload,REMOTE_INIB_EP2_OFF) == 0 )
    {
        printf("COMANDO curl_EP2_SET_INIBIZIONE_OFF\r\n");
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_SET_INIBIZIONE_OFF);
    }

    if(strcmp(messagePayload,REMOTE_STOP_EP2) == 0 )
    {
        printf("COMANDO curl_EP2_SET_STOP_ON\r\n");
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_SET_STOP_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_EP2_SET_STOP_OFF\r\n");
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_SET_STOP_OFF);
    }

    if(strcmp(messagePayload,REMOTE_RESET_EP2) == 0 )
    {
        printf("COMANDO curl_EP2_SET_RESET_ON\r\n");
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_SET_RESET_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_EP2_SET_RESET_OFF\r\n");
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_SET_RESET_OFF);
    }

    if(strcmp(messagePayload,REMOTE_EVAUX_EP2_ON) == 0 )
    {
        printf("COMANDO curl_EP2_SET_EVAUX_ON\r\n");
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_SET_EVAUX_ON);
    }

    else if(strcmp(messagePayload,REMOTE_EVAUX_EP2_OFF) == 0 )
    {
        printf("COMANDO curl_EP2_SET_EVAUX_OFF\r\n");
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_SET_EVAUX_OFF);
    }
    //*******************************************************************************************//

    //*********************************ELETTROPOMPA 3***************************************************//
    if(strcmp(messagePayload,REMOTE_START_EP3) == 0 )
    {
        printf("COMANDO curl_EP3_SET_START_ON\r\n");
        send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_SET_START_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_EP3_SET_START_OFF\r\n");
        send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_SET_START_OFF);
    }

    if(strcmp(messagePayload,REMOTE_INIB_EP3_ON) == 0 )
    {
        printf("COMANDO curl_EP3_SET_INIBIZIONE_ON\r\n");
        send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_SET_INIBIZIONE_ON);
    }

    else if(strcmp(messagePayload,REMOTE_INIB_EP3_OFF) == 0 )
    {
        printf("COMANDO curl_EP3_SET_INIBIZIONE_OFF\r\n");
        send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_SET_INIBIZIONE_OFF);
    }

    if(strcmp(messagePayload,REMOTE_STOP_EP3) == 0 )
    {
        printf("COMANDO curl_EP3_SET_STOP_ON\r\n");
        send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_SET_STOP_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_EP3_SET_STOP_OFF\r\n");
        send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_SET_STOP_OFF);
    }

    if(strcmp(messagePayload,REMOTE_RESET_EP3) == 0 )
    {
        printf("COMANDO curl_EP3_SET_RESET_ON\r\n");
        send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_SET_RESET_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_EP3_SET_RESET_OFF\r\n");
        send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_SET_RESET_OFF);
    }

    if(strcmp(messagePayload,REMOTE_EVAUX_EP3_ON) == 0 )
    {
        printf("COMANDO curl_EP3_SET_EVAUX_ON\r\n");
        send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_SET_EVAUX_ON);
    }

    else if(strcmp(messagePayload,REMOTE_EVAUX_EP3_OFF) == 0 )
    {
        printf("COMANDO curl_EP3_SET_EVAUX_OFF\r\n");
        send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_SET_EVAUX_OFF);
    }

    //*******************************************************************************************//




    //*********************************MOTOPOMPA 1***************************************************//
    if(strcmp(messagePayload,REMOTE_START_MP1) == 0 )
    {
        printf("COMANDO curl_MP1_SET_START_ON\r\n");
        send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_START_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_MP1_SET_START_OFF\r\n");
        send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_START_OFF);
    }

    if(strcmp(messagePayload,REMOTE_INIB_MP1_ON) == 0 )
    {
        printf("COMANDO curl_MP1_SET_INIBIZIONE_ON\r\n");
        send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_INIBIZIONE_ON);
    }

    else if(strcmp(messagePayload,REMOTE_INIB_MP1_OFF) == 0 )
    {
        printf("COMANDO curl_MP1_SET_INIBIZIONE_OFF\r\n");
        send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_INIBIZIONE_OFF);
    }

    if(strcmp(messagePayload,REMOTE_STOP_MP1) == 0 )
    {
        printf("COMANDO curl_MP1_SET_STOP_ON\r\n");
        send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_STOP_ON);

        sleep(8);

        printf("COMANDO curl_MP1_SET_STOP_OFF\r\n");
        send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_STOP_OFF);
    }

    if(strcmp(messagePayload,REMOTE_RESET_MP1) == 0 )
    {
        printf("COMANDO curl_MP1_SET_RESET_ON\r\n");
        send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_RESET_ON);

        sleep(TIMER_CMD);

        printf("COMANDO curl_MP1_SET_RESET_OFF\r\n");
        send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_RESET_OFF);
    }

    if(strcmp(messagePayload,REMOTE_EVAUX_MP1_ON) == 0 )
    {
        printf("COMANDO curl_MP1_SET_EVAUX_ON\r\n");
        send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_EVAUX_ON);
    }

    else if(strcmp(messagePayload,REMOTE_EVAUX_MP1_OFF) == 0 )
    {
        printf("COMANDO curl_MP1_SET_EVAUX_OFF\r\n");
        send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_EVAUX_OFF);
    }

    //*******************************************************************************************//


    //************************************************************************************************//

    if(strcmp(messagePayload,REMOTE_START_JK1) == 0 )
    {
        printf("COMANDO curl_JOKEY1_SET_START_ON\r\n");
        send_curl_request(JOKEY1,curl_JOKEY1_SET_START_ON);
    }

    else if(strcmp(messagePayload,REMOTE_STOP_JK1) == 0 )
    {
        printf("COMANDO curl_JOKEY1_SET_START_OFF\r\n");
        send_curl_request(JOKEY1,curl_JOKEY1_SET_START_OFF);
    }

    if(strcmp(messagePayload,REMOTE_INIB_JK1_ON) == 0 )
    {
        printf("COMANDO curl_JOKEY1_SET_INIBIZIONE_ON\r\n");
        send_curl_request(JOKEY1,curl_JOKEY1_SET_INIBIZIONE_ON);
    }

    else if(strcmp(messagePayload,REMOTE_INIB_JK1_OFF) == 0 )
    {
        printf("COMANDO curl_JOKEY1_SET_INIBIZIONE_OFF\r\n");
        send_curl_request(JOKEY1,curl_JOKEY1_SET_INIBIZIONE_OFF);
    }


    if(strcmp(messagePayload,REMOTE_START_JK2) == 0 )
    {
        printf("COMANDO curl_JOKEY2_SET_START_ON\r\n");
        send_curl_request(JOKEY2,curl_JOKEY2_SET_START_ON);
    }

    else if(strcmp(messagePayload,REMOTE_STOP_JK2) == 0 )
    {
        printf("COMANDO curl_JOKEY2_SET_START_OFF\r\n");
        send_curl_request(JOKEY2,curl_JOKEY2_SET_START_OFF);
    }

    if(strcmp(messagePayload,REMOTE_INIB_JK2_ON) == 0 )
    {
        printf("COMANDO curl_JOKEY2_SET_INIBIZIONE_ON\r\n");
        send_curl_request(JOKEY2,curl_JOKEY2_SET_INIBIZIONE_ON);
    }

    else if(strcmp(messagePayload,REMOTE_INIB_JK2_OFF) == 0 )
    {
        printf("COMANDO curl_JOKEY1_SET_INIBIZIONE_OFF\r\n");
        send_curl_request(JOKEY2,curl_JOKEY2_SET_INIBIZIONE_OFF);
    }


    //*******************************SPRINKLER*********************************************//

    if(strcmp(messagePayload,REMOTE_START_SP1) == 0 )
    {
        printf("COMANDO curl_SPRINKLER1_SET_START_ON\r\n");
        send_curl_request(SPRINKLER,curl_SPRINKLER1_SET_START_ON);
        //line_rele_inib_jk_status = true;
    }

    else if(strcmp(messagePayload,REMOTE_STOP_SP1) == 0 )
    {
        printf("COMANDO curl_SPRINKLER1_SET_START_OFF\r\n");
        send_curl_request(SPRINKLER,curl_SPRINKLER1_SET_START_OFF);
        //line_rele_inib_jk_status = false;
    }

    if(strcmp(messagePayload,REMOTE_START_SP2) == 0 )
    {
        printf("COMANDO curl_SPRINKLER2_SET_START_ON\r\n");
        send_curl_request(SPRINKLER,curl_SPRINKLER2_SET_START_ON);
        //line_rele_inib_jk_status = true;
    }

    else if(strcmp(messagePayload,REMOTE_STOP_SP2) == 0 )
    {
        printf("COMANDO curl_SPRINKLER2_SET_START_OFF\r\n");
        send_curl_request(SPRINKLER,curl_SPRINKLER2_SET_START_OFF);
        //line_rele_inib_jk_status = false;
    }

    if(strcmp(messagePayload,REMOTE_START_SP3) == 0 )
    {
        printf("COMANDO curl_SPRINKLER3_SET_START_ON\r\n");
        send_curl_request(SPRINKLER,curl_SPRINKLER3_SET_START_ON);
        //line_rele_inib_jk_status = true;
    }

    else if(strcmp(messagePayload,REMOTE_STOP_SP3) == 0 )
    {
        printf("COMANDO curl_SPRINKLER3_SET_START_OFF\r\n");
        send_curl_request(SPRINKLER,curl_SPRINKLER3_SET_START_OFF);
        //line_rele_inib_jk_status = false;
    }

    if(strcmp(messagePayload,REMOTE_START_SP4) == 0 )
    {
        printf("COMANDO curl_SPRINKLER4_SET_START_ON\r\n");
        send_curl_request(SPRINKLER,curl_SPRINKLER4_SET_START_ON);
        //line_rele_inib_jk_status = true;
    }

    else if(strcmp(messagePayload,REMOTE_STOP_SP4) == 0 )
    {
        printf("COMANDO curl_SPRINKLER4_SET_START_OFF\r\n");
        send_curl_request(SPRINKLER,curl_SPRINKLER4_SET_START_OFF);
        //line_rele_inib_jk_status = false;
    }



    MQTTAsync_freeMessage(&message);
    MQTTAsync_free(topicName);
    free(messagePayload);

    return 1;
}



void connlost(void *context, char *cause)
{
    mqtt_connection_status = false;

    printf("Connection lost\r\n");
    std::ostringstream ss;
    ss << endl;
    ss << "\t" << "Connection lost";
    pLogger->error(ss);

    countdown_lost_connection = TIMER_LOST_CONNECTION;

    sleep(5);
    mqtt_connection();

}
void onDisconnect(void* context, MQTTAsync_successData* response)
{
    printf("Successful disconnection\r\n");
}
void onSend(void* context, MQTTAsync_successData* response)
{
    printf("CLIENT Message with token value %d delivery confirmed\n", response->token);
    gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
    //gpio_write(USER_LED, USER_LED_OFFSET, 0);

}
void onConnectFailure(void* context, MQTTAsync_failureData* response)
{
    printf("CLIENT Connect failed, rc %d %s\r\n", response ? response->code : 0,response->message);

    std::ostringstream ss;
    ss << endl;
    ss << "\t" << "CLIENT Connect failed, rc " << response->code << response->message;
    pLogger->error(ss);

    sleep(5);

    mqtt_connection();

}

void onConnect(void* context, MQTTAsync_successData* response)
{
    printf("Successful connection CLIENT\n");
    std::ostringstream ss;
    ss << endl;
    ss << "\t" << "Successful connection CLIENT" ;
    pLogger->info(ss);

    MQTTAsync_responseOptions opts = MQTTAsync_responseOptions_initializer;
    int rc;

    printf("Subscribing to topic %s\nfor client %s using QoS%d\n\n", TOPIC_SUB, CLIENTID, QOS);
    opts.onSuccess = NULL;
    opts.onFailure = NULL;
    opts.context = client;
    if ((rc = MQTTAsync_subscribe(client, TOPIC_SUB, QOS, &opts)) != MQTTASYNC_SUCCESS)
    {
        printf("Failed to start subscribe, return code %d\r\n", rc);
        std::ostringstream ss;
        ss << endl;
        ss << "\t" << "Failed to start subscribe, return code" << rc;
        pLogger->error(ss);

    }

    mqtt_connection_status = true;

}

//*********************************************************************************************//

size_t writeFunction(void* ptr, size_t size, size_t nmemb, std::string* data) {
    data->append((char*)ptr, size * nmemb);
    return size * nmemb;
}


//bool mqtt_connection(void)
//{
//    RS256Validator signer(rsa_publ_key,rsa_priv_key);

//    struct timeval tp;
//    gettimeofday(&tp, NULL);


//    // Create the json payload that expires 01/01/2017 @ 12:00am (UTC)
//    json payload = {{"aud", "jguardian"}, {"iat", tp.tv_sec}, {"exp", tp.tv_sec + 36000}};

//    // Let's encode the token to a string
//    auto token_jwt = JWT::Encode(signer, payload);

//    printf("TIMESTAMP <%ld.%06ld>\r\n",tp.tv_sec,tp.tv_usec);

//    printf("JWT [%s]\r\n",token_jwt.c_str());

//    //***********************************************************************************//

//    conn_opts = MQTTAsync_connectOptions_initializer;
//    //MQTTAsync_message pubmsg = MQTTAsync_message_initializer;
//    MQTTAsync_SSLOptions ssl_opts = MQTTAsync_SSLOptions_initializer;


//    int rc;
//    rc = MQTTAsync_create(&client, ADDRESS_RT, CLIENTID, MQTTCLIENT_PERSISTENCE_NONE, NULL);
//    if (rc != MQTTASYNC_SUCCESS)
//    {
//        printf("Failed to create connect, return code %d\r\n", rc);
//    }
//    rc = MQTTAsync_setCallbacks(client, NULL, connlost, messageArrived, NULL);
//    if (rc != MQTTASYNC_SUCCESS)
//    {
//        printf("Failed to setcallback connect, return code %d\r\n", rc);
//    }

//    conn_opts.keepAliveInterval = 20;
//    conn_opts.cleansession = 1;
//    conn_opts.onSuccess = onConnect;
//    conn_opts.onFailure = onConnectFailure;
//    conn_opts.context = client;
//    conn_opts.ssl = &ssl_opts;
//    conn_opts.username = "device";
//    conn_opts.password = token_jwt.c_str();


//    if ((rc = MQTTAsync_connect(client, &conn_opts)) != MQTTASYNC_SUCCESS)
//    {
//        printf("Failed to start connect, return code %d\r\n", rc);
//        std::ostringstream ss;
//        ss << endl;
//        ss << "\t" << "Failed to start connect, return code %d" << rc << endl;
//        pLogger->error(ss);
//        //exit(EXIT_FAILURE);

//        return false;
//    }

//    return true ;

//}

#include <sys/timex.h>
#include <sys/time.h>
#include <ctime>
bool mqtt_connection(void)
{
    RS256Validator signer(rsa_publ_key,rsa_priv_key);
    struct timeval tp;
    struct ntptimeval ntv;
    if (ntp_gettime(&ntv) == 0) {
        std::cout << "GET NTP TIME" << std::endl;
        tp = ntv.time; // Copia l'ora NTP nella tua struct timeval
    }
    else
    {
        gettimeofday(&tp, NULL);
    }

    time_t raw_time = tp.tv_sec;
    struct tm* time_info = std::localtime(&raw_time);
    char buffer[20]; // Spazio sufficiente per "YYYY-MM-DD HH:MM:SS"
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", time_info);
    std::cout << "Log Connessione MQTT [" << buffer << "]" << std::endl;


    json payload = {{"aud", "jguardian"}, {"iat", tp.tv_sec}, {"exp", tp.tv_sec + 36000}};
    auto token_jwt = JWT::Encode(signer, payload);
    printf("JWT [%s]\r\n",token_jwt.c_str());

    //***********************************************************************************//

    conn_opts = MQTTAsync_connectOptions_initializer;
    MQTTAsync_SSLOptions ssl_opts = MQTTAsync_SSLOptions_initializer;

    int rc;
    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;
    conn_opts.onSuccess = onConnect;
    conn_opts.onFailure = onConnectFailure;
    conn_opts.context = client;
    conn_opts.ssl = &ssl_opts;
    conn_opts.username = "device";
    conn_opts.password = token_jwt.c_str();


    if ((rc = MQTTAsync_connect(client, &conn_opts)) != MQTTASYNC_SUCCESS)
    {
        printf("Failed to start connect, return code %d\r\n", rc);
        std::ostringstream ss;
        ss << endl;
        ss << "\t" << "Failed to start connect, return code %d" << rc << endl;
        pLogger->error(ss);
        //exit(EXIT_FAILURE);

        return false;
    }

    return true ;

}


//****************************************************************************************//
#define FW_VERSION "FW VER 1.0.1 " __DATE__ " " __TIME__

//************************** TIMER ********************************//

class usertimer_button : public CppTimer {

    void timerEvent() {
        int value = gpio_read(USER_PUSH_BUTTON_CH1, OFFSET_USER_PUSH_BUTTON_CH1);
        if(value == 1)
        {
            //printf("Button not pressed! \r\n");
            button_validate_state = false;
        }
        else if(value == 0)
        {
            //printf("Button pressed! \r\n");
            button_validate_state = true;
        }
        else
        {
            printf("Button read error! \r\n");
        }

        fflush(stdout);
    }
};

class usertimer : public CppTimer {

    void timerEvent() {

        if(mqtt_connection_status == false)
        {
            if(start_remote_test == true)
            {
                printf("CONNECTION LOST TIMEOUT BEFORE STOP TEST [%d]\r\n",countdown_lost_connection);
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "CONNECTION LOST TIMEOUT BEFORE STOP TEST [%d]" << countdown_lost_connection << endl;
                pLogger->error(ss);


                if(countdown_lost_connection > 0)
                    countdown_lost_connection--;
                else
                {

                    std::ostringstream ss;
                    ss << endl;
                    ss << "\t" << "STOP PUMP COMMAND SENT" << endl;
                    pLogger->error(ss);

                    send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_STOP_ON);
                    send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_STOP_ON);
                    sleep(8);
                    send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_SET_STOP_OFF);
                    send_curl_request(MOTOPOMPA1_RELE,curl_MP1_SET_STOP_OFF);
                    sleep(1);

                    std::ostringstream ss1;
                    ss1 << endl;
                    ss1 << "\t" << "STOP RESET TEST SENT" << endl;
                    pLogger->error(ss);
                    reset_settimanale();
                }
            }
        }
    }
};


//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//
//************************** MAIN ********************************//

int main(int argc, char* argv[])
{

    printf("********************* START JGUARDIAN 2p0 [%s] ****************************\r\n",DEVICE);

    pLogger = Logger::getInstance();

    gpio_write(RELE2_ALIM_NVR, RELE2_ALIM_NVR_OFFSET, 0);
    gpio_write(RELE4_LUCE_ROSSO, RELE4_LUCE_ROSSO_OFFSET, 0);
    gpio_write(RELE3_LUCE_VERDE, RELE3_LUCE_VERDE_OFFSET, 0);
    gpio_write(RELE1_LUCI_LAMPEGGIANTE, RELE1_LUCI_LAMPEGGIANTE_OFFSET, 0);

    gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
    gpio_write(USER_LED, USER_LED_OFFSET, 0);

    //******************************************************************//
    int rc;
    rc = MQTTAsync_create(&client, ADDRESS_RT, CLIENTID, MQTTCLIENT_PERSISTENCE_NONE, NULL);
    if (rc != MQTTASYNC_SUCCESS)
    {
        printf("Failed to create connect, return code %d\r\n", rc);
    }
    rc = MQTTAsync_setCallbacks(client, NULL, connlost, messageArrived, NULL);
    if (rc != MQTTASYNC_SUCCESS)
    {
        printf("Failed to setcallback connect, return code %d\r\n", rc);
    }

    mqtt_connection();
    //******************************************************************//

    gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
    gpio_write(USER_LED, USER_LED_OFFSET, 1);

    usleep(50000);

    gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
    gpio_write(USER_LED, USER_LED_OFFSET, 0);

    usleep(50000);

    gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
    gpio_write(USER_LED, USER_LED_OFFSET, 1);

    usleep(50000);

    gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
    gpio_write(USER_LED, USER_LED_OFFSET, 0);

    usleep(50000);

    usertimer_button usertimer_button;
    usertimer_button.startms(500);

    usertimer usertimer_countdown;
    usertimer_countdown.startms(1000);

    //********************************************************************************//


    std::ostringstream ss;
    ss << endl;
    ss << "\t" << "Start JGuardian 2p0 " << FW_VERSION;
    pLogger->info(ss);


    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//


    curl_global_init(CURL_GLOBAL_DEFAULT);

    //******************************ELETTROPOMPA1************************//

    std::string header_string_modbus_EP1;

    curl_EP1_GET_MODBUS = curl_easy_init();
    if (curl_EP1_GET_MODBUS) {
        curl_easy_setopt(curl_EP1_GET_MODBUS, CURLOPT_URL, CURL_GETURI_MODBUS_EP1);
        curl_easy_setopt(curl_EP1_GET_MODBUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_EP1_GET_MODBUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_EP1_GET_MODBUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_EP1_GET_MODBUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_EP1_GET_MODBUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_EP1_GET_MODBUS, CURLOPT_WRITEDATA, &response_string_modbus_EP1);
        curl_easy_setopt(curl_EP1_GET_MODBUS, CURLOPT_HEADERDATA, &header_string_modbus_EP1);
    }

    std::string header_string_EP1;

    curl_EP1_GET_RELE_STATUS = curl_easy_init();
    if (curl_EP1_GET_RELE_STATUS) {
        curl_easy_setopt(curl_EP1_GET_RELE_STATUS, CURLOPT_URL, CURL_GETURI_RELE_EP1);
        curl_easy_setopt(curl_EP1_GET_RELE_STATUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_EP1_GET_RELE_STATUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_EP1_GET_RELE_STATUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_EP1_GET_RELE_STATUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_EP1_GET_RELE_STATUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_EP1_GET_RELE_STATUS, CURLOPT_WRITEDATA, &response_string_rele_EP1);
        curl_easy_setopt(curl_EP1_GET_RELE_STATUS, CURLOPT_HEADERDATA, &header_string_EP1);
    }

    curl_EP1_RESET_GPIO = curl_easy_init();
    if (curl_EP1_RESET_GPIO) {
        curl_easy_setopt(curl_EP1_RESET_GPIO, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_RESET_GPIO, CURLOPT_POSTFIELDS, RESET_GPIO);
    }

    curl_EP1_SET_START_ON = curl_easy_init();
    if (curl_EP1_SET_START_ON) {
        curl_easy_setopt(curl_EP1_SET_START_ON, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE1_ON);
    }

    curl_EP1_SET_START_OFF = curl_easy_init();
    if (curl_EP1_SET_START_OFF) {
        curl_easy_setopt(curl_EP1_SET_START_OFF, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE1_OFF);
    }

    curl_EP1_SET_INIBIZIONE_ON = curl_easy_init();
    if (curl_EP1_SET_INIBIZIONE_ON) {
        curl_easy_setopt(curl_EP1_SET_INIBIZIONE_ON, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_SET_INIBIZIONE_ON, CURLOPT_POSTFIELDS, SET_RELE2_ON);
    }

    curl_EP1_SET_INIBIZIONE_OFF = curl_easy_init();
    if (curl_EP1_SET_INIBIZIONE_OFF) {
        curl_easy_setopt(curl_EP1_SET_INIBIZIONE_OFF, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_SET_INIBIZIONE_OFF, CURLOPT_POSTFIELDS, SET_RELE2_OFF);
    }

    curl_EP1_SET_STOP_ON = curl_easy_init();
    if (curl_EP1_SET_STOP_ON) {
        curl_easy_setopt(curl_EP1_SET_STOP_ON, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_SET_STOP_ON, CURLOPT_POSTFIELDS, SET_RELE3_ON);
    }

    curl_EP1_SET_STOP_OFF = curl_easy_init();
    if (curl_EP1_SET_STOP_OFF) {
        curl_easy_setopt(curl_EP1_SET_STOP_OFF, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_SET_STOP_OFF, CURLOPT_POSTFIELDS, SET_RELE3_OFF);
    }

    curl_EP1_SET_RESET_ON = curl_easy_init();
    if (curl_EP1_SET_RESET_ON) {
        curl_easy_setopt(curl_EP1_SET_RESET_ON, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_SET_RESET_ON, CURLOPT_POSTFIELDS, SET_RELE4_ON);
    }

    curl_EP1_SET_RESET_OFF = curl_easy_init();
    if (curl_EP1_SET_RESET_OFF) {
        curl_easy_setopt(curl_EP1_SET_RESET_OFF, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_SET_RESET_OFF, CURLOPT_POSTFIELDS, SET_RELE4_OFF);
    }

    curl_EP1_SET_EVAUX_ON = curl_easy_init();
    if (curl_EP1_SET_EVAUX_ON) {
        curl_easy_setopt(curl_EP1_SET_EVAUX_ON, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_SET_EVAUX_ON, CURLOPT_POSTFIELDS, SET_RELE5_ON);
    }

    curl_EP1_SET_EVAUX_OFF = curl_easy_init();
    if (curl_EP1_SET_EVAUX_OFF) {
        curl_easy_setopt(curl_EP1_SET_EVAUX_OFF, CURLOPT_URL, CURL_SETURI_EP1);
        curl_easy_setopt(curl_EP1_SET_EVAUX_OFF, CURLOPT_POSTFIELDS, SET_RELE5_OFF);
    }

    //******************************ELETTROPOMPA2************************//

    std::string header_string_modbus_EP2;

    curl_EP2_GET_MODBUS = curl_easy_init();
    if (curl_EP2_GET_MODBUS) {
        curl_easy_setopt(curl_EP2_GET_MODBUS, CURLOPT_URL, CURL_GETURI_MODBUS_EP2);
        curl_easy_setopt(curl_EP2_GET_MODBUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_EP2_GET_MODBUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_EP2_GET_MODBUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_EP2_GET_MODBUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_EP2_GET_MODBUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_EP2_GET_MODBUS, CURLOPT_WRITEDATA, &response_string_modbus_EP2);
        curl_easy_setopt(curl_EP2_GET_MODBUS, CURLOPT_HEADERDATA, &header_string_modbus_EP2);
    }

    std::string header_string_EP2;

    curl_EP2_GET_RELE_STATUS = curl_easy_init();
    if (curl_EP2_GET_RELE_STATUS) {
        curl_easy_setopt(curl_EP2_GET_RELE_STATUS, CURLOPT_URL, CURL_GETURI_RELE_EP2);
        curl_easy_setopt(curl_EP2_GET_RELE_STATUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_EP2_GET_RELE_STATUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_EP2_GET_RELE_STATUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_EP2_GET_RELE_STATUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_EP2_GET_RELE_STATUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_EP2_GET_RELE_STATUS, CURLOPT_WRITEDATA, &response_string_rele_EP2);
        curl_easy_setopt(curl_EP2_GET_RELE_STATUS, CURLOPT_HEADERDATA, &header_string_EP2);
    }

    curl_EP2_RESET_GPIO = curl_easy_init();
    if (curl_EP2_RESET_GPIO) {
        curl_easy_setopt(curl_EP2_RESET_GPIO, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_RESET_GPIO, CURLOPT_POSTFIELDS, RESET_GPIO);
    }

    curl_EP2_SET_START_ON = curl_easy_init();
    if (curl_EP2_SET_START_ON) {
        curl_easy_setopt(curl_EP2_SET_START_ON, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE1_ON);
    }

    curl_EP2_SET_START_OFF = curl_easy_init();
    if (curl_EP2_SET_START_OFF) {
        curl_easy_setopt(curl_EP2_SET_START_OFF, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE1_OFF);
    }

    curl_EP2_SET_INIBIZIONE_ON = curl_easy_init();
    if (curl_EP2_SET_INIBIZIONE_ON) {
        curl_easy_setopt(curl_EP2_SET_INIBIZIONE_ON, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_SET_INIBIZIONE_ON, CURLOPT_POSTFIELDS, SET_RELE2_ON);
    }

    curl_EP2_SET_INIBIZIONE_OFF = curl_easy_init();
    if (curl_EP2_SET_INIBIZIONE_OFF) {
        curl_easy_setopt(curl_EP2_SET_INIBIZIONE_OFF, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_SET_INIBIZIONE_OFF, CURLOPT_POSTFIELDS, SET_RELE2_OFF);
    }

    curl_EP2_SET_STOP_ON = curl_easy_init();
    if (curl_EP2_SET_STOP_ON) {
        curl_easy_setopt(curl_EP2_SET_STOP_ON, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_SET_STOP_ON, CURLOPT_POSTFIELDS, SET_RELE3_ON);
    }

    curl_EP2_SET_STOP_OFF = curl_easy_init();
    if (curl_EP2_SET_STOP_OFF) {
        curl_easy_setopt(curl_EP2_SET_STOP_OFF, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_SET_STOP_OFF, CURLOPT_POSTFIELDS, SET_RELE3_OFF);
    }

    curl_EP2_SET_RESET_ON = curl_easy_init();
    if (curl_EP2_SET_RESET_ON) {
        curl_easy_setopt(curl_EP2_SET_RESET_ON, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_SET_RESET_ON, CURLOPT_POSTFIELDS, SET_RELE4_ON);
    }

    curl_EP2_SET_RESET_OFF = curl_easy_init();
    if (curl_EP2_SET_RESET_OFF) {
        curl_easy_setopt(curl_EP2_SET_RESET_OFF, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_SET_RESET_OFF, CURLOPT_POSTFIELDS, SET_RELE4_OFF);
    }

    curl_EP2_SET_EVAUX_ON = curl_easy_init();
    if (curl_EP2_SET_EVAUX_ON) {
        curl_easy_setopt(curl_EP2_SET_EVAUX_ON, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_SET_EVAUX_ON, CURLOPT_POSTFIELDS, SET_RELE5_ON);
    }

    curl_EP2_SET_EVAUX_OFF = curl_easy_init();
    if (curl_EP2_SET_EVAUX_OFF) {
        curl_easy_setopt(curl_EP2_SET_EVAUX_OFF, CURLOPT_URL, CURL_SETURI_EP2);
        curl_easy_setopt(curl_EP2_SET_EVAUX_OFF, CURLOPT_POSTFIELDS, SET_RELE5_OFF);
    }

    //******************************ELETTROPOMPA3************************//

    std::string header_string_modbus_EP3;

    curl_EP3_GET_MODBUS = curl_easy_init();
    if (curl_EP3_GET_MODBUS) {
        curl_easy_setopt(curl_EP3_GET_MODBUS, CURLOPT_URL, CURL_GETURI_MODBUS_EP3);
        curl_easy_setopt(curl_EP3_GET_MODBUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_EP3_GET_MODBUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_EP3_GET_MODBUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_EP3_GET_MODBUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_EP3_GET_MODBUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_EP3_GET_MODBUS, CURLOPT_WRITEDATA, &response_string_modbus_EP3);
        curl_easy_setopt(curl_EP3_GET_MODBUS, CURLOPT_HEADERDATA, &header_string_modbus_EP3);
    }

    std::string header_string_EP3;

    curl_EP3_GET_RELE_STATUS = curl_easy_init();
    if (curl_EP3_GET_RELE_STATUS) {
        curl_easy_setopt(curl_EP3_GET_RELE_STATUS, CURLOPT_URL, CURL_GETURI_RELE_EP3);
        curl_easy_setopt(curl_EP3_GET_RELE_STATUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_EP3_GET_RELE_STATUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_EP3_GET_RELE_STATUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_EP3_GET_RELE_STATUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_EP3_GET_RELE_STATUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_EP3_GET_RELE_STATUS, CURLOPT_WRITEDATA, &response_string_rele_EP3);
        curl_easy_setopt(curl_EP3_GET_RELE_STATUS, CURLOPT_HEADERDATA, &header_string_EP3);
    }

    curl_EP3_RESET_GPIO = curl_easy_init();
    if (curl_EP3_RESET_GPIO) {
        curl_easy_setopt(curl_EP3_RESET_GPIO, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_RESET_GPIO, CURLOPT_POSTFIELDS, RESET_GPIO);
    }

    curl_EP3_SET_START_ON = curl_easy_init();
    if (curl_EP3_SET_START_ON) {
        curl_easy_setopt(curl_EP3_SET_START_ON, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE1_ON);
    }

    curl_EP3_SET_START_OFF = curl_easy_init();
    if (curl_EP3_SET_START_OFF) {
        curl_easy_setopt(curl_EP3_SET_START_OFF, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE1_OFF);
    }

    curl_EP3_SET_INIBIZIONE_ON = curl_easy_init();
    if (curl_EP3_SET_INIBIZIONE_ON) {
        curl_easy_setopt(curl_EP3_SET_INIBIZIONE_ON, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_SET_INIBIZIONE_ON, CURLOPT_POSTFIELDS, SET_RELE2_ON);
    }

    curl_EP3_SET_INIBIZIONE_OFF = curl_easy_init();
    if (curl_EP3_SET_INIBIZIONE_OFF) {
        curl_easy_setopt(curl_EP3_SET_INIBIZIONE_OFF, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_SET_INIBIZIONE_OFF, CURLOPT_POSTFIELDS, SET_RELE2_OFF);
    }

    curl_EP3_SET_STOP_ON = curl_easy_init();
    if (curl_EP3_SET_STOP_ON) {
        curl_easy_setopt(curl_EP3_SET_STOP_ON, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_SET_STOP_ON, CURLOPT_POSTFIELDS, SET_RELE3_ON);
    }

    curl_EP3_SET_STOP_OFF = curl_easy_init();
    if (curl_EP3_SET_STOP_OFF) {
        curl_easy_setopt(curl_EP3_SET_STOP_OFF, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_SET_STOP_OFF, CURLOPT_POSTFIELDS, SET_RELE3_OFF);
    }

    curl_EP3_SET_RESET_ON = curl_easy_init();
    if (curl_EP3_SET_RESET_ON) {
        curl_easy_setopt(curl_EP3_SET_RESET_ON, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_SET_RESET_ON, CURLOPT_POSTFIELDS, SET_RELE4_ON);
    }

    curl_EP3_SET_RESET_OFF = curl_easy_init();
    if (curl_EP3_SET_RESET_OFF) {
        curl_easy_setopt(curl_EP3_SET_RESET_OFF, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_SET_RESET_OFF, CURLOPT_POSTFIELDS, SET_RELE4_OFF);
    }

    curl_EP3_SET_EVAUX_ON = curl_easy_init();
    if (curl_EP3_SET_EVAUX_ON) {
        curl_easy_setopt(curl_EP3_SET_EVAUX_ON, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_SET_EVAUX_ON, CURLOPT_POSTFIELDS, SET_RELE5_ON);
    }

    curl_EP3_SET_EVAUX_OFF = curl_easy_init();
    if (curl_EP3_SET_EVAUX_OFF) {
        curl_easy_setopt(curl_EP3_SET_EVAUX_OFF, CURLOPT_URL, CURL_SETURI_EP3);
        curl_easy_setopt(curl_EP3_SET_EVAUX_OFF, CURLOPT_POSTFIELDS, SET_RELE5_OFF);
    }

    //***************************************************************************************************************//



    //******************************MOTOPOMPA1************************//

    std::string header_string_modbus_MP1;

    curl_MP1_GET_MODBUS = curl_easy_init();
    if (curl_MP1_GET_MODBUS) {
        curl_easy_setopt(curl_MP1_GET_MODBUS, CURLOPT_URL, CURL_GETURI_MODBUS_MP1);
        curl_easy_setopt(curl_MP1_GET_MODBUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_MP1_GET_MODBUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_MP1_GET_MODBUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_MP1_GET_MODBUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_MP1_GET_MODBUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_MP1_GET_MODBUS, CURLOPT_WRITEDATA, &response_string_modbus_MP1);
        curl_easy_setopt(curl_MP1_GET_MODBUS, CURLOPT_HEADERDATA, &header_string_modbus_MP1);
    }

    std::string header_string_MP1;

    curl_MP1_GET_RELE_STATUS = curl_easy_init();
    if (curl_MP1_GET_RELE_STATUS) {
        curl_easy_setopt(curl_MP1_GET_RELE_STATUS, CURLOPT_URL, CURL_GETURI_RELE_MP1);
        curl_easy_setopt(curl_MP1_GET_RELE_STATUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_MP1_GET_RELE_STATUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_MP1_GET_RELE_STATUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_MP1_GET_RELE_STATUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_MP1_GET_RELE_STATUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_MP1_GET_RELE_STATUS, CURLOPT_WRITEDATA, &response_string_rele_MP1);
        curl_easy_setopt(curl_MP1_GET_RELE_STATUS, CURLOPT_HEADERDATA, &header_string_MP1);
    }

    curl_MP1_RESET_GPIO = curl_easy_init();
    if (curl_MP1_RESET_GPIO) {
        curl_easy_setopt(curl_MP1_RESET_GPIO, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_RESET_GPIO, CURLOPT_POSTFIELDS, RESET_GPIO);
    }

    curl_MP1_SET_START_ON = curl_easy_init();
    if (curl_MP1_SET_START_ON) {
        curl_easy_setopt(curl_MP1_SET_START_ON, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE1_ON);
    }

    curl_MP1_SET_START_OFF = curl_easy_init();
    if (curl_MP1_SET_START_OFF) {
        curl_easy_setopt(curl_MP1_SET_START_OFF, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE1_OFF);
    }

    curl_MP1_SET_INIBIZIONE_ON = curl_easy_init();
    if (curl_MP1_SET_INIBIZIONE_ON) {
        curl_easy_setopt(curl_MP1_SET_INIBIZIONE_ON, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_SET_INIBIZIONE_ON, CURLOPT_POSTFIELDS, SET_RELE2_ON);
    }

    curl_MP1_SET_INIBIZIONE_OFF = curl_easy_init();
    if (curl_MP1_SET_INIBIZIONE_OFF) {
        curl_easy_setopt(curl_MP1_SET_INIBIZIONE_OFF, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_SET_INIBIZIONE_OFF, CURLOPT_POSTFIELDS, SET_RELE2_OFF);
    }

    curl_MP1_SET_STOP_ON = curl_easy_init();
    if (curl_MP1_SET_STOP_ON) {
        curl_easy_setopt(curl_MP1_SET_STOP_ON, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_SET_STOP_ON, CURLOPT_POSTFIELDS, SET_RELE3_ON);
    }

    curl_MP1_SET_STOP_OFF = curl_easy_init();
    if (curl_MP1_SET_STOP_OFF) {
        curl_easy_setopt(curl_MP1_SET_STOP_OFF, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_SET_STOP_OFF, CURLOPT_POSTFIELDS, SET_RELE3_OFF);
    }

    curl_MP1_SET_RESET_ON = curl_easy_init();
    if (curl_MP1_SET_RESET_ON) {
        curl_easy_setopt(curl_MP1_SET_RESET_ON, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_SET_RESET_ON, CURLOPT_POSTFIELDS, SET_RELE4_ON);
    }

    curl_MP1_SET_RESET_OFF = curl_easy_init();
    if (curl_MP1_SET_RESET_OFF) {
        curl_easy_setopt(curl_MP1_SET_RESET_OFF, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_SET_RESET_OFF, CURLOPT_POSTFIELDS, SET_RELE4_OFF);
    }

    curl_MP1_SET_EVAUX_ON = curl_easy_init();
    if (curl_MP1_SET_EVAUX_ON) {
        curl_easy_setopt(curl_MP1_SET_EVAUX_ON, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_SET_EVAUX_ON, CURLOPT_POSTFIELDS, SET_RELE5_ON);
    }

    curl_MP1_SET_EVAUX_OFF = curl_easy_init();
    if (curl_MP1_SET_EVAUX_OFF) {
        curl_easy_setopt(curl_MP1_SET_EVAUX_OFF, CURLOPT_URL, CURL_SETURI_MP1);
        curl_easy_setopt(curl_MP1_SET_EVAUX_OFF, CURLOPT_POSTFIELDS, SET_RELE5_OFF);
    }

    //******************************MOTOPOMPA2************************//


    std::string header_string_modbus_MP2;

    curl_MP2_GET_MODBUS = curl_easy_init();
    if (curl_MP2_GET_MODBUS) {
        curl_easy_setopt(curl_MP2_GET_MODBUS, CURLOPT_URL, CURL_GETURI_MODBUS_MP2);
        curl_easy_setopt(curl_MP2_GET_MODBUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_MP2_GET_MODBUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_MP2_GET_MODBUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_MP2_GET_MODBUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_MP2_GET_MODBUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_MP2_GET_MODBUS, CURLOPT_WRITEDATA, &response_string_modbus_MP2);
        curl_easy_setopt(curl_MP2_GET_MODBUS, CURLOPT_HEADERDATA, &header_string_modbus_MP2);
    }

    std::string header_string_MP2;

    curl_MP2_GET_RELE_STATUS = curl_easy_init();
    if (curl_MP2_GET_RELE_STATUS) {
        curl_easy_setopt(curl_MP2_GET_RELE_STATUS, CURLOPT_URL, CURL_GETURI_RELE_MP2);
        curl_easy_setopt(curl_MP2_GET_RELE_STATUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_MP2_GET_RELE_STATUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_MP2_GET_RELE_STATUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_MP2_GET_RELE_STATUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_MP2_GET_RELE_STATUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_MP2_GET_RELE_STATUS, CURLOPT_WRITEDATA, &response_string_rele_MP2);
        curl_easy_setopt(curl_MP2_GET_RELE_STATUS, CURLOPT_HEADERDATA, &header_string_MP2);
    }

    curl_MP2_RESET_GPIO = curl_easy_init();
    if (curl_MP2_RESET_GPIO) {
        curl_easy_setopt(curl_MP2_RESET_GPIO, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_RESET_GPIO, CURLOPT_POSTFIELDS, RESET_GPIO);
    }

    curl_MP2_SET_START_ON = curl_easy_init();
    if (curl_MP2_SET_START_ON) {
        curl_easy_setopt(curl_MP2_SET_START_ON, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE1_ON);
    }

    curl_MP2_SET_START_OFF = curl_easy_init();
    if (curl_MP2_SET_START_OFF) {
        curl_easy_setopt(curl_MP2_SET_START_OFF, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE1_OFF);
    }

    curl_MP2_SET_INIBIZIONE_ON = curl_easy_init();
    if (curl_MP2_SET_INIBIZIONE_ON) {
        curl_easy_setopt(curl_MP2_SET_INIBIZIONE_ON, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_SET_INIBIZIONE_ON, CURLOPT_POSTFIELDS, SET_RELE2_ON);
    }

    curl_MP2_SET_INIBIZIONE_OFF = curl_easy_init();
    if (curl_MP2_SET_INIBIZIONE_OFF) {
        curl_easy_setopt(curl_MP2_SET_INIBIZIONE_OFF, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_SET_INIBIZIONE_OFF, CURLOPT_POSTFIELDS, SET_RELE2_OFF);
    }

    curl_MP2_SET_STOP_ON = curl_easy_init();
    if (curl_MP2_SET_STOP_ON) {
        curl_easy_setopt(curl_MP2_SET_STOP_ON, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_SET_STOP_ON, CURLOPT_POSTFIELDS, SET_RELE3_ON);
    }

    curl_MP2_SET_STOP_OFF = curl_easy_init();
    if (curl_MP2_SET_STOP_OFF) {
        curl_easy_setopt(curl_MP2_SET_STOP_OFF, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_SET_STOP_OFF, CURLOPT_POSTFIELDS, SET_RELE3_OFF);
    }

    curl_MP2_SET_RESET_ON = curl_easy_init();
    if (curl_MP2_SET_RESET_ON) {
        curl_easy_setopt(curl_MP2_SET_RESET_ON, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_SET_RESET_ON, CURLOPT_POSTFIELDS, SET_RELE4_ON);
    }

    curl_MP2_SET_RESET_OFF = curl_easy_init();
    if (curl_MP2_SET_RESET_OFF) {
        curl_easy_setopt(curl_MP2_SET_RESET_OFF, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_SET_RESET_OFF, CURLOPT_POSTFIELDS, SET_RELE4_OFF);
    }

    curl_MP2_SET_EVAUX_ON = curl_easy_init();
    if (curl_MP2_SET_EVAUX_ON) {
        curl_easy_setopt(curl_MP2_SET_EVAUX_ON, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_SET_EVAUX_ON, CURLOPT_POSTFIELDS, SET_RELE5_ON);
    }

    curl_MP2_SET_EVAUX_OFF = curl_easy_init();
    if (curl_MP2_SET_EVAUX_OFF) {
        curl_easy_setopt(curl_MP2_SET_EVAUX_OFF, CURLOPT_URL, CURL_SETURI_MP2);
        curl_easy_setopt(curl_MP2_SET_EVAUX_OFF, CURLOPT_POSTFIELDS, SET_RELE5_OFF);
    }

    //******************************JOKEY1************************//

    std::string header_string_JOKEY1;

    curl_JOKEY1_GET_RELE_STATUS = curl_easy_init();
    if (curl_JOKEY1_GET_RELE_STATUS) {
        curl_easy_setopt(curl_JOKEY1_GET_RELE_STATUS, CURLOPT_URL, CURL_GETURI_RELE_JK1);
        curl_easy_setopt(curl_JOKEY1_GET_RELE_STATUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_JOKEY1_GET_RELE_STATUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_JOKEY1_GET_RELE_STATUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_JOKEY1_GET_RELE_STATUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_JOKEY1_GET_RELE_STATUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_JOKEY1_GET_RELE_STATUS, CURLOPT_WRITEDATA, &response_string_JOKEY1);
        curl_easy_setopt(curl_JOKEY1_GET_RELE_STATUS, CURLOPT_HEADERDATA, &header_string_JOKEY1);
    }

    curl_JOKEY1_RESET_GPIO = curl_easy_init();
    if (curl_JOKEY1_RESET_GPIO) {
        curl_easy_setopt(curl_JOKEY1_RESET_GPIO, CURLOPT_URL, CURL_SETURI_JK1);
        curl_easy_setopt(curl_JOKEY1_RESET_GPIO, CURLOPT_POSTFIELDS, RESET_GPIO);
    }

    curl_JOKEY1_SET_START_ON = curl_easy_init();
    if (curl_JOKEY1_SET_START_ON) {
        curl_easy_setopt(curl_JOKEY1_SET_START_ON, CURLOPT_URL, CURL_SETURI_JK1);
        curl_easy_setopt(curl_JOKEY1_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE1_ON);
    }

    curl_JOKEY1_SET_START_OFF = curl_easy_init();
    if (curl_JOKEY1_SET_START_OFF) {
        curl_easy_setopt(curl_JOKEY1_SET_START_OFF, CURLOPT_URL, CURL_SETURI_JK1);
        curl_easy_setopt(curl_JOKEY1_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE1_OFF);
    }

    curl_JOKEY1_SET_INIBIZIONE_ON = curl_easy_init();
    if (curl_JOKEY1_SET_INIBIZIONE_ON) {
        curl_easy_setopt(curl_JOKEY1_SET_INIBIZIONE_ON, CURLOPT_URL, CURL_SETURI_JK1);
        curl_easy_setopt(curl_JOKEY1_SET_INIBIZIONE_ON, CURLOPT_POSTFIELDS, SET_RELE2_ON);
    }

    curl_JOKEY1_SET_INIBIZIONE_OFF = curl_easy_init();
    if (curl_JOKEY1_SET_INIBIZIONE_OFF) {
        curl_easy_setopt(curl_JOKEY1_SET_INIBIZIONE_OFF, CURLOPT_URL, CURL_SETURI_JK1);
        curl_easy_setopt(curl_JOKEY1_SET_INIBIZIONE_OFF, CURLOPT_POSTFIELDS, SET_RELE2_OFF);
    }


    //******************************JOKEY1************************//

    std::string header_string_JOKEY2;

    curl_JOKEY2_GET_RELE_STATUS = curl_easy_init();
    if (curl_JOKEY2_GET_RELE_STATUS) {
        curl_easy_setopt(curl_JOKEY2_GET_RELE_STATUS, CURLOPT_URL, CURL_GETURI_RELE_JK2);
        curl_easy_setopt(curl_JOKEY2_GET_RELE_STATUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_JOKEY2_GET_RELE_STATUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_JOKEY2_GET_RELE_STATUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_JOKEY2_GET_RELE_STATUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_JOKEY2_GET_RELE_STATUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_JOKEY2_GET_RELE_STATUS, CURLOPT_WRITEDATA, &response_string_JOKEY2);
        curl_easy_setopt(curl_JOKEY2_GET_RELE_STATUS, CURLOPT_HEADERDATA, &header_string_JOKEY2);
    }

    curl_JOKEY2_RESET_GPIO = curl_easy_init();
    if (curl_JOKEY2_RESET_GPIO) {
        curl_easy_setopt(curl_JOKEY2_RESET_GPIO, CURLOPT_URL, CURL_SETURI_JK2);
        curl_easy_setopt(curl_JOKEY2_RESET_GPIO, CURLOPT_POSTFIELDS, RESET_GPIO);
    }

    curl_JOKEY2_SET_START_ON = curl_easy_init();
    if (curl_JOKEY2_SET_START_ON) {
        curl_easy_setopt(curl_JOKEY2_SET_START_ON, CURLOPT_URL, CURL_SETURI_JK2);
        curl_easy_setopt(curl_JOKEY2_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE1_ON);
    }

    curl_JOKEY2_SET_START_OFF = curl_easy_init();
    if (curl_JOKEY2_SET_START_OFF) {
        curl_easy_setopt(curl_JOKEY2_SET_START_OFF, CURLOPT_URL, CURL_SETURI_JK2);
        curl_easy_setopt(curl_JOKEY2_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE1_OFF);
    }

    curl_JOKEY2_SET_INIBIZIONE_ON = curl_easy_init();
    if (curl_JOKEY2_SET_INIBIZIONE_ON) {
        curl_easy_setopt(curl_JOKEY2_SET_INIBIZIONE_ON, CURLOPT_URL, CURL_SETURI_JK2);
        curl_easy_setopt(curl_JOKEY2_SET_INIBIZIONE_ON, CURLOPT_POSTFIELDS, SET_RELE2_ON);
    }

    curl_JOKEY2_SET_INIBIZIONE_OFF = curl_easy_init();
    if (curl_JOKEY2_SET_INIBIZIONE_OFF) {
        curl_easy_setopt(curl_JOKEY2_SET_INIBIZIONE_OFF, CURLOPT_URL, CURL_SETURI_JK2);
        curl_easy_setopt(curl_JOKEY2_SET_INIBIZIONE_OFF, CURLOPT_POSTFIELDS, SET_RELE2_OFF);
    }



    //***********************************SPRINKLER************************************//


    std::string header_string_SPRINKLER;

    curl_SPRINKLER_GET_RELE_STATUS = curl_easy_init();
    if (curl_SPRINKLER_GET_RELE_STATUS) {
        curl_easy_setopt(curl_SPRINKLER_GET_RELE_STATUS, CURLOPT_URL, CURL_GETURI_RELE_SP1);
        curl_easy_setopt(curl_SPRINKLER_GET_RELE_STATUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_SPRINKLER_GET_RELE_STATUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_SPRINKLER_GET_RELE_STATUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_SPRINKLER_GET_RELE_STATUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_SPRINKLER_GET_RELE_STATUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_SPRINKLER_GET_RELE_STATUS, CURLOPT_WRITEDATA, &response_string_SPRINKLER);
        curl_easy_setopt(curl_SPRINKLER_GET_RELE_STATUS, CURLOPT_HEADERDATA, &header_string_SPRINKLER);
    }

    curl_SPRINKLER_RESET_GPIO = curl_easy_init();
    if (curl_SPRINKLER_RESET_GPIO) {
        curl_easy_setopt(curl_SPRINKLER_RESET_GPIO, CURLOPT_URL, CURL_SETURI_SP1);
        curl_easy_setopt(curl_SPRINKLER_RESET_GPIO, CURLOPT_POSTFIELDS, RESET_GPIO);
    }



    curl_SPRINKLER1_SET_START_ON = curl_easy_init();
    if (curl_SPRINKLER1_SET_START_ON) {
        curl_easy_setopt(curl_SPRINKLER1_SET_START_ON, CURLOPT_URL, CURL_SETURI_SP1);
        curl_easy_setopt(curl_SPRINKLER1_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE1_ON);
    }

    curl_SPRINKLER1_SET_START_OFF = curl_easy_init();
    if (curl_SPRINKLER1_SET_START_OFF) {
        curl_easy_setopt(curl_SPRINKLER1_SET_START_OFF, CURLOPT_URL, CURL_SETURI_SP1);
        curl_easy_setopt(curl_SPRINKLER1_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE1_OFF);
    }




    curl_SPRINKLER2_SET_START_ON = curl_easy_init();
    if (curl_SPRINKLER2_SET_START_ON) {
        curl_easy_setopt(curl_SPRINKLER2_SET_START_ON, CURLOPT_URL, CURL_SETURI_SP1);
        curl_easy_setopt(curl_SPRINKLER2_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE2_ON);
    }

    curl_SPRINKLER2_SET_START_OFF = curl_easy_init();
    if (curl_SPRINKLER2_SET_START_OFF) {
        curl_easy_setopt(curl_SPRINKLER2_SET_START_OFF, CURLOPT_URL, CURL_SETURI_SP1);
        curl_easy_setopt(curl_SPRINKLER2_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE2_OFF);
    }




    curl_SPRINKLER3_SET_START_ON = curl_easy_init();
    if (curl_SPRINKLER3_SET_START_ON) {
        curl_easy_setopt(curl_SPRINKLER3_SET_START_ON, CURLOPT_URL, CURL_SETURI_SP1);
        curl_easy_setopt(curl_SPRINKLER3_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE3_ON);
    }

    curl_SPRINKLER3_SET_START_OFF = curl_easy_init();
    if (curl_SPRINKLER3_SET_START_OFF) {
        curl_easy_setopt(curl_SPRINKLER3_SET_START_OFF, CURLOPT_URL, CURL_SETURI_SP1);
        curl_easy_setopt(curl_SPRINKLER3_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE3_OFF);
    }





    curl_SPRINKLER4_SET_START_ON = curl_easy_init();
    if (curl_SPRINKLER4_SET_START_ON) {
        curl_easy_setopt(curl_SPRINKLER4_SET_START_ON, CURLOPT_URL, CURL_SETURI_SP1);
        curl_easy_setopt(curl_SPRINKLER4_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE4_ON);
    }

    curl_SPRINKLER4_SET_START_OFF = curl_easy_init();
    if (curl_SPRINKLER4_SET_START_OFF) {
        curl_easy_setopt(curl_SPRINKLER4_SET_START_OFF, CURLOPT_URL, CURL_SETURI_SP1);
        curl_easy_setopt(curl_SPRINKLER4_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE4_OFF);
    }



    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//
    //*************************************************************************************************//

    //********************** RESET RELE ***************************//

    send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_RESET_GPIO);
    send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_RESET_GPIO);
    send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_RESET_GPIO);


    send_curl_request(MOTOPOMPA1_RELE,curl_MP1_RESET_GPIO);


    send_curl_request(JOKEY1,curl_JOKEY1_RESET_GPIO);
    send_curl_request(JOKEY2,curl_JOKEY2_RESET_GPIO);


    send_curl_request(SPRINKLER,curl_SPRINKLER_RESET_GPIO);

    sleep(3);

    //*************************************************************//

    char message_to_send[10000];// = (char*)malloc(sizeof(char) * payload_size);

    //	//****************************************************************//

    std::cout << "START CONTROL LOOP" << std::endl;

    while(1)
    {

        try {

            //get_teltonika_status();
            grab_network_interface();

if(line_rele_luce_rossa == false)
            {
            send_curl_request(ELETTROPOMPA1_MB,curl_EP1_GET_MODBUS);
            send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_GET_RELE_STATUS);

            send_curl_request(ELETTROPOMPA2_MB,curl_EP2_GET_MODBUS);
            send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_GET_RELE_STATUS);

            send_curl_request(ELETTROPOMPA3_MB,curl_EP3_GET_MODBUS);
            send_curl_request(ELETTROPOMPA3_RELE,curl_EP3_GET_RELE_STATUS);



            send_curl_request(MOTOPOMPA1_MB,curl_MP1_GET_MODBUS);
            send_curl_request(MOTOPOMPA1_RELE,curl_MP1_GET_RELE_STATUS);


            send_curl_request(JOKEY1,curl_JOKEY1_GET_RELE_STATUS);

            send_curl_request(JOKEY2,curl_JOKEY2_GET_RELE_STATUS);


            send_curl_request(SPRINKLER,curl_SPRINKLER_GET_RELE_STATUS);
}
            else
            {
                line_ep1_status = false;
                line_ep2_status = false;
                line_ep3_status = false;
                line_mp1_status = false;
                line_jk1_status = false;
                line_jk2_status = false;
                line_sp_status = false;
            }

            //*********************************************************//

            //**************************************************************//
            //*************************** EP1 *******************************//
            //**************************************************************//
            int index_reg1 = 0;
            uint16_t tab_reg_ep1_16[6] = {0};
            int elettropompa1_reg0[16] = {0};
            int elettropompa1_reg1[16] = {0};
            int elettropompa1_reg2 = 0;
            int elettropompa1_reg3 = 0;
            int16_t elettropompa1_reg4 = 0;
            int16_t elettropompa1_reg5_1 = 0;
            int16_t elettropompa1_reg5_2 = 0;

            std::vector<std::string> array_ep1 = split(response_string_modbus_EP1,';');
            if(array_ep1.size() > 1)
            {
                for(std::string var : array_ep1)
                {
                    if(!var.empty())
                    {
                        tab_reg_ep1_16[index_reg1] = std::stoul(var,nullptr,0);
                        index_reg1++;
                    }
                }

                //**************** grub registri EP **********************//
                for(int ind = 0; ind < 16; ind++)
                {
                    elettropompa1_reg0[ind] = (int)(0x01 & (tab_reg_ep1_16[0] >> ind));
                    elettropompa1_reg1[ind] = (int)(0x01 & (tab_reg_ep1_16[1] >> ind));
                }
                elettropompa1_reg2 = tab_reg_ep1_16[2];
                elettropompa1_reg3 = tab_reg_ep1_16[3];
                elettropompa1_reg4 = tab_reg_ep1_16[4];
                elettropompa1_reg5_1 = (int16_t)(tab_reg_ep1_16[5] >> 8);
                elettropompa1_reg5_2 = (int16_t)tab_reg_ep1_16[5];

            }

            std::vector<std::string> array_ep1_rele = split(response_string_rele_EP1,',');
            //printf("%s\r\n",response_string_rele_EP1.c_str());

            if(array_ep1_rele.size() == 6)
            {
                line_rele_start_ep1_status = std::stoul(array_ep1_rele[0],nullptr,0);
                line_rele_inib_ep1_status = std::stoul(array_ep1_rele[1],nullptr,0);
                line_rele_stop_ep1_status = std::stoul(array_ep1_rele[2],nullptr,0);
                line_rele_reset_ep1_status = std::stoul(array_ep1_rele[3],nullptr,0);
                line_rele_evaux_ep1_status = std::stoul(array_ep1_rele[4],nullptr,0);

            }

            //**************************************************************//
            //*************************** EP2 *******************************//
            //**************************************************************//
            int index_reg2 = 0;
            uint16_t tab_reg_ep2_16[6] = {0};
            int elettropompa2_reg0[16] = {0};
            int elettropompa2_reg1[16] = {0};
            int elettropompa2_reg2 = 0;
            int elettropompa2_reg3 = 0;
            int16_t elettropompa2_reg4 = 0;
            int16_t elettropompa2_reg5_1 = 0;
            int16_t elettropompa2_reg5_2 = 0;

            std::vector<std::string> array_ep2 = split(response_string_modbus_EP2,';');
            if(array_ep1.size() > 1)
            {
                for(std::string var : array_ep2)
                {
                    if(!var.empty())
                    {
                        tab_reg_ep2_16[index_reg2] = std::stoul(var,nullptr,0);
                        index_reg2++;
                    }
                }

                //**************** grub registri EP **********************//
                for(int ind = 0; ind < 16; ind++)
                {
                    elettropompa2_reg0[ind] = (int)(0x01 & (tab_reg_ep2_16[0] >> ind));
                    elettropompa2_reg1[ind] = (int)(0x01 & (tab_reg_ep2_16[1] >> ind));
                }
                elettropompa2_reg2 = tab_reg_ep2_16[2];
                elettropompa2_reg3 = tab_reg_ep2_16[3];
                elettropompa2_reg4 = tab_reg_ep2_16[4];
                elettropompa2_reg5_1 = (int16_t)(tab_reg_ep2_16[5] >> 8);
                elettropompa2_reg5_2 = (int16_t)tab_reg_ep2_16[5];

            }

            std::vector<std::string> array_ep2_rele = split(response_string_rele_EP2,',');

            if(array_ep2_rele.size() == 6)
            {
                line_rele_start_ep2_status = std::stoul(array_ep2_rele[0],nullptr,0);
                line_rele_inib_ep2_status = std::stoul(array_ep2_rele[1],nullptr,0);
                line_rele_stop_ep2_status = std::stoul(array_ep2_rele[2],nullptr,0);
                line_rele_reset_ep2_status = std::stoul(array_ep2_rele[3],nullptr,0);
                line_rele_evaux_ep2_status = std::stoul(array_ep2_rele[4],nullptr,0);

            }

            //**************************************************************//
            //*************************** EP3 *******************************//
            //**************************************************************//
            int index_reg3 = 0;
            uint16_t tab_reg_ep3_16[6] = {0};
            int elettropompa3_reg0[16] = {0};
            int elettropompa3_reg1[16] = {0};
            int elettropompa3_reg2 = 0;
            int elettropompa3_reg3 = 0;
            int16_t elettropompa3_reg4 = 0;
            int16_t elettropompa3_reg5_1 = 0;
            int16_t elettropompa3_reg5_2 = 0;

            std::vector<std::string> array_ep3 = split(response_string_modbus_EP3,';');
            if(array_ep1.size() > 1)
            {
                for(std::string var : array_ep3)
                {
                    if(!var.empty())
                    {
                        tab_reg_ep3_16[index_reg3] = std::stoul(var,nullptr,0);
                        index_reg3++;
                    }
                }

                //**************** grub registri EP **********************//
                for(int ind = 0; ind < 16; ind++)
                {
                    elettropompa3_reg0[ind] = (int)(0x01 & (tab_reg_ep3_16[0] >> ind));
                    elettropompa3_reg1[ind] = (int)(0x01 & (tab_reg_ep3_16[1] >> ind));
                }
                elettropompa3_reg2 = tab_reg_ep3_16[2];
                elettropompa3_reg3 = tab_reg_ep3_16[3];
                elettropompa3_reg4 = tab_reg_ep3_16[4];
                elettropompa3_reg5_1 = (int16_t)(tab_reg_ep3_16[5] >> 8);
                elettropompa3_reg5_2 = (int16_t)tab_reg_ep3_16[5];

            }

            std::vector<std::string> array_ep3_rele = split(response_string_rele_EP3,',');

            if(array_ep1_rele.size() == 6)
            {
                line_rele_start_ep3_status = std::stoul(array_ep3_rele[0],nullptr,0);
                line_rele_inib_ep3_status = std::stoul(array_ep3_rele[1],nullptr,0);
                line_rele_stop_ep3_status = std::stoul(array_ep3_rele[2],nullptr,0);
                line_rele_reset_ep3_status = std::stoul(array_ep3_rele[3],nullptr,0);
                line_rele_evaux_ep3_status = std::stoul(array_ep3_rele[4],nullptr,0);

            }

            //**************************************************************//
            //*************************** MP1 *******************************//
            //**************************************************************//

            int index_reg = 0;
            uint16_t tab_reg_mp1_16[15] = {0};
            int motopompa1_reg1[16] = {0};
            int motopompa1_reg2[16] = {0};
            int motopompa1_reg3[16] = {0};
            int motopompa1_reg4 = 0;
            int motopompa1_reg5 = 0;
            int motopompa1_reg6 = 0;
            int motopompa1_reg7 = 0;
            int motopompa1_reg8 = 0;
            int motopompa1_reg9 = 0;
            int motopompa1_reg10 = 0;
            int motopompa1_reg11 = 0;
            int motopompa1_reg12 = 0;
            int motopompa1_reg13 = {0};
            int motopompa1_reg14_1 = {0};
            int motopompa1_reg14_2 = {0};

            std::vector<std::string> array_mp1 = split(response_string_modbus_MP1,';');
            //printf("%s\r\n",response_string_modbus_MP1.c_str());


            if(array_mp1.size() > 1)
            {

                for(std::string var : array_mp1)
                {
                    if(!var.empty())
                    {
                        tab_reg_mp1_16[index_reg] = std::stoul(var,nullptr,0);
                        index_reg++;
                    }
                }

                //**************** grub registri MP **********************//
                for(int ind = 0; ind < 16;ind++)
                {
                    motopompa1_reg1[ind] = (int)(0x01 & (tab_reg_mp1_16[1] >> ind));
                    motopompa1_reg2[ind] = (int)(0x01 & (tab_reg_mp1_16[2] >> ind));
                    motopompa1_reg3[ind] = (int)(0x01 & (tab_reg_mp1_16[3] >> ind));
                    //motopompa1_reg13[ind] = (int)(0x01 & (tab_reg_mp_16[13] >> ind));
                    //motopompa1_reg14[ind] = (int)(0x01 & (tab_reg_mp_16[14] >> ind));
                }

                motopompa1_reg4 = tab_reg_mp1_16[4];
                motopompa1_reg5 = tab_reg_mp1_16[5];
                motopompa1_reg6 = tab_reg_mp1_16[6];
                motopompa1_reg7 = tab_reg_mp1_16[7];
                motopompa1_reg8 = tab_reg_mp1_16[8];
                motopompa1_reg9 = tab_reg_mp1_16[9];
                motopompa1_reg10 = tab_reg_mp1_16[10];
                motopompa1_reg11 = tab_reg_mp1_16[11];
                motopompa1_reg12 = tab_reg_mp1_16[12];

                motopompa1_reg13 = (uint8_t)(tab_reg_mp1_16[13]);

                motopompa1_reg14_1 = (int16_t)(tab_reg_mp1_16[14] >> 8);
                motopompa1_reg14_2 = (int16_t)tab_reg_mp1_16[14];

            }

            std::vector<std::string> array_mp1_rele = split(response_string_rele_MP1,',');
            //printf("%s\r\n",response_string_rele_MP1.c_str());

            if(array_mp1_rele.size() == 6)
            {
                line_rele_start_mp1_status = std::stoul(array_mp1_rele[0],nullptr,0);
                line_rele_inib_mp1_status = std::stoul(array_mp1_rele[1],nullptr,0);
                line_rele_stop_mp1_status = std::stoul(array_mp1_rele[2],nullptr,0);
                line_rele_reset_mp1_status = std::stoul(array_mp1_rele[3],nullptr,0);
                line_rele_evaux_mp1_status = std::stoul(array_mp1_rele[4],nullptr,0);

            }

            //**************************************************************//
            //*************************** JK1 *******************************//
            //**************************************************************//

            std::vector<std::string> array_jk1_rele = split(response_string_JOKEY1,',');

            if(array_jk1_rele.size() == 6)
            {
                line_rele_start_jk1_status = std::stoul(array_jk1_rele[0],nullptr,0);
                line_rele_inib_jk1_status = std::stoul(array_jk1_rele[1],nullptr,0);
		}
            //**************************************************************//
            //*************************** JK2 *******************************//
            //**************************************************************//

            std::vector<std::string> array_jk2_rele = split(response_string_JOKEY2,',');

            if(array_jk2_rele.size() == 6)
            {
                line_rele_start_jk2_status = std::stoul(array_jk2_rele[0],nullptr,0);
                line_rele_inib_jk2_status = std::stoul(array_jk2_rele[1],nullptr,0);
            }



            //**************************************************************//
            //*************************** SP *******************************//
            //**************************************************************//

            std::vector<std::string> array_sp_rele = split(response_string_SPRINKLER,',');

            if(array_sp_rele.size() == 6)
            {
                line_rele_start_sp1_status = std::stoul(array_sp_rele[0],nullptr,0);
                line_rele_start_sp2_status = std::stoul(array_sp_rele[1],nullptr,0);
                line_rele_start_sp3_status = std::stoul(array_sp_rele[2],nullptr,0);
                line_rele_start_sp4_status = std::stoul(array_sp_rele[3],nullptr,0);

            }


            //************************************************************************************//

            printf("\r\n ELETTRO_POMPA1 %s %s\r\n ELETTRO_POMPA2 %s %s\r\n ELETTRO_POMPA2 %s %s\r\n MOTOPOMPA1 %s %s\r\n JOKEY1 %s\r\n  JOKEY2 %s\r\n SPRINKLER %s\r\n",
                   response_string_modbus_EP1.c_str(),
                   response_string_rele_EP1.c_str(),
                   response_string_modbus_EP2.c_str(),
                   response_string_rele_EP2.c_str(),
                   response_string_modbus_EP3.c_str(),
                   response_string_rele_EP3.c_str(),

                   response_string_modbus_MP1.c_str(),
                   response_string_rele_MP1.c_str(),
                   response_string_JOKEY1.c_str(),
                   response_string_JOKEY2.c_str(),

                   response_string_SPRINKLER.c_str()

                   );

            float sensore_pressione_volt_in = 0;
            float sensore_livello_volt_in = 0;
            float sensore_pressione_volt = 0;
            float sensore_livello_volt = 0;
            float sensore_pressione_current = 0;
            float sensore_livello_current = 0;

            sensore_pressione_volt_in = read_ADvalue_ch1((char*)"in_voltage2");
            sensore_livello_volt_in = read_ADvalue_ch1((char*)"in_voltage6");

            sensore_pressione_volt = sensore_pressione_volt_in * ((RP1 + RP2)/RP2);
            sensore_livello_volt = sensore_livello_volt_in * ((RP1 + RP2)/RP2);

            sensore_pressione_current = sensore_pressione_volt / RSHUNT;
            sensore_livello_current = sensore_livello_volt / RSHUNT;

            printf("ANALOG CHANNEL SPV[%f]SLV[%f] SPC[%f]SLC[%f] SP[%f]SL[%f]\r\n",
                   sensore_pressione_volt,sensore_livello_volt,
                   sensore_pressione_current,sensore_livello_current,
                   sensore_pressione,sensore_livello);

            sensore_pressione = sensore_pressione_current;
            sensore_livello = sensore_livello_current;

            MQTTAsync_message pubmsg = MQTTAsync_message_initializer;

            gettimeofday(&JGuardian_param_istance.tp, NULL);

            json payload_msg;
            payload_msg["rt"] = true;
            payload_msg["u"] = DEVICE;
            payload_msg["ts"] = JGuardian_param_istance.tp.tv_sec;
            payload_msg["t"] = 30;
            payload_msg["m"] = {


                    //************** MOTOPOMPA1 ***************//
            {{"m", "_1_1_0"}, {"v", motopompa1_reg1[0]}},
            {{"m", "_1_1_1"}, {"v", motopompa1_reg1[1]}},
            {{"m", "_1_1_2"}, {"v", motopompa1_reg1[2]}},
            {{"m", "_1_1_3"}, {"v", motopompa1_reg1[3]}},
            {{"m", "_1_1_4"}, {"v", motopompa1_reg1[4]}},
            {{"m", "_1_1_5"}, {"v", motopompa1_reg1[5]}},
            {{"m", "_1_1_6"}, {"v", motopompa1_reg1[6]}},
            {{"m", "_1_1_7"}, {"v", motopompa1_reg1[7]}},
            {{"m", "_1_1_8"}, {"v", motopompa1_reg1[8]}},
            {{"m", "_1_1_9"}, {"v", motopompa1_reg1[9]}},
            {{"m", "_1_1_10"}, {"v", motopompa1_reg1[10]}},
            {{"m", "_1_1_11"}, {"v", motopompa1_reg1[11]}},
            {{"m", "_1_1_12"}, {"v", motopompa1_reg1[12]}},
            {{"m", "_1_1_13"}, {"v", motopompa1_reg1[13]}},
            {{"m", "_1_1_14"}, {"v", motopompa1_reg1[14]}},
            {{"m", "_1_1_15"}, {"v", motopompa1_reg1[15]}},

            {{"m", "_1_2_0"}, {"v", motopompa1_reg2[0]}},
            {{"m", "_1_2_1"}, {"v", motopompa1_reg2[1]}},
            {{"m", "_1_2_2"}, {"v", motopompa1_reg2[2]}},
            {{"m", "_1_2_3"}, {"v", motopompa1_reg2[3]}},
            {{"m", "_1_2_4"}, {"v", motopompa1_reg2[4]}},
            {{"m", "_1_2_5"}, {"v", motopompa1_reg2[5]}},
            {{"m", "_1_2_6"}, {"v", motopompa1_reg2[6]}},
            {{"m", "_1_2_7"}, {"v", motopompa1_reg2[7]}},
            {{"m", "_1_2_8"}, {"v", motopompa1_reg2[8]}},
            {{"m", "_1_2_9"}, {"v", motopompa1_reg2[9]}},
            {{"m", "_1_2_10"}, {"v", motopompa1_reg2[10]}},
            {{"m", "_1_2_11"}, {"v", motopompa1_reg2[11]}},
            {{"m", "_1_2_12"}, {"v", motopompa1_reg2[12]}},
            {{"m", "_1_2_13"}, {"v", motopompa1_reg2[13]}},
            {{"m", "_1_2_14"}, {"v", motopompa1_reg2[14]}},
            {{"m", "_1_2_15"}, {"v", motopompa1_reg2[15]}},

            {{"m", "_1_3_0"}, {"v", motopompa1_reg3[0]}},
            {{"m", "_1_3_1"}, {"v", motopompa1_reg3[1]}},
            {{"m", "_1_3_2"}, {"v", motopompa1_reg3[2]}},
            {{"m", "_1_3_3"}, {"v", motopompa1_reg3[3]}},
            {{"m", "_1_3_4"}, {"v", motopompa1_reg3[4]}},
            {{"m", "_1_3_5"}, {"v", motopompa1_reg3[5]}},
            {{"m", "_1_3_6"}, {"v", motopompa1_reg3[6]}},
            {{"m", "_1_3_7"}, {"v", motopompa1_reg3[7]}},
            {{"m", "_1_3_8"}, {"v", motopompa1_reg3[8]}},
            {{"m", "_1_3_9"}, {"v", motopompa1_reg3[9]}},

            {{"m", "_1_3_10"}, {"v", motopompa1_reg3[10]}},
            {{"m", "_1_3_11"}, {"v", motopompa1_reg3[11]}},
            {{"m", "_1_3_12"}, {"v", motopompa1_reg3[12]}},
            {{"m", "_1_3_13"}, {"v", motopompa1_reg3[13]}},
            {{"m", "_1_3_14"}, {"v", motopompa1_reg3[14]}},
            {{"m", "_1_3_15"}, {"v", motopompa1_reg3[15]}},

            {{"m", "_1_4"}, {"v", motopompa1_reg4}},

            {{"m", "_1_5"}, {"v", motopompa1_reg5}},

            {{"m", "_1_6"}, {"v", motopompa1_reg6}},

            {{"m", "_1_7"}, {"v", motopompa1_reg7}},

            {{"m", "_1_8"}, {"v", motopompa1_reg8}},

            {{"m", "_1_9"}, {"v", motopompa1_reg9}},

            {{"m", "_1_10"}, {"v", motopompa1_reg10}},

            {{"m", "_1_11"}, {"v", motopompa1_reg11}},

            {{"m", "_1_12"}, {"v", motopompa1_reg12}},

            {{"m", "_1_13"}, {"v", motopompa1_reg13}},

            {{"m", "_1_14_1"}, {"v", motopompa1_reg14_1}},

            {{"m", "_1_14_2"}, {"v", motopompa1_reg14_2}},



            //************** ELETTROPOMPA1 ***************//

            {{"m", "_3_0_0"}, {"v", elettropompa1_reg0[0]}},
            {{"m", "_3_0_1"}, {"v", elettropompa1_reg0[1]}},
            {{"m", "_3_0_2"}, {"v", elettropompa1_reg0[2]}},
            {{"m", "_3_0_3"}, {"v", elettropompa1_reg0[3]}},
            {{"m", "_3_0_4"}, {"v", elettropompa1_reg0[4]}},
            {{"m", "_3_0_5"}, {"v", elettropompa1_reg0[5]}},
            {{"m", "_3_0_6"}, {"v", elettropompa1_reg0[6]}},
            {{"m", "_3_0_7"}, {"v", elettropompa1_reg0[7]}},
            {{"m", "_3_0_8"}, {"v", elettropompa1_reg0[8]}},
            {{"m", "_3_0_9"}, {"v", elettropompa1_reg0[9]}},
            {{"m", "_3_0_10"}, {"v", elettropompa1_reg0[10]}},
            {{"m", "_3_0_11"}, {"v", elettropompa1_reg0[11]}},
            {{"m", "_3_0_12"}, {"v", elettropompa1_reg0[12]}},
            {{"m", "_3_0_13"}, {"v", elettropompa1_reg0[13]}},
            {{"m", "_3_0_14"}, {"v", elettropompa1_reg0[14]}},
            {{"m", "_3_0_15"}, {"v", elettropompa1_reg0[15]}},

            {{"m", "_3_1_0"}, {"v", elettropompa1_reg1[0]}},
            {{"m", "_3_1_1"}, {"v", elettropompa1_reg1[1]}},
            {{"m", "_3_1_2"}, {"v", elettropompa1_reg1[2]}},
            {{"m", "_3_1_3"}, {"v", elettropompa1_reg1[3]}},
            {{"m", "_3_1_4"}, {"v", elettropompa1_reg1[4]}},
            {{"m", "_3_1_5"}, {"v", elettropompa1_reg1[5]}},
            {{"m", "_3_1_6"}, {"v", elettropompa1_reg1[6]}},
            {{"m", "_3_1_7"}, {"v", elettropompa1_reg1[7]}},
            {{"m", "_3_1_8"}, {"v", elettropompa1_reg1[8]}},
            {{"m", "_3_1_9"}, {"v", elettropompa1_reg1[9]}},
            {{"m", "_3_1_10"}, {"v", elettropompa1_reg1[10]}},
            {{"m", "_3_1_11"}, {"v", elettropompa1_reg1[11]}},
            {{"m", "_3_1_12"}, {"v", elettropompa1_reg1[12]}},
            {{"m", "_3_1_13"}, {"v", elettropompa1_reg1[13]}},
            {{"m", "_3_1_14"}, {"v", elettropompa1_reg1[14]}},
            {{"m", "_3_1_15"}, {"v", elettropompa1_reg1[15]}},

            {{"m", "_3_2"}, {"v", elettropompa1_reg2}},

            {{"m", "_3_3"}, {"v", elettropompa1_reg3}},

            {{"m", "_3_4"}, {"v", elettropompa1_reg4}},

            {{"m", "_3_5_1"}, {"v", elettropompa1_reg5_1}},

            {{"m", "_3_5_2"}, {"v", elettropompa1_reg5_2}},

            //************** ELETTROPOMPA2 ***************//

            {{"m", "_4_0_0"}, {"v", elettropompa2_reg0[0]}},
            {{"m", "_4_0_1"}, {"v", elettropompa2_reg0[1]}},
            {{"m", "_4_0_2"}, {"v", elettropompa2_reg0[2]}},
            {{"m", "_4_0_3"}, {"v", elettropompa2_reg0[3]}},
            {{"m", "_4_0_4"}, {"v", elettropompa2_reg0[4]}},
            {{"m", "_4_0_5"}, {"v", elettropompa2_reg0[5]}},
            {{"m", "_4_0_6"}, {"v", elettropompa2_reg0[6]}},
            {{"m", "_4_0_7"}, {"v", elettropompa2_reg0[7]}},
            {{"m", "_4_0_8"}, {"v", elettropompa2_reg0[8]}},
            {{"m", "_4_0_9"}, {"v", elettropompa2_reg0[9]}},
            {{"m", "_4_0_10"}, {"v", elettropompa2_reg0[10]}},
            {{"m", "_4_0_11"}, {"v", elettropompa2_reg0[11]}},
            {{"m", "_4_0_12"}, {"v", elettropompa2_reg0[12]}},
            {{"m", "_4_0_13"}, {"v", elettropompa2_reg0[13]}},
            {{"m", "_4_0_14"}, {"v", elettropompa2_reg0[14]}},
            {{"m", "_4_0_15"}, {"v", elettropompa2_reg0[15]}},

            {{"m", "_4_1_0"}, {"v", elettropompa2_reg1[0]}},
            {{"m", "_4_1_1"}, {"v", elettropompa2_reg1[1]}},
            {{"m", "_4_1_2"}, {"v", elettropompa2_reg1[2]}},
            {{"m", "_4_1_3"}, {"v", elettropompa2_reg1[3]}},
            {{"m", "_4_1_4"}, {"v", elettropompa2_reg1[4]}},
            {{"m", "_4_1_5"}, {"v", elettropompa2_reg1[5]}},
            {{"m", "_4_1_6"}, {"v", elettropompa2_reg1[6]}},
            {{"m", "_4_1_7"}, {"v", elettropompa2_reg1[7]}},
            {{"m", "_4_1_8"}, {"v", elettropompa2_reg1[8]}},
            {{"m", "_4_1_9"}, {"v", elettropompa2_reg1[9]}},
            {{"m", "_4_1_10"}, {"v", elettropompa2_reg1[10]}},
            {{"m", "_4_1_11"}, {"v", elettropompa2_reg1[11]}},
            {{"m", "_4_1_12"}, {"v", elettropompa2_reg1[12]}},
            {{"m", "_4_1_13"}, {"v", elettropompa2_reg1[13]}},
            {{"m", "_4_1_14"}, {"v", elettropompa2_reg1[14]}},
            {{"m", "_4_1_15"}, {"v", elettropompa2_reg1[15]}},

            {{"m", "_4_2"}, {"v", elettropompa2_reg2}},

            {{"m", "_4_3"}, {"v", elettropompa2_reg3}},

            {{"m", "_4_4"}, {"v", elettropompa2_reg4}},

            {{"m", "_4_5_1"}, {"v", elettropompa2_reg5_1}},

            {{"m", "_4_5_2"}, {"v", elettropompa2_reg5_2}},


            //************** ELETTROPOMPA3 ***************//

            {{"m", "_5_0_0"}, {"v", elettropompa3_reg0[0]}},
            {{"m", "_5_0_1"}, {"v", elettropompa3_reg0[1]}},
            {{"m", "_5_0_2"}, {"v", elettropompa3_reg0[2]}},
            {{"m", "_5_0_3"}, {"v", elettropompa3_reg0[3]}},
            {{"m", "_5_0_4"}, {"v", elettropompa3_reg0[4]}},
            {{"m", "_5_0_5"}, {"v", elettropompa3_reg0[5]}},
            {{"m", "_5_0_6"}, {"v", elettropompa3_reg0[6]}},
            {{"m", "_5_0_7"}, {"v", elettropompa3_reg0[7]}},
            {{"m", "_5_0_8"}, {"v", elettropompa3_reg0[8]}},
            {{"m", "_5_0_9"}, {"v", elettropompa3_reg0[9]}},
            {{"m", "_5_0_10"}, {"v", elettropompa3_reg0[10]}},
            {{"m", "_5_0_11"}, {"v", elettropompa3_reg0[11]}},
            {{"m", "_5_0_12"}, {"v", elettropompa3_reg0[12]}},
            {{"m", "_5_0_13"}, {"v", elettropompa3_reg0[13]}},
            {{"m", "_5_0_14"}, {"v", elettropompa3_reg0[14]}},
            {{"m", "_5_0_15"}, {"v", elettropompa3_reg0[15]}},

            {{"m", "_5_1_0"}, {"v", elettropompa3_reg1[0]}},
            {{"m", "_5_1_1"}, {"v", elettropompa3_reg1[1]}},
            {{"m", "_5_1_2"}, {"v", elettropompa3_reg1[2]}},
            {{"m", "_5_1_3"}, {"v", elettropompa3_reg1[3]}},
            {{"m", "_5_1_4"}, {"v", elettropompa3_reg1[4]}},
            {{"m", "_5_1_5"}, {"v", elettropompa3_reg1[5]}},
            {{"m", "_5_1_6"}, {"v", elettropompa3_reg1[6]}},
            {{"m", "_5_1_7"}, {"v", elettropompa3_reg1[7]}},
            {{"m", "_5_1_8"}, {"v", elettropompa3_reg1[8]}},
            {{"m", "_5_1_9"}, {"v", elettropompa3_reg1[9]}},
            {{"m", "_5_1_10"}, {"v", elettropompa3_reg1[10]}},
            {{"m", "_5_1_11"}, {"v", elettropompa3_reg1[11]}},
            {{"m", "_5_1_12"}, {"v", elettropompa3_reg1[12]}},
            {{"m", "_5_1_13"}, {"v", elettropompa3_reg1[13]}},
            {{"m", "_5_1_14"}, {"v", elettropompa3_reg1[14]}},
            {{"m", "_5_1_15"}, {"v", elettropompa3_reg1[15]}},

            {{"m", "_5_2"}, {"v", elettropompa3_reg2}},

            {{"m", "_5_3"}, {"v", elettropompa3_reg3}},

            {{"m", "_5_4"}, {"v", elettropompa3_reg4}},

            {{"m", "_5_5_1"}, {"v", elettropompa3_reg5_1}},

            {{"m", "_5_5_2"}, {"v", elettropompa3_reg5_2}},




            //************************* STATO RELE ********************//

            {{"m", RELE_CAMERA_STATO}, {"v", line_rele_camera_status}},
            {{"m", RELE_LUCI_STATO}, {"v", line_rele_luci_status}},

            {{"m", RELE_START_EP1_STATO}, {"v", line_rele_start_ep1_status}},
            {{"m", RELE_INIB_EP1_STATO}, {"v", line_rele_inib_ep1_status}},
            {{"m", RELE_STOP_EP1_STATO}, {"v", line_rele_stop_ep1_status}},
            {{"m", RELE_RESET_EP1_STATO}, {"v", line_rele_reset_ep1_status}},
            {{"m", RELE_EVAUX_EP1_STATO}, {"v", line_rele_evaux_ep1_status}},
            {{"m", STATUS_EP1_STATO}, {"v", line_ep1_status}},


            {{"m", RELE_START_EP2_STATO}, {"v", line_rele_start_ep2_status}},
            {{"m", RELE_INIB_EP2_STATO}, {"v", line_rele_inib_ep2_status}},
            {{"m", RELE_STOP_EP2_STATO}, {"v", line_rele_stop_ep2_status}},
            {{"m", RELE_RESET_EP2_STATO}, {"v", line_rele_reset_ep2_status}},
            {{"m", RELE_EVAUX_EP2_STATO}, {"v", line_rele_evaux_ep2_status}},
            {{"m", STATUS_EP2_STATO}, {"v", line_ep2_status}},


            {{"m", RELE_START_EP3_STATO}, {"v", line_rele_start_ep3_status}},
            {{"m", RELE_INIB_EP3_STATO}, {"v", line_rele_inib_ep3_status}},
            {{"m", RELE_STOP_EP3_STATO}, {"v", line_rele_stop_ep3_status}},
            {{"m", RELE_RESET_EP3_STATO}, {"v", line_rele_reset_ep3_status}},
            {{"m", RELE_EVAUX_EP3_STATO}, {"v", line_rele_evaux_ep3_status}},
            {{"m", STATUS_EP3_STATO}, {"v", line_ep3_status}},


            {{"m", RELE_START_MP1_STATO}, {"v", line_rele_start_mp1_status}},
            {{"m", RELE_INIB_MP1_STATO}, {"v", line_rele_inib_mp1_status}},
            {{"m", RELE_STOP_MP1_STATO}, {"v", line_rele_stop_mp1_status}},
            {{"m", RELE_RESET_MP1_STATO}, {"v", line_rele_reset_mp1_status}},
            {{"m", RELE_EVAUX_MP1_STATO}, {"v", line_rele_evaux_mp1_status}},
            {{"m", STATUS_MP1_STATO}, {"v", line_mp1_status}},

            {{"m", RELE_START_JK1_STATO}, {"v", line_rele_start_jk1_status}},
            {{"m", RELE_INIB_JK1_STATO}, {"v", line_rele_inib_jk1_status}},
            {{"m", STATUS_JK1_STATO}, {"v", line_jk1_status}},


            {{"m", RELE_START_JK2_STATO}, {"v", line_rele_start_jk2_status}},
            {{"m", RELE_INIB_JK2_STATO}, {"v", line_rele_inib_jk2_status}},
            {{"m", STATUS_JK2_STATO}, {"v", line_jk2_status}},


            {{"m", RELE_START_SP1_STATO}, {"v", line_rele_start_sp1_status}},
            {{"m", RELE_START_SP2_STATO}, {"v", line_rele_start_sp2_status}},
            {{"m", RELE_START_SP3_STATO}, {"v", line_rele_start_sp3_status}},
            {{"m", RELE_START_SP4_STATO}, {"v", line_rele_start_sp4_status}},
            {{"m", STATUS_SP_STATO}, {"v", line_sp_status}},

            {{"m", LAST_COMMAND_RECEIVED}, {"v", last_command_recv}},

            {{"m", LIVELLO_PRESSIONE}, {"v", sensore_pressione}},
            {{"m", LIVELLO_LIVELLO}, {"v", sensore_livello}},

            {{"m", VPN_STATE}, {"v", vpn_state}},

            {{"m", VPN_IP}, {"v", vpn_ip_tunnel}},

            {{"m", RELE_LED_ROSSO}, {"v", line_rele_luce_rossa}},
            {{"m", RELE_LED_VERDE}, {"v", line_rele_luce_verde}},

            {{"m", BUTTON_VALIDATE_STATE}, {"v", button_validate_state}}

        };

        int payload_size = strlen(payload_msg.dump().c_str());
        memset(message_to_send,0,4000);
        memcpy(message_to_send,payload_msg.dump().c_str(),payload_size);
        message_to_send[payload_size] = 0;

        //printf("\r\n %s \r\n", message_to_send); // @suppress("Method cannot be resolved")

        pubmsg.payload = (void*)message_to_send;//payload_char; // @suppress("Method cannot be resolved")
        pubmsg.payloadlen = payload_size;
        pubmsg.qos = QOS;
        pubmsg.retained = 0;
        deliveredtoken = 0;

        if((MQTTAsync_isConnected(client) == 1)&&(start_remote_test == true))
        {
            int rc;
            MQTTAsync_responseOptions opts = MQTTAsync_responseOptions_initializer;
            opts.onSuccess = onSend;
            opts.context = client;

            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            gpio_write(USER_LED, USER_LED_OFFSET, 1);


            if ((rc = MQTTAsync_sendMessage(client, TOPIC_RT, &pubmsg, &opts)) != MQTTASYNC_SUCCESS)
            {
                printf("Failed to start sendMessage, return code %d\n", rc);
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "Failed to start sendMessage, return code %d" << rc << endl;
                pLogger->error(ss);
            }

            sleep(1);//0.5s
        }
        else if((MQTTAsync_isConnected(client) == 1)&&(start_remote_test == false))
        {
            gpio_write(USER_LED, USER_LED_OFFSET, 1);

            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            sleep(1);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
            sleep(1);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            sleep(1);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
            sleep(1);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            sleep(1);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
            sleep(1);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            sleep(1);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
            sleep(1);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            sleep(1);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
            sleep(1);
        }
        else if(MQTTAsync_isConnected(client) == 0)
        {
            gpio_write(USER_LED, USER_LED_OFFSET, 0);

            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            usleep(100);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
            usleep(100);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            usleep(100);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
            usleep(100);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            usleep(100);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
            usleep(100);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            usleep(100);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
            usleep(100);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 1);
            usleep(100);
            gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
            usleep(100);
        }

    }

    catch (const std::exception& e) // caught by reference to base
    {
        std::cout << " a standard exception was caught, with message: '"
                  << e.what() << "'\n";
    }

}

MQTTAsync_destroy(&client);

return false;

}



//***********************************************************************************************************************//
static size_t OnWriteData(void* buffer, size_t size, size_t nmemb, void* lpVoid)
{
    std::string* str = dynamic_cast<std::string*>((std::string *)lpVoid);
    if( NULL == str || NULL == buffer )
    {
        return -1;
    }
    char* pData = (char*)buffer;
    str->append(pData, size * nmemb);
    return nmemb;
}

std::string get_teltonika_status(void)
{

    std::string strUrlLogin = "http://10.100.0.1/api/login";
    std::string strResponseData = "";
    std::string strResponseDataStatus = "";
    CURL *pCurlHandleLogin = curl_easy_init();
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_CUSTOMREQUEST, "POST");
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_URL, strUrlLogin.c_str());

    struct curl_slist *hs=NULL;
    hs = curl_slist_append(hs, "Content-Type: application/json");
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_HTTPHEADER, hs);
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_POSTFIELDS, "{\"username\":\"admin\",\"password\":\"Fisitron319086!\"}");

    // Set the user name and password
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_USERPWD, "admin:Fisitron319086!");
    // Set the authentication method to the digest authentication
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_HTTPAUTH, CURLAUTH_BASIC);
    // Set the callback function
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_WRITEFUNCTION, OnWriteData);
    // Set the parameters of the callback function to get the returned information
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_WRITEDATA, &strResponseData);
    // Timeout settings for receiving the data. If receiving data is not completed within 5 seconds, the application will exit directly
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_TIMEOUT, 5);
    // Set the redirection times to avoid too many redirections
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_MAXREDIRS, 1);
    // Connection timeout duration. If the duration is too short, the client application will be disconnected before the data request sent by the application reaches the device
    curl_easy_setopt(pCurlHandleLogin, CURLOPT_CONNECTTIMEOUT, 5);


    CURLcode nRet = curl_easy_perform(pCurlHandleLogin);
    if (0 == nRet)
    {
        std::string json_str = strResponseData;
        json payload = json::parse(json_str);
        json j1 =  payload["data"];
        json j2 =  j1["token"];

        std::string token = j2.dump();

        if(token.size()>2)
        {
            token.erase(0, 1);
            token.pop_back();
        }

        sleep(1);

        std::string strUrlStatus = "http://10.100.0.1/api/system/device/status";
        //std::string strUrlStatus = "http://10.100.0.1/api/wireless/interfaces/status";

        CURL *pCurlHandleStatus  = curl_easy_init();
        curl_easy_setopt(pCurlHandleStatus, CURLOPT_CUSTOMREQUEST, "GET");
        curl_easy_setopt(pCurlHandleStatus, CURLOPT_URL, strUrlStatus.c_str());

        char auth[100] = {0};
        sprintf(auth,"Authorization: Bearer %s",token.c_str());

        struct curl_slist *hs=NULL;
        hs = curl_slist_append(hs, "Content-Type: application/json");
        hs = curl_slist_append(hs, auth);
        curl_easy_setopt(pCurlHandleStatus, CURLOPT_HTTPHEADER, hs);

        // Set the user name and password
        //curl_easy_setopt(pCurlHandleStatus, CURLOPT_USERPWD, "admin:Fisitron319086!");
        // Set the authentication method to the digest authentication
        //curl_easy_setopt(pCurlHandleStatus, CURLOPT_HTTPAUTH, CURLAUTH_BASIC);
        // Set the callback function
        curl_easy_setopt(pCurlHandleStatus, CURLOPT_WRITEFUNCTION, OnWriteData);
        // Set the parameters of the callback function to get the returned information
        curl_easy_setopt(pCurlHandleStatus, CURLOPT_WRITEDATA, &strResponseDataStatus);
        // Timeout settings for receiving the data. If receiving data is not completed within 5 seconds, the application will exit directly
        curl_easy_setopt(pCurlHandleStatus, CURLOPT_TIMEOUT, 5);
        // Set the redirection times to avoid too many redirections
        curl_easy_setopt(pCurlHandleStatus, CURLOPT_MAXREDIRS, 1);
        // Connection timeout duration. If the duration is too short, the client application will be disconnected before the data request sent by the application reaches the device
        curl_easy_setopt(pCurlHandleStatus, CURLOPT_CONNECTTIMEOUT, 5);


        nRet = curl_easy_perform(pCurlHandleStatus);
        if (0 == nRet)
        {
            cout << strResponseDataStatus;
            //json status = json::parse(strResponseDataStatus);
        }
    }

    return strResponseDataStatus;
}

//*****************************************************************************************************************************//


int start_vpn(void)
{
    char* command = "openvpn";
    char* argument_list[] = {"openvpn", "fisitron.ovpn", NULL};

    printf("START VPN\r\n");//vpn_show_ip = true;
    printf("Creating another process using fork()...\n");

    pid_vpn = fork();

    if (pid_vpn == 0) {
        // Newly spawned child Process. This will be taken over by "ls -l"
        int status_code = execvp(command, argument_list);

        printf("ls -l has taken control of this child process. This won't execute unless it terminates abnormally!\n");

        if (status_code == -1) {
            printf("Terminated Incorrectly\n");
            return 1;
        }
    }
    else {
        // Old Parent process. The C program will come here
        printf("This line will be printed\n");
    }

    printf("PROCESS VPN WITH PID [%d] IS CREATED\r\n",pid_vpn);

    return 0;
}


int stop_vpn(void)
{

    printf("STOP VPN\r\n");

    if(pid_vpn > 0)
    {
        printf("PROCESS VPN WITH PID [%d] IS KILLED\r\n",pid_vpn);

        kill(pid_vpn, SIGTERM);

    }

    //vpn_show_ip = false;

    return 0;
}


int grab_network_interface(void)
{
    struct ifaddrs* ptr_ifaddrs = nullptr;

    auto result = getifaddrs(&ptr_ifaddrs);
    if( result != 0 ){
        std::cout << "`getifaddrs()` failed: " << strerror(errno) << std::endl;

        return EX_OSERR;
    }

    for(
        struct ifaddrs* ptr_entry = ptr_ifaddrs;
        ptr_entry != nullptr;
        ptr_entry = ptr_entry->ifa_next
        ){
        std::string ipaddress_human_readable_form;
        std::string netmask_human_readable_form;

        std::string interface_name = std::string(ptr_entry->ifa_name);


        if( ptr_entry->ifa_addr != nullptr ){
            sa_family_t address_family = ptr_entry->ifa_addr->sa_family;
            if( address_family == AF_INET ){
                // IPv4

                // Be aware that the `ifa_addr`, `ifa_netmask` and `ifa_data` fields might contain nullptr.
                // Dereferencing nullptr causes "Undefined behavior" problems.
                // So it is need to check these fields before dereferencing.
                if( ptr_entry->ifa_addr != nullptr ){
                    char buffer[INET_ADDRSTRLEN] = {0, };
                    inet_ntop(
                                address_family,
                                &((struct sockaddr_in*)(ptr_entry->ifa_addr))->sin_addr,
                                buffer,
                                INET_ADDRSTRLEN
                                );

                    ipaddress_human_readable_form = std::string(buffer);
                }

                if( ptr_entry->ifa_netmask != nullptr ){
                    char buffer[INET_ADDRSTRLEN] = {0, };
                    inet_ntop(
                                address_family,
                                &((struct sockaddr_in*)(ptr_entry->ifa_netmask))->sin_addr,
                                buffer,
                                INET_ADDRSTRLEN
                                );

                    netmask_human_readable_form = std::string(buffer);
                }

                //std::cout << interface_name << ": IP address = " << ipaddress_human_readable_form << ", netmask = " << netmask_human_readable_form << std::endl;

                if (interface_name.find("tun") != std::string::npos) {
                    vpn_state = true;
                    vpn_ip_tunnel = ipaddress_human_readable_form;
                }
                else
                {
                    vpn_state = false;
                    vpn_ip_tunnel = "";
                }

            }
            else if( address_family == AF_INET6 ){
                // IPv6
                uint32_t scope_id = 0;
                if( ptr_entry->ifa_addr != nullptr ){
                    char buffer[INET6_ADDRSTRLEN] = {0, };
                    inet_ntop(
                                address_family,
                                &((struct sockaddr_in6*)(ptr_entry->ifa_addr))->sin6_addr,
                                buffer,
                                INET6_ADDRSTRLEN
                                );

                    ipaddress_human_readable_form = std::string(buffer);
                    scope_id = ((struct sockaddr_in6*)(ptr_entry->ifa_addr))->sin6_scope_id;
                }

                if( ptr_entry->ifa_netmask != nullptr ){
                    char buffer[INET6_ADDRSTRLEN] = {0, };
                    inet_ntop(
                                address_family,
                                &((struct sockaddr_in6*)(ptr_entry->ifa_netmask))->sin6_addr,
                                buffer,
                                INET6_ADDRSTRLEN
                                );

                    netmask_human_readable_form = std::string(buffer);
                }

                //std::cout << interface_name << ": IP address = " << ipaddress_human_readable_form << ", netmask = " << netmask_human_readable_form << ", Scope-ID = " << scope_id << std::endl;

                //                if(interface_name.find("tun") > 0)
                //                {
                //                    vpn_ip_tunnel = ipaddress_human_readable_form;
                //                }
            }
            else {
                // AF_UNIX, AF_UNSPEC, AF_PACKET etc.
                // If ignored, delete this section.
            }
        }
    }

    freeifaddrs(ptr_ifaddrs);
    return EX_OK;
}



