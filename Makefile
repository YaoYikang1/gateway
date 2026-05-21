CC := $(CROSS_COMPILE)gcc



CFLAGS += -Wall -Wextra
CFLAGS += -I/home/y/gateway
ifdef CROSS_COMPILE
CFLAGS += --sysroot=/home/y/gateway/linux_tar/sysroot


endif
LDFLAGS += -lpaho-mqtt3c
LDFLAGS += -pthread
LDFLAGS += -lrt
LDFLAGS += -lcurl -lcrypto

SRCS += $(shell find app -type f -name "*.c")
SRCS += $(shell find daemon -type f -name "*.c")
SRCS += $(shell find ota -type f -name "*.c")
SRCS += $(shell find thirdparty -type f -name "*.c")


OBJS += $(SRCS:.c=.o)

TARGET = gateway

all: $(TARGET)

$(TARGET): $(OBJS) main.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	$(RM) $(OBJS) main.o $(TARGET)


cross:
	$(MAKE) CROSS_COMPILE=/home/y/gateway/linux_tar/toolchain/bin/arm-linux-gnueabihf-


test_buffer: $(OBJS) test/test_buffer.o
	-@$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	-@./$@
	-@$(RM) $@ $^


test_mqtt: $(OBJS) test/test_mqtt.o
	-@$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	-@./$@
	-@$(RM) $@ $^


test_message: $(OBJS) test/test_message.o
	-@$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	-@./$@
	-@$(RM) $@ $^


test_task: $(OBJS) test/test_task.o
	-@$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	-@./$@
	-@$(RM) $@ $^


