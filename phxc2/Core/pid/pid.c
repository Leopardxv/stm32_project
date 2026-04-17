#include "pid.h"
#include "mpu6050.h"
#include "main.h"
#include "math.h"
#include "IIC.h"
#include "inv_mpu.h"
#include "inv_mpu_dmp_motion_driver.h"
float pitch,roll,yaw;
short gyrox,gyroy,gyroz;
short aacx,aacy,aacz;
float Vertical_kp=800,Vertical_kd=3;
float Velocity_kp=0.15,Velocity_ki=0;
float turn_kp=10,turn_kd=0.6;
uint8_t stop;
int t=100;
int tt=0;
uint8_t Left=0;
uint8_t Right=0;
int Err,Err_LowOut,temp;
int Vertical_out,Velocity_out,Turn_out,Target_Speed,Target_turn=0,MOTO1,MOTO2;
float Med_Angle=(0);//平衡时角度偏移量
int PWM_out;
extern int MEM_ZA_COUNT,MEM_YA_COUNT;
extern float kt;
#define SPEED_Z 150

//直立环PD(kp:0-1000,kd:0-10)
//输入：期望角度，真实角度，角速度
int Vertical(float Med,float Angle,float gyro_Y)
{
int temp;
	temp=Vertical_kp*(Angle-Med)+Vertical_kd*gyro_Y;
	return temp;
}

//速度环PI(ki=0-0.2)
//输入：期望速度，左速度，右速度
int Velocity(int Target,int encoder_L,int encoder_R)
{   Velocity_ki=Velocity_kp/200;
	static int Err_LowOut_last,Encoder_S;
	static float a=0.7;
	//1¡¢¼ÆËãÆ«²îÖµ
	Err=(encoder_L+encoder_R)-Target;
	//2¡¢µÍÍ¨ÂË²¨
	Err_LowOut=(1-a)*Err+a*Err_LowOut_last;
	Err_LowOut_last=Err_LowOut;
	//3¡¢»ý·Ö
	Encoder_S+=Err_LowOut;
	//4¡¢»ý·ÖÏÞ·ù(-20000~20000)
	Encoder_S=Encoder_S>20000?20000:(Encoder_S<(-20000)?(-20000):Encoder_S);
	if(stop==1)Encoder_S=0,stop=0;
	//5¡¢ËÙ¶È»·¼ÆËã
	temp=Velocity_kp*Err_LowOut+Velocity_ki*Encoder_S;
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
if(*motoA>7100)*motoA=7100;
if(*motoA<-7100)*motoA=-7100;
if(*motoB>7100)*motoB=7100;
if(*motoB<-7100)*motoB=-7100;
}

void Control(void)//每10MS调用
{
    mpu_dmp_get_data(&pitch,&roll,&yaw,&gyrox,&gyroy,&gyroz,&aacx,&aacy,&aacz);
//	MPU_Get_Gyroscope();
//	MPU_Get_Accelerometer();
	//将数据传入，计算值
	//if((Left==0)&&(Right==0))Target_turn=0;
	if(Left==1) {Target_turn-=30; Left = 0;}	//×ó×ª
	if(Right==1) {Target_turn+=30; Right = 0;}	//ÓÒ×ª
	Target_turn=Target_turn>SPEED_Z?SPEED_Z:(Target_turn<-SPEED_Z?(-SPEED_Z):Target_turn);//ÏÞ·ù( (20*100) * 100   )
	
	/*×ªÏòÔ¼Êø*/
	if((Left==0)&&(Right==0))turn_kd=0.6;//ÈôÎÞ×óÓÒ×ªÏòÖ¸Áî£¬Ôò¿ªÆô×ªÏòÔ¼Êø
	else if((Left==1)||(Right==1))turn_kd=0;//Èô×óÓÒ×ªÏòÖ¸Áî½ÓÊÕµ½£¬ÔòÈ¥µô×ªÏòÔ¼Êø
	Velocity_out=Velocity(Target_Speed,MEM_ZA_COUNT,MEM_YA_COUNT);
	Vertical_out=Vertical(Velocity_out+Med_Angle,pitch,gyroy);
	Turn_out=Turn(gyroz,kt*Target_turn);
	PWM_out=Vertical_out;
	int PWM_LINE;
	if(PWM_out>=0)
	{
	PWM_LINE=t+0.3*PWM_out;
	}
	if(PWM_out<0)
		{
	PWM_LINE=-1*t+0.3*PWM_out;
	}
//	if(roll>=10)
//	{
//	PWM_LINE=PWM_LINE+tt;
//	}
//	if(roll<-10)
//		{
//	PWM_LINE=PWM_LINE-tt;
//	}

	MOTO1=(int)(PWM_LINE-Turn_out);
	MOTO2=(int)(PWM_LINE+Turn_out);
	
	if(((int)pitch<=60)&&((int)pitch>=-60))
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




//void Control(void)//每10MS调用
//{
//    mpu_dmp_get_data(&pitch,&roll,&yaw,&gyrox,&gyroy,&gyroz,&aacx,&aacy,&aacz);

//    if(Left==1){Target_turn-=30;Left=0;}	//左转
//    if(Right==1){Target_turn+=30;Right=0;}	//右转
//    Target_turn=Target_turn>SPEED_Z?SPEED_Z:(Target_turn<-SPEED_Z?(-SPEED_Z):Target_turn);//限幅

//    if(Target_Speed == 0) { // 仅要求转向
//        Turn_out=Turn(gyroz,kt*Target_turn);
//        MOTO1 = -Turn_out;
//        MOTO2 = Turn_out;
//    } else {
//        /*转向约束*/
//        if((Left==0)&&(Right==0))turn_kd=0.6;//若无左右转向指令，则开启转向约束
//        else if((Left==1)||(Right==1))turn_kd=0;//若左右转向指令接收到，则去掉转向约束
//        Velocity_out=Velocity(Target_Speed,MEM_ZA_COUNT,MEM_YA_COUNT);
//        Vertical_out=Vertical(Velocity_out+Med_Angle,pitch,gyroy);
//        Turn_out=Turn(gyroz,kt*Target_turn);
//        PWM_out=Vertical_out;
//        int PWM_LINE;
//        if(PWM_out>=0)
//        {
//            PWM_LINE=t+0.3*PWM_out;
//        }
//        if(PWM_out<0)
//        {
//            PWM_LINE=-1*t+0.3*PWM_out;
//        }
//        MOTO1=(int)(PWM_LINE-Turn_out);
//        MOTO2=(int)(PWM_LINE+Turn_out);
//    }

//    if(((int)pitch<=60)&&((int)pitch>=-60))
//    {
//        Limit(&MOTO1,&MOTO2);
//        moto_load(MOTO1,MOTO2);
//    }
//    else
//    {
//        moto_load(0,0);
//    }
//}









