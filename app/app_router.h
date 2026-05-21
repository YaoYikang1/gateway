#ifndef __APP_ROUTER_H__
#define __APP_ROUTER_H__ 

#include "app_device.h"

int app_router_init(void);


int app_router_regsiterDevice(Device *device);


void app_router_close(void);



#endif

