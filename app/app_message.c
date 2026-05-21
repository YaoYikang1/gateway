#include "app/app_message.h"
#include <string.h>
#include "thirdparty/log.c/log.h"
#include "thirdparty/cJSON/cJSON.h"
#include <stdlib.h>


// 将二进制转换成字符串，调用者需要负责释放str
static char *bin2str(const unsigned char *binary, int len)
{
    char *binary_str = malloc(len * 2 + 1);
    if(!binary_str)
    {
        log_warn("malloc failed");
        return NULL;
    }

    for(int i = 0; i < len; i++)
    {
        sprintf(binary_str + i * 2, "%02x", binary[i]);
    }
    binary_str[len * 2] = '\0';
    return binary_str;
}


// 将字符串转换成二进制，返回实际转换的长度
static int str2bin(const char *bin_str, unsigned char *binary, int len)
{
    int str_len;

    // 1. 空指针检查
    if (binary == NULL || bin_str == NULL) {
        log_warn("null pointer");
        return -1;
    }

    str_len = strlen(bin_str);

    // 2. 长度必须是偶数（两个字符一个字节）
    if (str_len % 2 != 0) {
        log_warn("hex string length invalid");
        return -1;
    }

    int bin_len = str_len / 2;

    // 3. 输出缓冲区是否足够
    if (len < bin_len) {
        log_warn("buffer too small");
        return -1;
    }

    // 4. 逐字节转换
    for (int i = 0; i < bin_len; i++) {
        // 读取 2 个十六进制字符 → 1 个字节
        if (sscanf(bin_str + i*2, "%02hhx", &binary[i]) != 1) {
            log_warn("invalid hex char");
            return -1;
        }
    }

    // 5. 返回二进制长度
    return bin_len;
}


// 第一个字节为连接类型，第二个字节为为设备id长度，第三个字节为数据长度，第四个字节开始为数据
int app_message_initByBinary(Message *message, void *binary, int len)
{
    // 初始化message
    memset(message, 0, sizeof(Message));
    // 读取类型和长度
    memcpy(&message->connection_type, binary, 1);
    memcpy(&message->id_len, binary + 1, 1);
    memcpy(&message->data_len, binary + 2, 1);
    
    if(len != message->id_len + message->data_len + 3)
    {
        log_warn("message is not valid");
        return -1;
    }

    message->payload = malloc(message->id_len + message->data_len);

    if(!message->payload)
    {
        log_warn("malloc failed");
        return -1;
    }

    memcpy(message->payload, binary + 3, message->id_len + message->data_len);

    return 0;
}


int app_message_initByJson(Message *message, char *json_str, int len)
{
    // 使用cJSON解析字符串
    cJSON *json_object = cJSON_ParseWithLength(json_str, len);

    // 首先读取ConnectionType
    cJSON *connection_type = cJSON_GetObjectItem(json_object, "connection_type");
    message->connection_type = connection_type->valueint;

    // 读取设备id长度和data长度
    cJSON *id = cJSON_GetObjectItem(json_object, "id");
    if(strlen(id->valuestring) % 2 != 0)
    {
        log_warn("id length is not valid");
        return -1;
    }
    message->id_len = strlen(id->valuestring) / 2;

    cJSON *data = cJSON_GetObjectItem(json_object, "data");
    if(strlen(data->valuestring) % 2 != 0)
    {
        log_warn("data length is not valid");
        return -1;
    }
    message->data_len = strlen(data->valuestring) / 2;

    // 申请message的payload的内存
    message->payload = malloc(message->id_len + message->data_len);

    if(!message->payload)
    {
        log_warn("malloc failed");
        return -1;
    }

    if(str2bin(id->valuestring, message->payload, message->id_len) < 0)
    {
        log_warn("Convertion failed");
        free(message->payload);
        return -1;
    }
    if(str2bin(data->valuestring, message->payload + message->id_len, message->data_len) < 0)
    {
        log_warn("Convertion failed");
        free(message->payload);
        return -1;
    }
    cJSON_Delete(json_object);
    return 0;
}


int app_message_saveBinary(Message *message, void *binary, int len)
{
    // 将来保持二进制需要的长度为 3个字节数据和设备id长度 + 数据长度
    int total_len = message->id_len + message->data_len + 3;
    if(len < total_len)
    {
        log_warn("Buffer not enough for message");
        return -1;
    }

    memcpy(binary, &message->connection_type, 1);
    memcpy(binary + 1, &message->id_len, 1);
    memcpy(binary + 2, &message->data_len, 1);
    memcpy(binary + 3, message->payload, message->id_len + message->data_len);


    return total_len;
}



int app_message_saveJson(Message *message, char *json_str, int len)
{
    // 首先生成Json Object
    cJSON *json_object = cJSON_CreateObject();

    cJSON_AddNumberToObject(json_object, "connection_type", message->connection_type);

    cJSON_AddStringToObject(json_object, "id", bin2str(message->payload, message->id_len));
    cJSON_AddStringToObject(json_object, "data", bin2str(message->payload + message->id_len, message->data_len));

    char *json_string = cJSON_PrintUnformatted(json_object);
    if(len < (int)(strlen(json_string) + 1))
    {
        log_warn("Buffer not enough for message");
        return -1;
    }
    strcpy(json_str, json_string);

    cJSON_free(json_string);
    cJSON_Delete(json_object);
    return 0;
}


void app_message_free(Message *message)
{
    if(message->payload)
    {
        free(message->payload);
        message->payload = NULL;
    }
}


