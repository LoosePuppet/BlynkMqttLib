#include "blynkmqtt.h"
#include <mosquitto.h>
#include <stdlib.h>

typedef void (* conn_callback)(struct blynk_mqtt *, void *obj, int);
typedef void (* dc_callback)(struct blynk_mqtt *, void *, int);
typedef void (* msg_callback)(struct blynk_mqtt *, void *, const struct blynk_msg *);

int blynk_init(struct blynk_mqtt *blynk)
{
    //blynk = (struct blynk_mqtt *)malloc(sizeof(struct blynk_mqtt));
    mosquitto_lib_init();
    blynk->mosq = mosquitto_new(NULL, true, 0);

    if(blynk->mosq)
        return 0;
    
    return 1;
}

conn_callback conn;
dc_callback dc;
msg_callback messages;

void conn_cb(struct mosquitto *mosq, void *obj, int rc)
{
    struct blynk_mqtt *blynk = (struct blynk_mqtt *)malloc(sizeof(struct blynk_mqtt));
    blynk->mosq = mosq;
    conn(blynk, obj, rc);
    free(blynk);
}

int blynk_conn_cb_set(struct blynk_mqtt *blynk, void (* connect)(struct blynk_mqtt *, void *, int))
{
    conn = connect;
    struct mosquitto *mosq = blynk->mosq;
    mosquitto_connect_callback_set(mosq, conn_cb);
    return 0;
}

void dc_cb(struct mosquitto *mosq, void *obj, int rc)
{
    struct blynk_mqtt *blynk = (struct blynk_mqtt *)malloc(sizeof(struct blynk_mqtt));
    blynk->mosq = mosq;
    dc(blynk, obj, rc);
    free(blynk);
}

int blynk_dc_cb_set(struct blynk_mqtt *blynk, void (* disconn)(struct blynk_mqtt *, void *, int))
{
    dc = disconn;
    mosquitto_disconnect_callback_set(blynk->mosq, dc_cb);
    return 0;
}

void msg_cb(struct mosquitto *mosq, void *obj, const struct mosquitto_message *msg)
{
    struct blynk_mqtt *blynk = (struct blynk_mqtt *)malloc(sizeof(struct blynk_mqtt));
    blynk->mosq = mosq;

    struct blynk_msg *message = (struct blynk_msg *)malloc(sizeof(struct blynk_msg));
    message->mid = msg->mid;
    message->topic = msg->topic;
    message->payload = msg->payload;
    message->payloadlen = msg->payloadlen;
    message->qos = msg->qos;
    message->retain = msg->retain;

    messages(blynk, obj, message);
    free(message);
    free(blynk);
}

int blynk_msg_cb_set(struct blynk_mqtt *blynk, void (* message)(struct blynk_mqtt *, void *,const struct blynk_msg *))
{
    messages = message;
    mosquitto_message_callback_set(blynk->mosq, msg_cb);
    return 0;
}

int blynk_connect(struct blynk_mqtt *blynk, char *auth_token)
{
    mosquitto_username_pw_set(blynk->mosq, "device", auth_token);
    int ret = mosquitto_connect_async(blynk->mosq, "blynk.cloud", 1883, 45);
    if(ret == 0){
        mosquitto_loop_start(blynk->mosq);
    }
    return ret;
}

int blynk_send(struct blynk_mqtt *blynk, const char *topic, int payloadlen, const void *payload)
{
    int ret = mosquitto_publish(blynk->mosq, NULL, topic, payloadlen, payload, 0, false);
    return ret;
}

int blynk_cleanup(struct blynk_mqtt *blynk)
{
    mosquitto_disconnect(blynk->mosq);
    mosquitto_loop_stop(blynk->mosq, false);
    mosquitto_destroy(blynk->mosq);
    mosquitto_lib_cleanup();
    return 0;
}