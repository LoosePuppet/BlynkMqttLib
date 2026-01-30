#ifndef _BLYNK_MQTT
#define _BLYNK_MQTT

#include <mosquitto.h>

struct blynk_mqtt {
    struct mosquitto *mosq;
};

struct blynk_msg {
	int mid;
	char *topic;
	void *payload;
	int payloadlen;
	int qos;
	bool retain;
};

int blynk_init();
int blynk_conn_cb_set();
int blynk_dc_cb_set();
int blynk_msg_cb_set();
int blynk_connect();
int blynk_send();
int blynk_cleanup();

#endif