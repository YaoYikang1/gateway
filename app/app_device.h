#ifndef __APP_DEVICE_H_
#define __APP_DEVICE_H_
#include "app_buffer.h"
#include "app_task.h"
#include "app_message.h"
#include <sys/types.h>


struct VTable;

typedef struct DeviceStruct 
{
    struct VTable *vptr;            // 虚函数表
    char *filename;                 // 设备文件名
    int fd;                         // 设备文件描述符
    pthread_t background_thread;    // 设备同步线程
    ConnectionType connection_type; // 连接类型
    Buffer *recv_buff;              // 接收缓存区
    Buffer *send_buff;              // 发送缓存区
    int is_running;                 // 设备运行状态
}Device;


struct VTable
{
    void *(*background_task)(void *);   // 后台线程函数
    Task recv_task;                     // 接收线程函数
    Task send_task;                     // 发送线程函数
    int (*post_read)(Device *device, void *ptr, int *len);  // 读后处理函数
    int (*pre_write)(Device *device, void *ptr, int *len);  // 写前处理函数
    int (*recv_callback)(void *ptr, int len);
};


int app_device_init(Device *device, char *filename);


/**
 * @brief 启动设备后台线程
 * 
 * @param device 设备指针
 * @return int 
 */
int app_device_start(Device *device);


/**
 * @brief 将二进制格式的数据写到设备发送缓冲区
 * 
 * @param device 设备指针
 * @param ptr 数据指针
 * @param len 数据长度
 * @return int 
 */
int app_device_write(Device *device, void *ptr, int len);


// 这里需要一个注册回调函数的方法

void app_device_registerRecvCallback(Device *device, int (*recv_callback)(void *ptr, int len));


/**
 * @brief 停止设备后台线程
 * 
 * @param device 设备指针
 */
void app_device_stop(Device *device);


void app_device_close(Device *device);


#endif

