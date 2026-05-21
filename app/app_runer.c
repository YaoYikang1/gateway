#include "app_runer.h"
#include "app_task.h"
#include "app_device.h"
#include "app_serical.h"
#include "app_bluetooth.h"
#include "app_router.h"
#include <signal.h>
#include <assert.h>


static SerialDevice device;

static void app_runer_stop(int signo)
{   
    assert(signo == SIGINT || signo == SIGTERM);
    app_router_close();
    app_task_close();
}

int app_runer_run(void)
{
    // 注册信号处理
    signal(SIGINT, app_runer_stop);
    signal(SIGTERM, app_runer_stop);

    // 初始化线程池
    app_task_init(5);

    // 初始化设备
    app_device_init(&device, "/dev/tty1");
    app_bluetooth_setConnectionType(&device);
    
    // 初始化消息路由
    app_router_init();

    // 注册设备
    app_router_regsiterDevice((Device *)&device);

    // 等待线程池关闭
    app_task_wait();

    return 0;
}


