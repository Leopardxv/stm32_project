#include "app_mpu6050.h" 
#include "stdio.h"
#include "math.h"
#define RAD_TO_DEG 57.295779513f
#define GYRO_WEIGHT 0.8f   // 陀螺仪数据权重
#define DT 0.005f            // 采样时间间隔（对应100Hz采样率）
short a = 0, b = 0, c = 0;
uint16_t sample_count = 0;
//初始化MPU6050
//返回值:0,成功
//    其他,错误代码
uint8_t MPU_Init(void)
{ 
  uint8_t res;
  extern I2C_HandleTypeDef hi2c1;
  HAL_I2C_Init(&hi2c1);
  MPU_Write_Byte(MPU_PWR_MGMT1_REG,0X80);	//复位MPU6050
  MPU_Write_Byte(MPU_PWR_MGMT1_REG,0X00);	//唤醒MPU6050 
  MPU_Set_Gyro_Fsr(3);					//陀螺仪传感器,±2000dps
  MPU_Set_Accel_Fsr(0);					//加速度传感器,±2g
  MPU_Set_Rate(200);						//设置采样率200Hz
  MPU_Write_Byte(MPU_INT_EN_REG,0X00);	//关闭所有中断
  MPU_Write_Byte(MPU_USER_CTRL_REG,0X00);	//I2C主模式关闭
  MPU_Write_Byte(MPU_FIFO_EN_REG,0X00);	//关闭FIFO
  MPU_Write_Byte(MPU_INTBP_CFG_REG,0X80);	//INT引脚低电平有效
  res=MPU_Read_Byte(MPU_DEVICE_ID_REG);
//	printf("\r\nMPU6050:0x%2x\r\n",res);
  if(res==MPU_ADDR)//器件ID正确
  {
    MPU_Write_Byte(MPU_PWR_MGMT1_REG,0X01);	//设置CLKSEL,PLL X轴为参考
    MPU_Write_Byte(MPU_PWR_MGMT2_REG,0X00);	//加速度与陀螺仪都工作
    MPU_Set_Rate(200);						//设置采样率为200Hz
  }else 
		return 1;
  return 0;
}
//设置MPU6050陀螺仪传感器满量程范围
//fsr:0,±250dps;1,±500dps;2,±1000dps;3,±2000dps
//返回值:0,设置成功
//    其他,设置失败 
uint8_t MPU_Set_Gyro_Fsr(uint8_t fsr)
{
	return MPU_Write_Byte(MPU_GYRO_CFG_REG,fsr<<3);//设置陀螺仪满量程范围  
}
//设置MPU6050加速度传感器满量程范围
//fsr:0,±2g;1,±4g;2,±8g;3,±16g
//返回值:0,设置成功
//    其他,设置失败 
uint8_t MPU_Set_Accel_Fsr(uint8_t fsr)
{
	return MPU_Write_Byte(MPU_ACCEL_CFG_REG,fsr<<3);//设置加速度传感器满量程范围  
}
//设置MPU6050的数字低通滤波器
//lpf:数字低通滤波频率(Hz)
//返回值:0,设置成功
//    其他,设置失败 
uint8_t MPU_Set_LPF(uint16_t lpf)
{
	uint8_t data=0;
	if(lpf>=188)data=1;
	else if(lpf>=98)data=2;
	else if(lpf>=42)data=3;
	else if(lpf>=20)data=4;
	else if(lpf>=10)data=5;
	else data=6; 
	return MPU_Write_Byte(MPU_CFG_REG,data);//设置数字低通滤波器  
}
//设置MPU6050的采样率(假定Fs=1KHz)
//rate:4~1000(Hz)
//返回值:0,设置成功
//    其他,设置失败 
uint8_t MPU_Set_Rate(uint16_t rate)
{
	uint8_t data;
	if(rate>1000)rate=1000;
	if(rate<4)rate=4;
	data=1000/rate-1;
	data=MPU_Write_Byte(MPU_SAMPLE_RATE_REG,data);	//设置数字低通滤波器
 	return MPU_Set_LPF(rate/2);	//自动设置LPF为采样率的一半
}

//得到陀螺仪值(原始值)
//gx,gy,gz:陀螺仪x,y,z轴的修正读数(带符号)
//返回值:0,成功
//    其他,错误代码
uint8_t MPU_Get_Gyroscope(short *gx,short *gy,short *gz)
{
    uint8_t buf[6],res;  
	res=MPU_Read_Len(MPU_GYRO_XOUTH_REG,6,buf);
	if(res==0)
	{
		*gx=(((uint16_t)buf[0]<<8)|buf[1])+a;  
		*gy=(((uint16_t)buf[2]<<8)|buf[3])+b;  
		*gz=(((uint16_t)buf[4]<<8)|buf[5])+c;
		
	} 	
    return res;
}
//一次读取6数据，减少i2C通讯次数
uint8_t MPU_Get_Motion_Data(short *ax, short *ay, short *az, short *gx, short *gy, short *gz) {
    uint8_t buf[14], res;  
    res = MPU_Read_Len(MPU_ACCEL_XOUTH_REG, 14, buf);
    if(res == 0) {
        *ax = ((int16_t)buf[0] << 8) | buf[1];
        *ay = ((int16_t)buf[2] << 8) | buf[3];
        *az = ((int16_t)buf[4] << 8) | buf[5];
        // 跳过温度数据buf[6], buf[7]
        *gx = ((int16_t)buf[8] << 8) | buf[9];
        *gy = ((int16_t)buf[10] << 8) | buf[11];
        *gz = ((int16_t)buf[12] << 8) | buf[13];
    }
    return res;
}
//void MPU_Gyroscope_Fix(int *gx, int *gy, int *gz)
//{
//    short lx, ly, lz;
//    MPU_Get_Gyroscope(&lx, &ly, &lz);
//    *gx = (int)lx;
//    *gy = (int)ly;
//    *gz = (int)lz;
//}

//得到加速度值(原始值)
//gx,gy,gz:陀螺仪x,y,z轴的读数(带符号)
//返回值:0,成功
//    其他,错误代码
uint8_t MPU_Get_Accelerometer(short *ax,short *ay,short *az)
{
    uint8_t buf[6],res;  
	res=MPU_Read_Len(MPU_ACCEL_XOUTH_REG,6,buf);
	if(res==0)
	{
		*ax=(((uint16_t)buf[0]<<8)|buf[1]);  
		*ay=(((uint16_t)buf[2]<<8)|buf[3]);  
		*az=(((uint16_t)buf[4]<<8)|buf[5])-1600;
	} 	
    return res;;
}


//IIC连续写
uint8_t MPU_Write_Len(uint8_t reg,uint8_t len,uint8_t *buf)
{
  extern I2C_HandleTypeDef hi2c1;
  HAL_StatusTypeDef status;
  status = HAL_I2C_Mem_Write(&hi2c1, MPU_WRITE, reg, I2C_MEMADD_SIZE_8BIT, buf, len, 0xfff);
//  HAL_Delay(100);
  return (status == HAL_OK) ? 0 : 1;
  
}
//IIC连续读
//addr:器件地址
//reg:要读取的寄存器地址
//len:要读取的长度
//buf:读取到的数据存储区
//返回值:0,正常
//    其他,错误代码
uint8_t MPU_Read_Len(uint8_t reg,uint8_t len,uint8_t *buf)
{ 
  extern I2C_HandleTypeDef hi2c1;
	HAL_StatusTypeDef status;
  status = HAL_I2C_Mem_Read(&hi2c1, MPU_READ, reg, I2C_MEMADD_SIZE_8BIT, buf, len, 0xfff); // 超时10ms
//	HAL_Delay(100);

  return (status == HAL_OK) ? 0 : 1;
}
//IIC写一个字节 
//reg:寄存器地址
//data:数据
//返回值:0,正常
//    其他,错误代码
uint8_t MPU_Write_Byte(uint8_t reg,uint8_t data) 				 
{ 
  extern I2C_HandleTypeDef hi2c1;
  unsigned char W_Data=0;

  W_Data = data;
  HAL_I2C_Mem_Write(&hi2c1, MPU_WRITE, reg, I2C_MEMADD_SIZE_8BIT, &W_Data, 1, 1);
  HAL_Delay(1);
//  
  return 0;
}
//IIC读一个字节 
//reg:寄存器地址 
//返回值:读到的数据
uint8_t MPU_Read_Byte(uint8_t reg)
{
  extern I2C_HandleTypeDef hi2c1;
  unsigned char R_Data=0;
  
  HAL_I2C_Mem_Read(&hi2c1, MPU_READ, reg, I2C_MEMADD_SIZE_8BIT, &R_Data, 1, 1);
  HAL_Delay(1);
  
  return R_Data;		
}



typedef struct {
    float pitch;    // 俯仰角
    float roll;     // 横滚角
    float yaw;      // 偏航角（需要磁力计才能准确计算）
} EulerAngles;

// 姿态解算函数声明
static void complementary_filter(float ax, float ay, float az, 
                                float gx, float gy, float gz,
                                float* pitch, float* roll);

// 实现函数
void MPU_Get_Euler_Angles(float* pitch, float* roll, float* yaw)
{
    static float _pitch = 0.0f, _roll = 0.0f;
    short ax_raw, ay_raw, az_raw;
    short gx_raw, gy_raw, gz_raw;
    
    // 安全检查
//    if(pitch == NULL || roll == NULL || yaw == NULL) return;

    // 获取原始数据
    MPU_Get_Accelerometer(&ax_raw, &ay_raw, &az_raw);
    MPU_Get_Gyroscope(&gx_raw, &gy_raw, &gz_raw);

    // 单位转换
    float ax = ax_raw / 16384.0f;  // ±2g量程
    float ay = ay_raw / 16384.0f;
    float az = az_raw / 16384.0f;
    float gx = gx_raw / 16.4f;     // ±2000dps量程
    float gy = gy_raw / 16.4f;
    float gz = gz_raw / 16.4f;

    // 姿态解算
    complementary_filter(ax, ay, az, gx, gy, gz, &_pitch, &_roll);

    // 直接赋值给参数变量
    *pitch = _pitch;
    *roll  = _roll;
    *yaw   = 0.0f;  // 需要磁力计才能获得有效偏航角
}

// 快速平方根近似
float fast_sqrt(float x) {
    union { float f; uint32_t i; } conv = { .f = x };
    conv.i = 0x5f3759df - (conv.i >> 1);
    conv.f *= 1.5f - (x * 0.5f * conv.f * conv.f);
    return 1.0f / conv.f;
}

// 快速atan2近似（返回角度值）
float fast_atan2(float y, float x) {
    float absx = fabs(x);
    float absy = fabs(y);
    float a = fmin(absx, absy) / fmax(absx, absy);
    float s = a * a;
    float r = ((-0.0464964749f * s + 0.15931422f) * s - 0.327622764f) * s * a + a;
    if (absy > absx) r = 1.57079637f - r;
    if (x < 0) r = 3.14159274f - r;
    if (y < 0) r = -r;
    return r * RAD_TO_DEG;
}

void MPU_Get_Euler_Angles_deep(float* pitch, float* roll) {
    static float _pitch = 0.0f, _roll = 0.0f;
    short ax, ay, az, gx, gy, gz;
    
    MPU_Get_Motion_Data(&ax, &ay, &az, &gx, &gy, &gz);
    gx += a; // 应用校准偏移

    // 加速度计处理（仅使用必要分量）
    const float acc_scale = 1.0f / 16384.0f;
    float ayf = ay * acc_scale;
    float axf = -ax * acc_scale; // 根据传感器方向调整符号

    // 快速倾角计算
    float acc_roll = fast_atan2(axf, fast_sqrt(ayf*ayf + 1.0f)); // 假设az≈1g
    float acc_pitch = fast_atan2(ayf, fast_sqrt(axf*axf + 1.0f));

    // 陀螺仪处理（关注X轴）
    const float gyro_scale = 1.0f / 16.4f;
    _roll += gx * gyro_scale * DT;
    _pitch += gy * gyro_scale * DT;

    // 互补滤波
    _roll = _roll * GYRO_WEIGHT + acc_roll * (1 - GYRO_WEIGHT);
    _pitch = _pitch * GYRO_WEIGHT + acc_pitch * (1 - GYRO_WEIGHT);

    *roll = _roll;
    *pitch = _pitch;
}


// 互补滤波实现
static void complementary_filter(float ax, float ay, float az,
                                float gx, float gy, float gz,
                                float* pitch, float* roll)
{
    // 加速度计姿态计算
    float acc_pitch = atan2f(ay, sqrtf(ax*ax + az*az)) * RAD_TO_DEG;
    float acc_roll  = atan2f(-ax, sqrtf(ay*ay + az*az)) * RAD_TO_DEG;
    
    // 陀螺仪积分
    *pitch += (gy * DT); 
    *roll  += (gx * DT);
    
    // 互补滤波融合
    *pitch = GYRO_WEIGHT * (*pitch) + (1 - GYRO_WEIGHT) * acc_pitch;
    *roll  = GYRO_WEIGHT * (*roll)   + (1 - GYRO_WEIGHT) * acc_roll;
}

void MPU_Calibrate_Gyro() {
    const uint16_t NUM_SAMPLES = 50; // ��������
    const short THRESHOLD = 10;       // ������ֵ
    short samples[NUM_SAMPLES][3];
    
    a = b = c = 0; // ����ƫ���Ի�ȡԭʼ����

    while (1) {
        short gx, gy, gz;
        if (MPU_Get_Gyroscope(&gx, &gy, &gz) == 0) 
			{
			samples[sample_count][0] = gx;
            samples[sample_count][1] = gy;
            samples[sample_count][2] = gz;
            sample_count++;

            if (sample_count >= NUM_SAMPLES) {
                // ���������Сֵ
                short min_x = samples[0][0], max_x = samples[0][0];
                short min_y = samples[0][1], max_y = samples[0][1];
                short min_z = samples[0][2], max_z = samples[0][2];
                for (int i = 1; i < NUM_SAMPLES; i++) {
                    if (samples[i][0] < min_x) min_x = samples[i][0];
                    if (samples[i][0] > max_x) max_x = samples[i][0];
                    if (samples[i][1] < min_y) min_y = samples[i][1];
                    if (samples[i][1] > max_y) max_y = samples[i][1];
                    if (samples[i][2] < min_z) min_z = samples[i][2];
                    if (samples[i][2] > max_z) max_z = samples[i][2];
                }

                // �ж��ȶ���
                if ((max_x - min_x) <= THRESHOLD &&
                    (max_y - min_y) <= THRESHOLD &&
                    (max_z - min_z) <= THRESHOLD) {
                    break; // �����ȶ����˳�ѭ��
                } else {
                    sample_count = 0; // ���²���
                }
            }
        }
        HAL_Delay(5); // ���ݴ����������ʵ���
    }

    // �������ƽ��ֵ������ƫ����
    int32_t sum_x = 0, sum_y = 0, sum_z = 0;
    for (int i = 0; i < NUM_SAMPLES; i++) {
        sum_x += samples[i][0];
        sum_y += samples[i][1];
        sum_z += samples[i][2];
    }
    a = -sum_x / NUM_SAMPLES;
    b = -sum_y / NUM_SAMPLES;
    c = -sum_z / NUM_SAMPLES;
}


