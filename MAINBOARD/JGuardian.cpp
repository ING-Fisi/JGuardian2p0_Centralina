//******************************************************************************************************************//
#include "JGuardian.h"
#include "command.h"
#include "CppTimer.h"


using namespace std;
using namespace CPlusPlusLogging;

Logger* pLogger = NULL; // Create the object pointer for Logger Class

#define TIMER_CMD 3
#define TIMEOUT_RESPONSE_HUB 1000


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

    JOKEY,
}machine_type;


std::string response_string_modbus_EP1;
std::string response_string_rele_EP1;

std::string response_string_modbus_EP2;
std::string response_string_rele_EP2;

std::string response_string_JOKEY;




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


CURL* curl_JOKEY_GET_RELE_STATUS;
CURL* curl_JOKEY_RESET_GPIO;
CURL* curl_JOKEY_SET_START_ON;
CURL* curl_JOKEY_SET_START_OFF;
CURL* curl_JOKEY_SET_INIBIZIONE_ON;
CURL* curl_JOKEY_SET_INIBIZIONE_OFF;


bool send_curl_request(machine_type mt,CURL* curl_req)
{
    switch(mt)
    {

    case ELETTROPOMPA1_MB:
        if (curl_req) {
            response_string_modbus_EP1.clear();
            CURLcode res = curl_easy_perform(curl_req);
            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() ELETTROPOMPA1 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() ELETTROPOMPA1 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
            }
            return true;
        }
        break;


    case ELETTROPOMPA1_RELE:
        if (curl_req) {
            response_string_rele_EP1.clear();
            CURLcode res = curl_easy_perform(curl_req);
            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() ELETTROPOMPA1 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() ELETTROPOMPA1 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
            }
            return true;
        }
        break;

    case ELETTROPOMPA2_MB:
        if (curl_req) {
            response_string_modbus_EP2.clear();
            CURLcode res = curl_easy_perform(curl_req);
            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() ELETTROPOMPA2 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() ELETTROPOMPA2 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
            }
            return true;
        }
        break;


    case ELETTROPOMPA2_RELE:
        if (curl_req) {
            response_string_rele_EP2.clear();
            CURLcode res = curl_easy_perform(curl_req);
            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() ELETTROPOMPA2 failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() ELETTROPOMPA2 failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
            }
            return true;
        }
        break;

    case JOKEY:

        if (curl_req) {
            response_string_JOKEY.clear();
            CURLcode res = curl_easy_perform(curl_req);
            /* Check for errors */
            if(res != CURLE_OK)
            {
                printf("curl_easy_perform() JOKEY failed: %s\r\n",curl_easy_strerror(res));
                std::ostringstream ss;
                ss << endl;
                ss << "\t" << "curl_easy_perform() JOKEY failed " << curl_easy_strerror(res)<< endl;
                pLogger->error(ss);
            }
            return true;
        }
        break;
    }

    return false;
}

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

bool line_rele_start_ep2_status = false;
bool line_rele_inib_ep2_status = false;
bool line_rele_stop_ep2_status = false;
bool line_rele_reset_ep2_status = false;
bool line_rele_evaux_ep2_status = false;

bool line_rele_start_jk_status = false;
bool line_rele_inib_jk_status = false;


//RELE 1 -> LUCE ROSSA
//RELE 2 -> LUCE VERDE
//RELE 3 -> LAMPEGGIANTE
//RELE 4 -> ALIM NVR




//#define PORT_RELE_NVR "/dev/gpiochip5"
//#define OFFSET_RELE_NVR 5

//#define PORT_RELE3 "/dev/gpiochip2"
//#define OFFSET_RELE3 7



#define RELE1_LUCE_ROSSA "/dev/gpiochip5"
#define RELE1_LUCE_ROSSA_OFFSET 5

#define RELE2_LUCE_VERDE "/dev/gpiochip8"
#define RELE2_LUCE_VERDE_OFFSET 7

#define RELE3_LUCI_LAMPEGGIANTE "/dev/gpiochip2"
#define RELE3_LUCI_LAMPEGGIANTE_OFFSET 7

#define RELE4_ALIM_NVR "/dev/gpiochip7"
#define RELE4_ALIM_NVR_OFFSET 11

#define LED_EXT "/dev/gpiochip5"
#define LED_EXT_OFFSET 0

#define USER_LED "/dev/gpiochip7"
#define USER_LED_OFFSET 7

#define USER_PUSH_BUTTON "/dev/gpiochip0"
#define OFFSET_USER_PUSH_BUTTON 8


//*************************** ADC *********************************//
#include "Analog.h"
#define SENSORE_PRESSIONE_A_OFFSET 10479
#define SENSORE_PRESSIONE_B_OFFSET 10479

//0bar 10479 -> 9.2bar 34200
// 34200 - 10479 =

#define SENSORE_PRESSIONE_A_2_20m 19500
#define SENSORE_PRESSIONE_B_16BAR 59478


int sensore_pressione_a = 0;
int sensore_pressione_b = 0;
//***********************************************************************//


int messageArrived(void *context, char *topicName, int topicLen, MQTTAsync_message *message) {
    printf("Message arrived\n");
    //printf("Topic: %s\n", topicName);

    char *messagePayload = (char*)malloc(message->payloadlen + 1);
    strncpy(messagePayload, (char*)message->payload, message->payloadlen);
    printf("message: %s\n", messagePayload);

    // json j = json::parse(messagePayload);

    messagePayload[message->payloadlen] = '\0';


    //  START SETTIMANNALE ////
    if(strcmp(messagePayload,REMOTE_START) == 0 )
    {
        gpio_write(RELE3_LUCI_LAMPEGGIANTE, RELE3_LUCI_LAMPEGGIANTE_OFFSET, 1);
        start_remote_test = true;
        line_rele_luci_status = true;

    }

    //  stop SETTIMANNALE ////

    if(strcmp(messagePayload,REMOTE_STOP) == 0 )
    {
        gpio_write(RELE3_LUCI_LAMPEGGIANTE, RELE3_LUCI_LAMPEGGIANTE_OFFSET, 0);
        start_remote_test = false;
        line_rele_luci_status = false;

        //********************** RESET RELE ***************************//
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_RESET_GPIO);
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_RESET_GPIO);


        send_curl_request(JOKEY,curl_JOKEY_RESET_GPIO);
        //**************************************************************//

        gpio_write(RELE4_ALIM_NVR, RELE4_ALIM_NVR_OFFSET, 0);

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

    //********************************************************************************************************//
    if(strcmp(messagePayload,REMOTE_RELE_CAMERA_ON) == 0 )
    {
        printf("COMANDO ATTIVAZIONE RELE CAMERA\r\n");

        gpio_write(RELE4_ALIM_NVR, RELE4_ALIM_NVR_OFFSET, 1);

        line_rele_camera_status = true;

    }

    else if(strcmp(messagePayload,REMOTE_RELE_CAMERA_OFF) == 0 )
    {
        printf("COMANDO DISATTIVAZIONE RELE CAMERA\r\n");

        gpio_write(RELE4_ALIM_NVR, RELE4_ALIM_NVR_OFFSET, 0);

        line_rele_camera_status = false;
    }

    //************************************************************************************************//
    if(strcmp(messagePayload,REMOTE_RELE_LUCI_ON) == 0 )
    {
        printf("COMANDO ATTIVAZIONE RELE LUCI\r\n");

        gpio_write(RELE3_LUCI_LAMPEGGIANTE, RELE3_LUCI_LAMPEGGIANTE_OFFSET, 1);

        line_rele_luci_status = true;
    }

    else if(strcmp(messagePayload,REMOTE_RELE_LUCI_OFF) == 0 )
    {
        printf("COMANDO DISATTIVAZIONE RELE LUCI\r\n");

        gpio_write(RELE3_LUCI_LAMPEGGIANTE, RELE3_LUCI_LAMPEGGIANTE_OFFSET, 0);

        line_rele_luci_status = false;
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


    //************************************************************************************************//

    if(strcmp(messagePayload,REMOTE_START_JK) == 0 )
    {
        printf("COMANDO curl_JOKEY_SET_START_ON\r\n");
        send_curl_request(JOKEY,curl_JOKEY_SET_START_ON);
        //line_rele_start_jk_status = true;
    }

    else if(strcmp(messagePayload,REMOTE_STOP_JK) == 0 )
    {
        printf("COMANDO curl_JOKEY_SET_START_OFF\r\n");
        send_curl_request(JOKEY,curl_JOKEY_SET_START_OFF);
        //line_rele_start_jk_status = false;

    }

    if(strcmp(messagePayload,REMOTE_INIB_JK_ON) == 0 )
    {
        printf("COMANDO curl_JOKEY_SET_INIBIZIONE_ON\r\n");
        send_curl_request(JOKEY,curl_JOKEY_SET_INIBIZIONE_ON);
        //line_rele_inib_jk_status = true;
    }

    else if(strcmp(messagePayload,REMOTE_INIB_JK_OFF) == 0 )
    {
        printf("COMANDO curl_JOKEY_SET_INIBIZIONE_OFF\r\n");
        send_curl_request(JOKEY,curl_JOKEY_SET_INIBIZIONE_OFF);
        //line_rele_inib_jk_status = false;
    }
    //************************************************************************************************//


    MQTTAsync_freeMessage(&message);
    MQTTAsync_free(topicName);
    free(messagePayload);

    return 1;
}



void connlost(void *context, char *cause)
{

    printf("Connection lost\r\n");
    std::ostringstream ss;
    ss << endl;
    ss << "\t" << "Connection lost";
    pLogger->error(ss);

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
    gpio_write(USER_LED, USER_LED_OFFSET, 0);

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

}

//*********************************************************************************************//

size_t writeFunction(void* ptr, size_t size, size_t nmemb, std::string* data) {
    data->append((char*)ptr, size * nmemb);
    return size * nmemb;
}


bool mqtt_connection(void)
{
    RS256Validator signer(rsa_publ_key,rsa_priv_key);

    struct timeval tp;
    gettimeofday(&tp, NULL);

    // Create the json payload that expires 01/01/2017 @ 12:00am (UTC)
    json payload = {{"aud", "jguardian"}, {"iat", tp.tv_sec}, {"exp", tp.tv_sec + 3600}};

    // Let's encode the token to a string
    auto token_jwt = JWT::Encode(signer, payload);

    //***********************************************************************************//

    conn_opts = MQTTAsync_connectOptions_initializer;
    //MQTTAsync_message pubmsg = MQTTAsync_message_initializer;
    MQTTAsync_SSLOptions ssl_opts = MQTTAsync_SSLOptions_initializer;


    int rc;
    rc = MQTTAsync_create(&client, ADDRESS_RT, CLIENTID, MQTTCLIENT_PERSISTENCE_NONE, NULL);
    rc = MQTTAsync_setCallbacks(client, NULL, connlost, messageArrived, NULL);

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
#define FW_VERSION "FW VER 1.0.0 " __DATE__ " " __TIME__


//************************** TIMER ********************************//

class usertimer : public CppTimer {

    void timerEvent() {
        int value = gpio_read(USER_PUSH_BUTTON, OFFSET_USER_PUSH_BUTTON);
        if(value == 1)
        {
            //printf("Button not pressed! \r\n");
        }
        else if(value == 0)
        {
            //printf("Button pressed! \r\n");
        }
        else
        {
            //printf("Button read error! \r\n");
        }

        //fflush(stdout);
    }
};

//************************** MAIN ********************************//


int main(int argc, char* argv[])
{

    printf("********************* START JGUARDIAN 2p0 [%s] ****************************\r\n",DEVICE);


    pLogger = Logger::getInstance();

    gpio_write(RELE4_ALIM_NVR, RELE4_ALIM_NVR_OFFSET, 0);
    gpio_write(RELE1_LUCE_ROSSA, RELE1_LUCE_ROSSA_OFFSET, 0);
    gpio_write(RELE2_LUCE_VERDE, RELE2_LUCE_VERDE_OFFSET, 0);
    gpio_write(RELE3_LUCI_LAMPEGGIANTE, RELE3_LUCI_LAMPEGGIANTE_OFFSET, 0);
    gpio_write(LED_EXT, LED_EXT_OFFSET, 0);
    gpio_write(USER_LED, USER_LED_OFFSET, 0);


    mqtt_connection();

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


    usertimer usertimer_button;
    usertimer_button.startms(500);


    //********************************************************************************//


    std::ostringstream ss;
    ss << endl;
    ss << "\t" << "Start JGuardian 2p0 " << FW_VERSION;
    pLogger->info(ss);

    //******************************MOTOPOMPA************************//

    std::string header_string_MP;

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


    //******************************JOKEY************************//

    std::string header_string_JOKEY;

    curl_JOKEY_GET_RELE_STATUS = curl_easy_init();
    if (curl_JOKEY_GET_RELE_STATUS) {
        curl_easy_setopt(curl_JOKEY_GET_RELE_STATUS, CURLOPT_URL, CURL_GETURI_RELE_JK);
        curl_easy_setopt(curl_JOKEY_GET_RELE_STATUS, CURLOPT_NOPROGRESS, 1L);
        curl_easy_setopt(curl_JOKEY_GET_RELE_STATUS, CURLOPT_MAXREDIRS, 50L);
        curl_easy_setopt(curl_JOKEY_GET_RELE_STATUS, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl_JOKEY_GET_RELE_STATUS, CURLOPT_TIMEOUT_MS, TIMEOUT_RESPONSE_HUB);


        curl_easy_setopt(curl_JOKEY_GET_RELE_STATUS, CURLOPT_WRITEFUNCTION, writeFunction);
        curl_easy_setopt(curl_JOKEY_GET_RELE_STATUS, CURLOPT_WRITEDATA, &response_string_JOKEY);
        curl_easy_setopt(curl_JOKEY_GET_RELE_STATUS, CURLOPT_HEADERDATA, &header_string_JOKEY);
    }

    curl_JOKEY_RESET_GPIO = curl_easy_init();
    if (curl_JOKEY_RESET_GPIO) {
        curl_easy_setopt(curl_JOKEY_RESET_GPIO, CURLOPT_URL, CURL_SETURI_JK);
        curl_easy_setopt(curl_JOKEY_RESET_GPIO, CURLOPT_POSTFIELDS, RESET_GPIO);
    }

    curl_JOKEY_SET_START_ON = curl_easy_init();
    if (curl_JOKEY_SET_START_ON) {
        curl_easy_setopt(curl_JOKEY_SET_START_ON, CURLOPT_URL, CURL_SETURI_JK);
        curl_easy_setopt(curl_JOKEY_SET_START_ON, CURLOPT_POSTFIELDS, SET_RELE1_ON);
    }

    curl_JOKEY_SET_START_OFF = curl_easy_init();
    if (curl_JOKEY_SET_START_OFF) {
        curl_easy_setopt(curl_JOKEY_SET_START_OFF, CURLOPT_URL, CURL_SETURI_JK);
        curl_easy_setopt(curl_JOKEY_SET_START_OFF, CURLOPT_POSTFIELDS, SET_RELE1_OFF);
    }

    curl_JOKEY_SET_INIBIZIONE_ON = curl_easy_init();
    if (curl_JOKEY_SET_INIBIZIONE_ON) {
        curl_easy_setopt(curl_JOKEY_SET_INIBIZIONE_ON, CURLOPT_URL, CURL_SETURI_JK);
        curl_easy_setopt(curl_JOKEY_SET_INIBIZIONE_ON, CURLOPT_POSTFIELDS, SET_RELE2_ON);
    }

    curl_JOKEY_SET_INIBIZIONE_OFF = curl_easy_init();
    if (curl_JOKEY_SET_INIBIZIONE_OFF) {
        curl_easy_setopt(curl_JOKEY_SET_INIBIZIONE_OFF, CURLOPT_URL, CURL_SETURI_JK);
        curl_easy_setopt(curl_JOKEY_SET_INIBIZIONE_OFF, CURLOPT_POSTFIELDS, SET_RELE2_OFF);
    }



    //********************** RESET RELE ***************************//
    send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_RESET_GPIO);
    send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_RESET_GPIO);
    send_curl_request(JOKEY,curl_JOKEY_RESET_GPIO);

    sleep(3);

    //*************************************************************//

    char message_to_send[4000];// = (char*)malloc(sizeof(char) * payload_size);

    //	//****************************************************************//

    while(1)
    {

        //if(pid_vpn > 0)
        //{
            grab_network_interface();
        //}




        send_curl_request(ELETTROPOMPA1_MB,curl_EP1_GET_MODBUS);
        send_curl_request(ELETTROPOMPA1_RELE,curl_EP1_GET_RELE_STATUS);
        send_curl_request(ELETTROPOMPA2_MB,curl_EP2_GET_MODBUS);
        send_curl_request(ELETTROPOMPA2_RELE,curl_EP2_GET_RELE_STATUS);
        send_curl_request(JOKEY,curl_JOKEY_GET_RELE_STATUS);

        //*********************************************************//

        //**************************************************************//
        //*************************** EP1 *******************************//
        //**************************************************************//
        int index_reg = 0;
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
                    tab_reg_ep1_16[index_reg] = std::stoul(var,nullptr,0);
                    index_reg++;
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
        index_reg = 0;
        uint16_t tab_reg_ep2_16[6] = {0};
        int elettropompa2_reg0[16] = {0};
        int elettropompa2_reg1[16] = {0};
        int elettropompa2_reg2 = 0;
        int elettropompa2_reg3 = 0;
        int16_t elettropompa2_reg4 = 0;
        int16_t elettropompa2_reg5_1 = 0;
        int16_t elettropompa2_reg5_2 = 0;

        std::vector<std::string> array_ep2 = split(response_string_modbus_EP2,';');
        if(array_ep2.size() > 1)
        {
            for(std::string var : array_ep2)
            {
                if(!var.empty())
                {
                    tab_reg_ep2_16[index_reg] = std::stoul(var,nullptr,0);
                    index_reg++;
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
        //*************************** JK *******************************//
        //**************************************************************//

        std::vector<std::string> array_jk_rele = split(response_string_JOKEY,',');

        if(array_jk_rele.size() == 6)
        {
            line_rele_start_jk_status = std::stoul(array_jk_rele[0],nullptr,0);
            line_rele_inib_jk_status = std::stoul(array_jk_rele[1],nullptr,0);
        }




        //************************************************************************************//

        printf("\r\n ELETTRO_POMPA1 %s %s\r\n ELETTRO_POMPA2 %s %s\r\n JOKEY %s\r\n",
               response_string_modbus_EP1.c_str(),
               response_string_rele_EP1.c_str(),
               response_string_modbus_EP2.c_str(),
               response_string_rele_EP2.c_str(),
               response_string_JOKEY.c_str()
               );


        int ad_value6_ch0=0;
        int ad_value13_ch0=0;
        int ad_value2_ch1=0;
        int ad_value6_ch1=0;

        read_ADvalue_row_ch0((char*)"in_voltage6_raw",&ad_value6_ch0);
        read_ADvalue_row_ch0((char*)"in_voltage13_raw",&ad_value13_ch0);
        read_ADvalue_row_ch1((char*)"in_voltage2_raw",&ad_value2_ch1);
        read_ADvalue_row_ch1((char*)"in_voltage6_raw",&ad_value6_ch1);


        sensore_pressione_b = (1000  * ad_value13_ch0) / SENSORE_PRESSIONE_A_2_20m;

        sensore_pressione_a = ( 1000 * ad_value2_ch1 ) /SENSORE_PRESSIONE_B_16BAR;


        printf("\r\n ANALOG CHANNEL [%d][%d][%d][%d]\r\n",ad_value13_ch0,ad_value2_ch1,sensore_pressione_a,sensore_pressione_b);

        //        std::ostringstream ss;
        //        ss << "\t" << "MOTO_POMPA MODBUS" << response_string_modbus_MP;
        //        ss << "\t" << "MOTO_POMPA RELE" << response_string_rele_MP << endl;

        //        ss << "\t" << "ELETTRO_POMPA MODBUS" << response_string_modbus_EP;
        //        ss << "\t" << "ELETTRO_POMPA RELE" << response_string_rele_EP << endl;

        //        ss << "\t" << "JOKEY RELE" << response_string_JOKEY << endl;

        //        ss << "\t" << "SPRINKLER1 RELE" << response_string_SPRINKLER1 << endl;

        //        pLogger->info(ss);

        //****************************************************************************************************//

        MQTTAsync_message pubmsg = MQTTAsync_message_initializer;

        gettimeofday(&JGuardian_param_istance.tp, NULL);

        json payload_msg;
        payload_msg["rt"] = true;
        payload_msg["u"] = DEVICE;
        payload_msg["ts"] = JGuardian_param_istance.tp.tv_sec;
        payload_msg["t"] = 30;
        payload_msg["m"] = {


                //************** ELETTROPOMPA1 ***************//

        {{"m", "_1_0_0"}, {"v", elettropompa1_reg0[0]}},
        {{"m", "_1_0_1"}, {"v", elettropompa1_reg0[1]}},
        {{"m", "_1_0_2"}, {"v", elettropompa1_reg0[2]}},
        {{"m", "_1_0_3"}, {"v", elettropompa1_reg0[3]}},
        {{"m", "_1_0_4"}, {"v", elettropompa1_reg0[4]}},
        {{"m", "_1_0_5"}, {"v", elettropompa1_reg0[5]}},
        {{"m", "_1_0_6"}, {"v", elettropompa1_reg0[6]}},
        {{"m", "_1_0_7"}, {"v", elettropompa1_reg0[7]}},
        {{"m", "_1_0_8"}, {"v", elettropompa1_reg0[8]}},
        {{"m", "_1_0_9"}, {"v", elettropompa1_reg0[9]}},
        {{"m", "_1_0_10"}, {"v", elettropompa1_reg0[10]}},
        {{"m", "_1_0_11"}, {"v", elettropompa1_reg0[11]}},
        {{"m", "_1_0_12"}, {"v", elettropompa1_reg0[12]}},
        {{"m", "_1_0_13"}, {"v", elettropompa1_reg0[13]}},
        {{"m", "_1_0_14"}, {"v", elettropompa1_reg0[14]}},
        {{"m", "_1_0_15"}, {"v", elettropompa1_reg0[15]}},

        {{"m", "_1_1_0"}, {"v", elettropompa1_reg1[0]}},
        {{"m", "_1_1_1"}, {"v", elettropompa1_reg1[1]}},
        {{"m", "_1_1_2"}, {"v", elettropompa1_reg1[2]}},
        {{"m", "_1_1_3"}, {"v", elettropompa1_reg1[3]}},
        {{"m", "_1_1_4"}, {"v", elettropompa1_reg1[4]}},
        {{"m", "_1_1_5"}, {"v", elettropompa1_reg1[5]}},
        {{"m", "_1_1_6"}, {"v", elettropompa1_reg1[6]}},
        {{"m", "_1_1_7"}, {"v", elettropompa1_reg1[7]}},
        {{"m", "_1_1_8"}, {"v", elettropompa1_reg1[8]}},
        {{"m", "_1_1_9"}, {"v", elettropompa1_reg1[9]}},
        {{"m", "_1_1_10"}, {"v", elettropompa1_reg1[10]}},
        {{"m", "_1_1_11"}, {"v", elettropompa1_reg1[11]}},
        {{"m", "_1_1_12"}, {"v", elettropompa1_reg1[12]}},
        {{"m", "_1_1_13"}, {"v", elettropompa1_reg1[13]}},
        {{"m", "_1_1_14"}, {"v", elettropompa1_reg1[14]}},
        {{"m", "_1_1_15"}, {"v", elettropompa1_reg1[15]}},

        {{"m", "_1_2"}, {"v", elettropompa1_reg2}},

        {{"m", "_1_3"}, {"v", elettropompa1_reg3}},

        {{"m", "_1_4"}, {"v", elettropompa1_reg4}},

        {{"m", "_1_5_1"}, {"v", elettropompa1_reg5_1}},

        {{"m", "_1_5_2"}, {"v", elettropompa1_reg5_2}},


        //************** ELETTROPOMPA2 ***************//

        {{"m", "_2_0_0"}, {"v", elettropompa2_reg0[0]}},
        {{"m", "_2_0_1"}, {"v", elettropompa2_reg0[1]}},
        {{"m", "_2_0_2"}, {"v", elettropompa2_reg0[2]}},
        {{"m", "_2_0_3"}, {"v", elettropompa2_reg0[3]}},
        {{"m", "_2_0_4"}, {"v", elettropompa2_reg0[4]}},
        {{"m", "_2_0_5"}, {"v", elettropompa2_reg0[5]}},
        {{"m", "_2_0_6"}, {"v", elettropompa2_reg0[6]}},
        {{"m", "_2_0_7"}, {"v", elettropompa2_reg0[7]}},
        {{"m", "_2_0_8"}, {"v", elettropompa2_reg0[8]}},
        {{"m", "_2_0_9"}, {"v", elettropompa2_reg0[9]}},
        {{"m", "_2_0_10"}, {"v", elettropompa2_reg0[10]}},
        {{"m", "_2_0_11"}, {"v", elettropompa2_reg0[11]}},
        {{"m", "_2_0_12"}, {"v", elettropompa2_reg0[12]}},
        {{"m", "_2_0_13"}, {"v", elettropompa2_reg0[13]}},
        {{"m", "_2_0_14"}, {"v", elettropompa2_reg0[14]}},
        {{"m", "_2_0_15"}, {"v", elettropompa2_reg0[15]}},

        {{"m", "_2_1_0"}, {"v", elettropompa2_reg1[0]}},
        {{"m", "_2_1_1"}, {"v", elettropompa2_reg1[1]}},
        {{"m", "_2_1_2"}, {"v", elettropompa2_reg1[2]}},
        {{"m", "_2_1_3"}, {"v", elettropompa2_reg1[3]}},
        {{"m", "_2_1_4"}, {"v", elettropompa2_reg1[4]}},
        {{"m", "_2_1_5"}, {"v", elettropompa2_reg1[5]}},
        {{"m", "_2_1_6"}, {"v", elettropompa2_reg1[6]}},
        {{"m", "_2_1_7"}, {"v", elettropompa2_reg1[7]}},
        {{"m", "_2_1_8"}, {"v", elettropompa2_reg1[8]}},
        {{"m", "_2_1_9"}, {"v", elettropompa2_reg1[9]}},
        {{"m", "_2_1_10"}, {"v", elettropompa2_reg1[10]}},
        {{"m", "_2_1_11"}, {"v", elettropompa2_reg1[11]}},
        {{"m", "_2_1_12"}, {"v", elettropompa2_reg1[12]}},
        {{"m", "_2_1_13"}, {"v", elettropompa2_reg1[13]}},
        {{"m", "_2_1_14"}, {"v", elettropompa2_reg1[14]}},
        {{"m", "_2_1_15"}, {"v", elettropompa2_reg1[15]}},

        {{"m", "_2_2"}, {"v", elettropompa2_reg2}},

        {{"m", "_2_3"}, {"v", elettropompa2_reg3}},

        {{"m", "_2_4"}, {"v", elettropompa2_reg4}},

        {{"m", "_2_5_1"}, {"v", elettropompa2_reg5_1}},

        {{"m", "_2_5_2"}, {"v", elettropompa2_reg5_2}},
        //************************* STATO RELE ********************//

        {{"m", RELE_CAMERA_STATO}, {"v", line_rele_camera_status}},
        {{"m", RELE_LUCI_STATO}, {"v", line_rele_luci_status}},

        {{"m", RELE_START_EP1_STATO}, {"v", line_rele_start_ep1_status}},
        {{"m", RELE_INIB_EP1_STATO}, {"v", line_rele_inib_ep1_status}},
        {{"m", RELE_STOP_EP1_STATO}, {"v", line_rele_stop_ep1_status}},
        {{"m", RELE_RESET_EP1_STATO}, {"v", line_rele_reset_ep1_status}},
        {{"m", RELE_EVAUX_EP1_STATO}, {"v", line_rele_evaux_ep1_status}},

        {{"m", RELE_START_EP2_STATO}, {"v", line_rele_start_ep2_status}},
        {{"m", RELE_INIB_EP2_STATO}, {"v", line_rele_inib_ep2_status}},
        {{"m", RELE_STOP_EP2_STATO}, {"v", line_rele_stop_ep2_status}},
        {{"m", RELE_RESET_EP2_STATO}, {"v", line_rele_reset_ep2_status}},
        {{"m", RELE_EVAUX_EP2_STATO}, {"v", line_rele_evaux_ep2_status}},

        {{"m", RELE_START_JK_STATO}, {"v", line_rele_start_jk_status}},
        {{"m", RELE_INIB_JK_STATO}, {"v", line_rele_inib_jk_status}},


        {{"m", LIVELLO_PRESSIONE1}, {"v", sensore_pressione_a}},
        {{"m", LIVELLO_PRESSIONE2}, {"v", sensore_pressione_b}},


        {{"m", VPN_STATE}, {"v", vpn_state}},

        {{"m", VPN_IP}, {"v", vpn_ip_tunnel}}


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

MQTTAsync_destroy(&client);

return false;

}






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

                std::cout << interface_name << ": IP address = " << ipaddress_human_readable_form << ", netmask = " << netmask_human_readable_form << std::endl;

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



