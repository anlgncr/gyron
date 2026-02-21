#ifndef UART_CMD
#define UART_CMD

#include "stdio.h"
#include "string.h"
#include "pid_speed.h"
#include "led.h"
#include "uart_ring.h"
#include "stdbool.h"
#include "usbd_cdc_if.h"
#include "motors.h"
#include "pid_balance.h"

void UART_CMD_Process();

#endif
