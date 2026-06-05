#include "PID.h"

void PID_Init(PID_t* p)
{
	p->Target = 0;
	p->Actual = 0;
	p->Actual1 = 0;
	p->Offset = 0;
	p->Out = 0;
	p->error0 = 0;
	p->error1 = 0;
	p->errorInt = 0;
}

void PID_Update(PID_t* p)
{
	p->error1 = p->error0;
	p->error0 = p->Target - p->Actual;
	if(p->Ki != 0)
	{
		p->errorInt += p->error0;
		if(p->errorInt > p->ErrorIntMax){p->errorInt = p->ErrorIntMax;}
		else if(p->errorInt < p->ErrorIntMin){p->errorInt = p->ErrorIntMin;}
	}
	else
	{
		p->errorInt = 0;
	}
	
	p->Out = p->Kp* p->error0 + p->Ki * p->errorInt - p->Kd*(p->Actual - p-> Actual1);//+ p->Kd * (p->error0 - p->error1);
	if(p->Out >0){p->Out += p->Offset;}
	else if(p->Out < 0){p->Out -= p->Offset;}
	
	if(p->Out >= p->OutMax){p->Out = p->OutMax;}
	if(p->Out <= p->OutMin){p->Out = p->OutMin;}
	p->Actual1 = p->Actual;
}
