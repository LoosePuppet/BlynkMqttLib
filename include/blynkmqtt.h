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

int blynk_init(struct blynk_mqtt *blynk);
int blynk_conn_cb_set(struct blynk_mqtt *blynk, void (* connect)(struct blynk_mqtt *, void *, int));
int blynk_dc_cb_set(struct blynk_mqtt *blynk, void (* disconn)(struct blynk_mqtt *, void *, int));
int blynk_msg_cb_set(struct blynk_mqtt *blynk, void (* message)(struct blynk_mqtt *, void *, const struct blynk_msg *));
int blynk_connect(struct blynk_mqtt *blynk, char *auth_token);
int blynk_send(struct blynk_mqtt *blynk, const char *topic, int payloadlen, const void *payload);
int blynk_cleanup(struct blynk_mqtt *blynk);

#endif