#include <reg52.h>
#include <intrins.h>

typedef unsigned char u8;
typedef unsigned int u16;

// EEPROM 引脚
sbit SDA = P2^0; 
sbit SCL = P2^1;

// --- I2C 总线基础操作 ---

void I2C_Delay() {
    _nop_(); _nop_(); _nop_(); _nop_();
}

void I2C_Start() {
    SDA = 1;
    SCL = 1;
    I2C_Delay();
    SDA = 0; 
    I2C_Delay();
    SCL = 0;
}

void I2C_Stop() {
    SDA = 0;
    SCL = 1;
    I2C_Delay();
    SDA = 1;
    I2C_Delay();
}

// 接收应答：读取一位数据，判断从机是否应答
void I2C_SendByte(u8 dat) {
    u8 i;
    for (i = 0; i < 8; i++) {
        SDA = dat >> 7;
        dat <<= 1;
        SCL = 1;
        I2C_Delay();
        SCL = 0;
        I2C_Delay();
    }
    // 等待从机应答信号 (ACK)
    SDA = 1;
    SCL = 1;
    I2C_Delay();
    SCL = 0;
}

// 读完一个字节后发送非应答 (NACK)，告诉从机停止发送
void I2C_SendNack() {
    SDA = 1;
    SCL = 1;
    I2C_Delay();
    SCL = 0;
}

u8 I2C_ReadByte() {
    u8 i, dat = 0;
    SDA = 1; // 释放数据线
    for (i = 0; i < 8; i++) {
        SCL = 1;
        I2C_Delay();
        dat <<= 1;
        if (SDA) dat |= 1;
        SCL = 0;
        I2C_Delay();
    }
    return dat;
}

// --- AT24C02 读写函数 ---

void At24c02_Write(u8 addr, u8 dat) {
    I2C_Start();
    I2C_SendByte(0xA0); // 写命令
    I2C_SendByte(addr); // 存储地址
    I2C_SendByte(dat);  // 写入数据
    I2C_Stop();
    // 关键：EEPROM 写周期延时
    { u16 i = 10000; while(i--); } 
}

u8 At24c02_Read(u8 addr) {
    u8 dat;
    I2C_Start();
    I2C_SendByte(0xA0); 
    I2C_SendByte(addr);
    I2C_Start();        
    I2C_SendByte(0xA1); // 读命令
    dat = I2C_ReadByte();
    I2C_SendNack();     // 读取完毕发送 NACK
    I2C_Stop();
    return dat;
}

// --- 串口通信函数 ---

// ：针对 11.0592MHz 晶振设置 9600 波特率
void Uart_Init() {
    TMOD &= 0x0F;
    TMOD |= 0x20; // 定时器1，模式2
    TH1 = 0xFD;   // 11.0592MHz -> 9600 bps
    TL1 = 0xFD;
    TR1 = 1;      
    SM0 = 0;
    SM1 = 1;      // 模式1
    REN = 1;      // 允许接收
    EA = 1;       // 开总中断
    ES = 1;       // 开串口中断
}

void Uart_SendByte(u8 dat) {
    SBUF = dat;
    while (!TI);
    TI = 0;
}

void Uart_SendString(char *str) {
    while (*str) {
        Uart_SendByte(*str++);
    }
}

// --- 主逻辑 ---

u8 recv_data;
bit has_new_data = 0;

void main() {
    u8 old_val;

    Uart_Init();
    
    // 给系统启动留一点稳定时间
    { u16 i = 20000; while(i--); }

    // 1. 开机读取上一次保存的数据
    old_val = At24c02_Read(0x00);
    
    // 2. 将数据发送回电脑 (如果波特率匹配，这里会显示正常文字)
    Uart_SendString("\r\nSystem Init OK!\r\n");
    Uart_SendString("Value in EEPROM: ");
    Uart_SendByte(old_val); // 显示字符本身
    Uart_SendString("\r\n");

    while (1) {
        if (has_new_data) {
            has_new_data = 0;
            // 3. 收到新数据，存入 EEPROM
            At24c02_Write(0x00, recv_data);
            Uart_SendString("Success! Save: ");
            Uart_SendByte(recv_data);
            Uart_SendString("\r\n");
        }
    }
}

// 串口中断
void Uart_Isr() interrupt 4 {
    if (RI) {
        RI = 0;
        recv_data = SBUF;
        has_new_data = 1;
    }
}