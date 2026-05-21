#include "app/app_runer.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "daemon/daemon_runner.h"
#include "ota/ota_runner.h"


static void print_usage()
{
    printf("Usage: gateway app|daemon|ota\n");
}


int main(int argc, char const *argv[])
{
    if(argc <= 1)
    {
        // 参数不足
        print_usage();
        exit(EXIT_FAILURE);
    }

    if(strcmp(argv[1], "app") == 0)
    {
        // 运行app
        app_runer_run();
    }
    else if(strcmp(argv[1], "daemon") == 0)
    {
        // 运行守护进程
        daemon_runner_run();
    }
    else if(strcmp(argv[1], "ota") == 0)
    {
        ota_runner_run();
    }
    else
    {
        // 参数错误
        print_usage();
    }

    return 0;
}

