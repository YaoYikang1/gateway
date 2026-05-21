#include "app/app_message.h"
#include "thirdparty/log.c/log.h"
#include "assert.h"
#include <string.h>


int main() 
{
    unsigned char data[] = {0x01, 0x02, 0x04, 0x00, 0x01, 0xEA, 0xAC, 0x22, 0x88};
    char json_str[1024];
    unsigned char result[9];
    Message message;

    app_message_initByBinary(&message, data, sizeof(data));
    app_message_saveJson(&message, json_str, sizeof(json_str));

    log_info("json_str: %s", json_str);

    Message message2;
    app_message_initByJson(&message2, json_str, sizeof(json_str));
    app_message_saveBinary(&message2, result, sizeof(result));

    assert(memcmp(data, result, sizeof(data)) == 0);

    app_message_free(&message);
    app_message_free(&message2);

    return 0;
}

