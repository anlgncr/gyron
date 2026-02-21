#ifndef BUTTON_H
#define BUTTON_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

enum ButtonId {
    A = 0,
    B = 1,
	C = 2
};


// Forward declaration
typedef struct Button Button;

// Fonksiyon pointer tipi
typedef void (*ButtonCallback)(Button*);

struct Button {
    GPIO_TypeDef* port;
    uint16_t pin;

    uint8_t up;
    uint8_t down;
    uint8_t pushed;
    uint8_t released;
    uint8_t preLongPressed;
    uint8_t longPressed;
    uint8_t lp; // long press

    uint32_t upSeenAt;
    uint32_t downSeenAt;
    uint32_t longPressedTime;

    ButtonCallback onDown;
    ButtonCallback onUp;
    ButtonCallback onLong;
};

void BUTTON_Init();
void BUTTON_Update();

extern Button buttons[1];

#endif
