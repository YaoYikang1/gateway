#ifndef __APP_BUFFER_H__
#define __APP_BUFFER_H__ 

#include <pthread.h>


typedef struct BufferStruct
{
    void *ptr;  // 缓存区指针
    int size;   // 缓存区总长度
    int start;  // 缓存区起始位置
    int len;    // 数据长度
    pthread_mutex_t lock;   // buff锁
} Buffer;


/**
 * @brief 初始化缓存区
 * 
 * @param buffer 缓存区指针
 * @param size 缓存区总长度
 * @return int 0 成功 -1 失败
 */
int app_buffer_init(Buffer *buffer, int size);


/**
 * @brief 读取缓存区数据
 * @param buffer 缓存区对象指针
 * @param buf 缓存区数据指针
 * @param len 缓存区数据长度
 * @return int 读取成功返回读取的长度 -1 读取失败
 */
int app_buffer_read(Buffer *buffer, void *buf, int len);


/**
 * @brief 写入缓存区数据
 * @param buffer 缓存区对象指针
 * @param buf 缓存区数据指针
 * @param len 缓存区数据长度
 * @return int 0 成功 -1 失败
 */
int app_buffer_write(Buffer *buffer, void *buf, int len);


/**
 * @brief 关闭缓存区
 * @param buffer 缓存区对象指针
 */
void app_buffer_close(Buffer *buffer);



#endif


