#ifndef __APP_MQTT_H__
#define __APP_MQTT_H__


/**
 * @brief mqtt初始化
 *
 * @return int 0:成功
 */
int app_mqtt_init(void);


/**
 * @brief 注册接收消息的回调函数
 *
 * @param recv_callback
 */
void app_mqtt_registerRecvCallback(int (*callback)(char *, int));


/**
 * @brief 发送消息
 *
 * @param json_str
 * @param len
 */
int app_mqtt_send(char *json_str, int len);


/**
 * @brief 关闭mqtt
 *
 */
void app_mqtt_close(void);




#endif

