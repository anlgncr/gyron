#include "button.h"
#define BUTTON_COUNT 0

Button buttons[1];


void BUTTON_Init()
{
    /*buttons[0].port = GPIOA;
    buttons[0].pin = GPIO_PIN_0;

    for(uint8_t i=0; i<BUTTON_COUNT; i++)
    {
        buttons[i].up = 1;
        buttons[i].preLongPressed = 1;
        buttons[i].longPressedTime = 500;
    }*/
}

void BUTTON_Update()
{
    uint32_t now = HAL_GetTick();

    for(uint8_t i=0; i<BUTTON_COUNT; i++){
        Button* b = &buttons[i];
        uint8_t state = HAL_GPIO_ReadPin(b->port, b->pin);

        if(!state){
            b->downSeenAt = now;

            if(b->up && (now - b->upSeenAt > 20)){
                b->up = 0;
                b->down = 1;
                b->pushed = 1;

                if(b->onDown) b->onDown(b);
            }
        }
        else{
            b->upSeenAt = now;

            if(b->down && (now - b->downSeenAt > 20)){
                b->up = 1;
                b->down = 0;

                b->preLongPressed = 1;

                if(!b->lp){
                	b->released = 1;
                	if(b->onUp) b->onUp(b);
                }else{
                	b->lp = 0;
                }

            }
        }

        if(b->preLongPressed && (now - b->upSeenAt > b->longPressedTime)){
            b->preLongPressed = 0;
            b->longPressed = 1;

            b->lp = 1;
            if(b->onLong) b->onLong(b);
        }
    }
}
