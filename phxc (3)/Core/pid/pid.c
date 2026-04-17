#include "pid.h"
#include "app_mpu6050.h"
#include "main.h"

float pitch,roll,yaw;
short gyrox,gyroy,gyroz;
short aacx,aacy,aacz;
float Vertical_kp=200,Vertical_kd=5;
float Velocity_kp=0,Velocity_ki=0;
float turn_kp,turn_kd;
uint8_t stop;

int Vertical_out,Velocity_out,Turn_out,Target_Speed,Target_turn,MOTO1,MOTO2;
float Med_Angle=(-3.5);//平衡时角度偏移量
int PWM_out;
extern float MEM_ZA_COUNT,MEM_YA_COUNT;
//直立环PD(kp:0-1000,kd:0-10)
//输入：期望角度，真实角度，角速度
int Vertical(float Med,float Angle,float gyro_Y)
{
int temp;
	temp=Vertical_kp*(Angle-Med)+Vertical_kd*gyro_Y;
	return temp;
}

//速度环PI(kd=0-0.2)
//输入：期望速度，左速度，右速度
int Velocity(int Target,int encoder_l,int encoder_r)
{   Velocity_ki=Velocity_kp/200;
	static int ErrLowOut_last,Encoder_S;
	static float a=0.7;
int Err,ErrLowOut,temp;
	//计算偏差值
	Err=(encoder_l+encoder_r)-Target;
    //低通滤波
	ErrLowOut=(1-a)*Err+a*ErrLowOut_last;
	ErrLowOut_last=ErrLowOut;
	//积分
	Encoder_S+=ErrLowOut;
	//积分限幅
	Encoder_S=Encoder_S>20000?20000:(Encoder_S<(-20000)?(-20000):Encoder_S);
	if(stop==1)Encoder_S=0,stop=0;
    //速度环计算
	temp=Velocity_kp*ErrLowOut+Velocity_ki*Encoder_S;
	return temp;
}  

//转向环Kp
//输入：角速度，角度值
int Turn(float gyro_Z,int Target_turn)
{
int temp;
	temp=turn_kp*Target_turn+turn_kd*gyro_Z;
	return temp;
}

void Limit(int *motoA,int*motoB)
{
if(*motoA>8300)*motoA=8300;
if(*motoA<-8300)*motoA=-8300;
if(*motoB>8300)*motoB=8300;
if(*motoB<-8300)*motoB=-8300;
}



int tag=1;

void Control(void)//每10MS调用
{
	
MPU_Get_Euler_Angles(&pitch,&roll,&yaw);
MPU_Get_Gyroscope(&gyrox,&gyroy,&gyroz);
MPU_Get_Accelerometer(&aacx,&aacy,&aacz);
	
	
	
	
	//将数据传入，计算值
	Velocity_out=Velocity(Target_Speed,MEM_ZA_COUNT,MEM_YA_COUNT);
	Vertical_out=Vertical(Velocity_out+Med_Angle,1.2*roll,gyrox);
	Turn_out=Turn(gyroz,Target_turn);
	PWM_out=Vertical_out;
//	int PWM_LINE;
//	if(PWM_out>=0)
//	{
//	PWM_LINE=400+0.2*PWM_out;
//	}
//	if(PWM_out<0)
//	{
//	PWM_LINE=-400+0.2*PWM_out;
//	}
		
		if(tag)
		{
			PWM_out=1200;
			tag=0;
		}
		else
		{
			PWM_out=-1200;
			tag=1;
		}

	
	
	MOTO1=(int)(PWM_out-Turn_out);
	MOTO2=(int)(PWM_out+Turn_out);
	
	if(((int)roll<=50)&&((int)roll>=-50))
	{
//		if((MOTO1>0)&&(MOTO2>0))
//		{
//		MOTO1=MOTO1+400;
//		MOTO2=MOTO2+400;
//		}
//		if((MOTO1<0)&&(MOTO2<0))
//		{
//		MOTO1=MOTO1-400;
//		MOTO2=MOTO2-400;
//		}
	Limit(&MOTO1,&MOTO2);
	moto_load(MOTO1,MOTO2);
	}
	else
	{
	moto_load(0,0);
	}
//	moto_load(8000,8000);
}









