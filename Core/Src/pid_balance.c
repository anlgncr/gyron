/*
 * pid_balance.c
 *
 *  Created on: Feb 7, 2026
 *      Author: Anıl
 */
#include "pid_balance.h"

PID_Balance_t pid = {};

void PID_Balance_Init(){
	pid.kp = 10;
	pid.kd = 0;
	pid.ki = 1;
}

void PID_Balance_Update(){
	float currentAngle = IMU_GetAngle().pitch;
	float error = pid.targetAngle - currentAngle;

	float integralError = error * DT_S;
	pid.integral += integralError;

	if(pid.integral < -50){
		pid.integral = -50;
	}
	else if(pid.integral > 50){
		pid.integral = 50;
	}

	float derivative = (error - pid.prevError) / DT_S;
	float output = 	pid.kp * error + pid.ki * pid.integral + pid.kd * derivative;

	pid.prevError = error;

	if (output > MAX_RPM){
		output = MAX_RPM;
		pid.integral -= integralError;
	}
	else if(output < -MAX_SPEED){
		output = -MAX_SPEED;
		pid.integral -= integralError;
	}

	if(abs(currentAngle) > 40){
		output = 0;
		pid.prevError = 0;
		pid.integral = 0;
	}

	PID_Speed_SetTargetRPM(MOTOR_A, output);
	PID_Speed_SetTargetRPM(MOTOR_B, output);
}

void PID_Balance_SetP(float p){
	pid.kp = p;
}

void PID_Balance_SetI(float i){
	pid.ki = i;
}

void PID_Balance_SetD(float d){
	pid.kd = d;
}



