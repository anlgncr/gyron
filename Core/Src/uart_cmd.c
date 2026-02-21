#include "uart_cmd.h"

static char rxBuffer[50];
static uint8_t bufferIndex = 0;

void UART_CMD_Process(){

	if (UART_Available())
	{
		uint8_t c = UART_Read();

		if (c == '\n'){
			rxBuffer[bufferIndex] = '\0';
			//CDC_Transmit_FS((uint8_t*)rxBuffer, strlen(rxBuffer));

			if(strcmp((char*)rxBuffer, "SAVE") == 0){
				LED_AnimateOnce(BLUE, BLINK);
			}
			else{
				int val = 0;
				char cmd = 0;

				uint8_t result = sscanf(rxBuffer, "%c:%d", &cmd, &val);

				if(result == 2){
					if(cmd == 'S'){
						PID_Speed_SetTargetRPM(MOTOR_A, (float)val);
						PID_Speed_SetTargetRPM(MOTOR_B, (float)val);
						//MOTOR_SetSpeed(MOTOR_A, val);
					}
					else if(cmd == 'P'){
						PID_Balance_SetP((float)val);
					}
					else if(cmd == 'D'){
						PID_Balance_SetD((float)val/1000);
					}
					else if(cmd == 'M'){
						PID_Balance_SetI((float)val);
					}
				}
			}

			bufferIndex = 0;
		}
		else if(bufferIndex < sizeof(rxBuffer)-1){
                rxBuffer[bufferIndex++] = c;
        }
	}
}
