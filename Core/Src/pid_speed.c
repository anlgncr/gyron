#include "pid_speed.h"
#include "led.h"

static PID_Speeds_t pid;

void PID_Speed_Init()
{
	pid.A.kp = 10;
	pid.A.ki = 40;
	//pid.A.kd = 0.01f;
	//pid.A.prev_error = 0.0f;
	pid.A.integral   = 0.0f;
	pid.A.motorId = MOTOR_A;
	pid.A.stalled = false;

	pid.B.kp = 10;
	pid.B.ki = 40;
	//pid.B.kd = 0.01f;
	//pid.B.prev_error = 0.0f;
	pid.B.integral   = 0.0f;
	pid.B.motorId = MOTOR_B;
	pid.B.stalled = false;
}

void PID_Speed_SetP(MotorId id, float p){
	if(id == MOTOR_A)
		pid.A.kp = p;
	else
		pid.B.kp = p;
}

void PID_Speed_SetI(MotorId id, float i){
	if(id == MOTOR_A)
		pid.A.ki = i;
	else
		pid.B.ki = i;
}

void PID_Speed_SetD(MotorId id, float d){
	if(id == MOTOR_A)
		pid.A.kd = d;
	else
		pid.B.kd = d;
}

void PID_Speed_SetTargetRPM(MotorId id, float rpm){
	if(id == MOTOR_A)
		pid.A.target_rpm = rpm;
	else
		pid.B.target_rpm = rpm;
}

void PID_Speed_Update(){
	PID_Speed_Set(&pid.A);
	PID_Speed_Set(&pid.B);
}

void PID_Speed_Set(PID_Speed_t* p){
	p->current_rpm = ENCODER_GetOutputRPM(p->motorId);
	float error = p->target_rpm - p->current_rpm;

	float integral_error = error * DT_S;
	p->integral += integral_error;

	if(p->integral < -50){
		p->integral = -50;
	}
	else if(p->integral > 50){
		p->integral = 50;
	}

	//float derivative = (error - p->prev_error) / DT_S;

	float output = 	p->kp * error +
					p->ki * p->integral;
					//p->kd * derivative;

	//p->prev_error = error;

	if (output > MAX_SPEED){
		output = MAX_SPEED;
		p->integral -= integral_error;
	}
	else if(output < -MAX_SPEED){
		output = -MAX_SPEED;
		p->integral -= integral_error;
	}

	p->power = output;

	if(p->power > 900 && p->current_rpm < 10 ){
		p->stall_counter++;
	}else{
		p->stall_counter = 0;
	}

	if(p->stall_counter > 40 && !p->stalled){
		LED_AnimateOnce(BUZZER, BLINK);
		p->stalled = true;
	}

	if(p->stalled){
		output = 0;
		//p->prev_error = 0.0f;
		p->integral   = 0.0f;
	}

	MOTOR_SetSpeed(p->motorId, output);
}

void PID_Speed_Debug(void){
    char msg[128];

    int32_t integral = (int32_t)(pid.A.integral * pid.A.ki + 0.5f);
    //int32_t _pwm = (int32_t)(pwm + 0.5f);
    int32_t trpm = (int32_t)(pid.A.target_rpm + 0.5f);
    int32_t rpm = (int32_t)(pid.A.current_rpm + 0.5f);
    int32_t power =  (int32_t)(pid.A.power + 0.5f);

    sprintf(msg, "RPM: %ld P:%ld HEDEF: %ld INTEGRAL: %ld\r\n",rpm, power, trpm, integral);

    CDC_Transmit_FS((uint8_t*)msg, strlen(msg));
}
