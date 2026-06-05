#ifndef __PID_H
#define __PID_H

typedef struct
{
	float Target;
	float Actual;
	float Actual1;
	float Out;
	
	float Kp;
	float Ki;
	float Kd;
	
	float error0;
	float error1;
	float errorInt;
	float ErrorIntMax;
	float ErrorIntMin;
	
	float Offset;
	float OutMax;
	float OutMin;
}PID_t;

void PID_Update(PID_t* p);
void PID_Init(PID_t* p);


#endif

