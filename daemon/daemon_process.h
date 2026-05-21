#ifndef __DAEMON_PROCESS_H__
#define __DAEMON_PROCESS_H__

#include <sys/types.h>

#define PROGARM_NAME "/gateway"

typedef struct SubProcessStruct {
    pid_t pid;
    char *name;
    char **args;
} SubProcess;


int daemon_process_init(SubProcess *subprocess, const char *name);


int daemon_process_start(SubProcess *subprocess);


int daemon_process_stop(SubProcess *subprocess);


#endif

