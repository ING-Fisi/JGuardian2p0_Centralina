#include <iostream>
#include "../MAINBOARD/JGuardian.h"

using namespace std;


#define DEVICE "obiasti_1"

#define ADDRESS_RT  "mqtt://mqtt.geiantincendio.it:1883"
#define CLIENTID    "projects/jguardian/locations/europe-west1/registries/j-guardian-v1/devices/Device-obiasti_1"
#define TOPIC_RT    "/application/jguardian/devices/Device-obiasti_1/events"
#define TOPIC_SUB   "/application/jguardian/devices/Device-obiasti_1/commands/#"
#define QOS         1
#define TIMEOUT    200000L



MQTTAsync client;
MQTTAsync_connectOptions conn_opts;

#include "jwt/jwt_all.h"
using json = nlohmann::json;
volatile MQTTAsync_token deliveredtoken;



bool mqtt_connection(void);


int messageArrived(void *context, char *topicName, int topicLen, MQTTAsync_message *message) {
    printf("Message arrived\n");

    char *messagePayload = (char*)malloc(message->payloadlen + 1);
    strncpy(messagePayload, (char*)message->payload, message->payloadlen);
    printf("message: %s\n", messagePayload);

    messagePayload[message->payloadlen] = '\0';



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

    sleep(5);

    mqtt_connection();

}
void onDisconnect(void* context, MQTTAsync_successData* response)
{
    printf("Successful disconnection\r\n");
}
void onSend(void* context, MQTTAsync_successData* response)
{


}
void onConnectFailure(void* context, MQTTAsync_failureData* response)
{
    printf("CLIENT Connect failed, rc %d %s\r\n", response ? response->code : 0,response->message);

    sleep(5);

    mqtt_connection();

}

void onConnect(void* context, MQTTAsync_successData* response)
{
    printf("Successful connection CLIENT\n");


    MQTTAsync_responseOptions opts = MQTTAsync_responseOptions_initializer;
    int rc;

    printf("Subscribing to topic %s\nfor client %s using QoS%d\n\n", TOPIC_SUB, CLIENTID, QOS);
    opts.onSuccess = NULL;
    opts.onFailure = NULL;
    opts.context = client;
    if ((rc = MQTTAsync_subscribe(client, TOPIC_SUB, QOS, &opts)) != MQTTASYNC_SUCCESS)
    {
        printf("Failed to start subscribe, return code %d\r\n", rc);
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

    printf("TIMESTAMP <%ld.%06ld>\r\n",tp.tv_sec,tp.tv_usec);

    printf("JWT [%s]\r\n",token_jwt.c_str());

    //***********************************************************************************//

    conn_opts = MQTTAsync_connectOptions_initializer;
    //MQTTAsync_message pubmsg = MQTTAsync_message_initializer;
    MQTTAsync_SSLOptions ssl_opts = MQTTAsync_SSLOptions_initializer;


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

        return false;
    }

    return true ;

}







int main()
{

    printf("********************* START JGUARDIAN 2p0 [%s] ****************************\r\n",DEVICE);

    mqtt_connection();

    char message_to_send[1000];
    struct timeval tp;


    while(1)
    {

        try {



            MQTTAsync_message pubmsg = MQTTAsync_message_initializer;

            gettimeofday(&tp, NULL);

            json payload_msg;
            payload_msg["rt"] = true;
            payload_msg["u"] = DEVICE;
            payload_msg["ts"] = tp.tv_sec;
            payload_msg["t"] = 30;
            payload_msg["m"] = {};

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

            if(MQTTAsync_isConnected(client) == 1)
            {
                int rc;
                MQTTAsync_responseOptions opts = MQTTAsync_responseOptions_initializer;
                opts.onSuccess = onSend;
                opts.context = client;

                if ((rc = MQTTAsync_sendMessage(client, TOPIC_RT, &pubmsg, &opts)) != MQTTASYNC_SUCCESS)
                {
                    printf("Failed to start sendMessage, return code %d\n", rc);
                }

                sleep(1);//0.5s
            }
            else if(MQTTAsync_isConnected(client) == 0)
            {

            }

        }

        catch (const std::exception& e) // caught by reference to base
        {
            std::cout << " a standard exception was caught, with message: '"
                      << e.what() << "'\n";
        }

    }

    return 0;
}
