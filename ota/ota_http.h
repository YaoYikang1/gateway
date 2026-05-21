#ifndef __OTA_HTTP_H__
#define __OTA_HTTP_H__

#define VERSION_URL "https://raw.githubusercontent.com/junxiaosong/ESP8266-OTA/master/version.txt"
#define FIRMWARE_URL "https://raw.githubusercontent.com/junxiaosong/ESP8266-OTA/master/firmware.bin"

typedef struct VersionStruct
{
    int major;
    int minor;
    int patch;
} Version;


/**
 * @brief 使用curl库获取版本信息
 * 
 * @param version 版本结构体
 * @return int 0 成功 -1 失败
 */
int ota_http_getVersion(Version *version);


/**
 * @brief 使用curl库获取固件信息，并使用openssl库进行hash认证
 * 
 * @param file 要保存的文件名
 * @return int 0 成功 -1 失败
 */
int ota_http_getFirmware(char *file);


#endif
