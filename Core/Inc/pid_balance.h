/*
 * pid_balance.h
 *
 *  Created on: Feb 7, 2026
 *      Author: Anıl
 */

#ifndef INC_PID_BALANCE_H_
#define INC_PID_BALANCE_H_

#define DT_S 0.025f // 25 ms
#define MAX_RPM 300

#include "imu.h"
#include "pid_speed.h"

typedef struct {
    float kp;
    float ki;
    float kd;

    float prevError;
    float integral;
    float targetAngle;

} PID_Balance_t;

void PID_Balance_Init();
void PID_Balance_Update();


#endif /* INC_PID_BALANCE_H_ */
