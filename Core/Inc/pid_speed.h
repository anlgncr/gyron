#ifndef PID_SPEED_H
#define PID_SPEED_H
#include <stdint.h>
#include "stdbool.h"
#include "encoder.h"
#include "motors.h"

#define MIN_PWM 50
#define MAX_SPEED 1000
#define DT_S 0.025f // 25 ms

typedef struct {
    float kp;
    float ki;
    float kd;

    float prev_error;
    float integral;
    float target_rpm;
    float current_rpm;

    float power;
    bool stalled;
    MotorId motorId;
    uint8_t stall_counter;

} PID_Speed_t;

typedef struct{
	PID_Speed_t A;
	PID_Speed_t B;
} PID_Speeds_t;

void PID_Speed_Init();
void PID_Speed_Update();
void PID_Speed_SetP(MotorId id, float p);
void PID_Speed_SetI(MotorId id, float i);
void PID_Speed_SetI(MotorId id, float d);
void PID_Speed_SetTargetRPM(MotorId id, float rpm);
void PID_Speed_Debug(void);
void PID_Speed_Set(PID_Speed_t* p);

#endif
