#include "app_buffer.h"
#include "app_mqtt.h"
#include <MQTTClient.h>
#include <assert.h>
#include <stdlib.h>
#include "thirdparty/log.c/log.h"

#define MQTT_SERVER "tcp://test.mosquitto.org:1883"
#define CLIENT_ID "yy-fa0c-44b7-9458-854dbd6c00d5"
#define PULL_TOPIC "test/pull"
#define PUSH_TOPIC "test/push"


static MQTTClient client;
static MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
static int (*recv_callback)(char *, int);
static MQTTClient_deliveryToken token;


/**
 * @brief MQTT连接断开回调函数
 *
 * @param context
 * @param cause
 */
void app_mqtt_connectionLost(void *context, char *cause)
{
    assert(context == NULL);
    log_fatal("MQTT connection lost, cause:%s\n", cause);
    exit(EXIT_FAILURE);
}


int app_mqtt_messageArrived(void *context, char *topicName, int topicLen, MQTTClient_message *message)
{
    assert(context == NULL);
    log_trace("Message arrived\n\ttopic: %.*s\n\tpayload: %.*s", topicLen, topicName, (int)message->payloadlen, (char *)message->payload);

    // 调用回调函数写入缓存
    int result = recv_callback((char *)message->payload, message->payloadlen);
    return result == 0 ? 1 : 0;
}


void app_mqtt_deliveryComplete(void *context, MQTTClient_deliveryToken dt)
{
    assert(context == NULL);
    log_trace("MQTT message delivered, token:%d\n", dt);
}


int app_mqtt_init(void)
{
    int rc;
    rc = MQTTClient_create(&client, MQTT_SERVER, CLIENT_ID, MQTTCLIENT_PERSISTENCE_NONE, NULL);
    if(rc != MQTTCLIENT_SUCCESS)
    {
        log_error("MQTTClient_create failed, rc%d\n", rc);
        goto EXIT;
    }

    // 设置回调函数
    rc = MQTTClient_setCallbacks(client, NULL, app_mqtt_connectionLost, app_mqtt_messageArrived, app_mqtt_deliveryComplete);
    if(rc != MQTTCLIENT_SUCCESS)
    {
        log_error("MQTTClient_setCallbacks failed, rc%d\n", rc);
        goto DESTROY_EXIT;    
    }

    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;

    rc = MQTTClient_connect(client, &conn_opts);
    if(rc != MQTTCLIENT_SUCCESS)
    {
        log_error("MQTTClient_connect failed, rc%d\n", rc);
        goto DESTROY_EXIT;
    }

    // 订阅话题
    rc = MQTTClient_subscribe(client, PULL_TOPIC, 0);
    if(rc != MQTTCLIENT_SUCCESS)
    {
        log_error("MQTTClient_subscribe failed, rc%d\n", rc);
        goto DISCONNECT_EXIT;
    }

    log_info("MQTTClient initialize success\n");
    return 0;

DISCONNECT_EXIT:
    MQTTClient_disconnect(client, 1000);
DESTROY_EXIT:
    MQTTClient_destroy(&client);
EXIT:
    return -1;
}


void app_mqtt_registerRecvCallback(int (*callback)(char *, int))
{
    recv_callback = callback;
}


int app_mqtt_send(char *json_str, int len)
{
    MQTTClient_message message = MQTTClient_message_initializer;
    message.payload = json_str;
    message.payloadlen = len;
    message.qos = 0;
    message.retained = 0;
    int rc = MQTTClient_publishMessage(client, PUSH_TOPIC, &message, &token);
    if(rc == MQTTCLIENT_SUCCESS)
    {
        log_trace("MQTTClient_publishMessage success");
        return 0;
    }
    else
    {
        log_error("MQTTClient_publishMessage failed, rc%d\n", rc);
        return -1;
    }
}


void app_mqtt_close(void)
{
    log_info("MQTTClient close\n");
    MQTTClient_disconnect(client, 1000);
    MQTTClient_destroy(&client);
}

