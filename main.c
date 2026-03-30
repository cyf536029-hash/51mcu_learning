#include <REGX52.H>

// 蜂鸣器端口定义
sbit Buzzer = P2^5;

// 心跳灯端口定义 (用来证明多任务正在并行工作！)
sbit Heartbeat_LED = P2^0; 

// 播放速度
#define SPEED 600 

//音符与索引对应表，P：休止符，L：低音，M：中音，H：高音，下划线：升半音符号#
#define P	0
#define L1	1
#define L1_	2
#define L2	3
#define L2_	4
#define L3	5
#define L4	6
#define L4_	7
#define L5	8
#define L5_	9
#define L6	10
#define L6_	11
#define L7	12
#define M1	13
#define M1_	14
#define M2	15
#define M2_	16
#define M3	17
#define M4	18
#define M4_	19
#define M5	20
#define M5_	21
#define M6	22
#define M6_	23
#define M7	24
#define H1	25
#define H1_	26
#define H2	27
#define H2_	28
#define H3	29
#define H4	30
#define H4_	31
#define H5	32
#define H5_	33
#define H6	34
#define H6_	35
#define H7	36

//索引与频率对照表
unsigned int FreqTable[]={
	0,
	63628,63731,63835,63928,64021,64103,64185,64260,64331,64400,64463,64528,
	64580,64633,64684,64732,64777,64820,64860,64898,64934,64968,65000,65030,
	65058,65085,65110,65134,65157,65178,65198,65217,65235,65252,65268,65283,
};

//乐谱：《红豆》(方大同 R&B版 2/4拍)
//时值说明(精度升级)：12代表一拍，6代表半拍(八分音符)，3代表1/4拍(十六分音符)，4代表三连音
unsigned char code Music[]={
	
	// --- 前奏起音 ---
	P, 12, P, 12, P, 12, L5, 6, L6, 6,       // 0 0 0 5 6 (还没)

	// --- A段 (主歌 R&B切分节奏) ---
	M2, 6, M1, 3, M2, 3, M2, 3, M1, 9,       // 2 1 2 2 1. (好好的感受)
	M2, 12, L5, 6, L6, 6,                    // 2 - 5 6 (伴奏延音...雪花)
	M2, 6, M1, 3, M2, 3, M2, 3, M3, 9,       // 2 1 2 2 3. (绽放的气候)
	M2, 12, L5, 6, L6, 6,                    // 2 - 5 6 (伴奏延音...我们)

	M2, 6, M1, 3, M1, 3, M1, 3, L6, 9,       // 2 1 1 1 6. (一起颤抖会)
	M2, 6, M3, 3, M2, 3, M2, 3, M1, 9,       // 2 3 2 2 1. (更明白)
	M2, 6, M1, 3, M1, 3, M1, 3, L6, 9,       // 2 1 1 1 6. (什么是温柔)
	L5, 12, L5, 6, L6, 6,                    // 5 - 5 6 (还没)

	M2, 6, M1, 3, M2, 3, M2, 3, M1, 9,       // 2 1 2 2 1. (跟你牵着手)
	M2, 12, L5, 6, L6, 6,                    // 2 - 5 6 (走过)
	M2, 6, M1, 3, M2, 3, M2, 3, M3, 9,       // 2 1 2 2 3. (荒芜的沙丘)
	M2, 12, L5, 6, L6, 6,                    // 2 - 5 6 (可能)

	M2, 6, M1, 3, M1, 3, M1, 3, L6, 9,       // 2 1 1 1 6. (从此以后学)
	M2, 6, M3, 3, M2, 3, M2, 3, M1, 9,       // 2 3 2 2 1. (会珍惜)
	M6, 6, M5, 3, M5, 3, M5, 3, M3, 9,       // 6 5 5 5 3. (天长和地久)
	M2, 12, M1, 6, M2, 3, M5, 3,             // 2 - 1 2 5 (有时候)

	// --- B段 (副歌) ---
	M5, 12, M1, 6, M2, 3, M3, 3,             // 5 - 1 2 3 (有时候 - 此处5为跨小节连音)
	M3, 12, M2, 6, M2, 3, M1, 3,             // 3 - 2 2 1 (我会相信)
	M3, 6, H1, 6, M7, 6, M6, 3, M3, 3,       // 3 1 7 6 3 (一切有尽头)
	
	M3, 12, M7, 6, M6, 3, M5, 3,              // 0 7 6 5 (相聚离)
	M6, 12, M6, 4, M5, 4, M4, 4,             // 6 - 6 5 4 (开 - 都有时 [灵魂三连音])
	M5, 12, M3, 3, M2, 3, M1, 3, M2, 3,      // 5 - 3 2 1 2 (候 - 没有什么)

	M2, 6, M1, 3, L6, 3, M3, 6, M2, 3, M2, 3,// 2 1 6 3 2 2 (会永垂不朽)
	M1, 12, M2, 6, M5, 6,                    // 1 - 2 5 (可是我)

	M5, 12, M1, 6, M2, 3, M3, 3,             // 5 - 1 2 3 (有时候)
	M3, 12, M2, 6, M2, 3, M1, 3,             // 3 - 2 2 1 (宁愿选择)
	M3, 6, H1, 6, M7, 6, H1, 3, M6, 3,       // 3 i 7 i 6 (留恋不放手)
	M6, 6, H3, 18,                           // 6 3. (等到 - 附点高音)
	H2, 6, M7, 6, M5, 3, M3, 9,              // 2 7 5 3. (风景都看)

	M6, 12, M3, 3, M2, 3, M1, 3, M2, 3,      // 6 - 3 2 1 2 (透 - 也许你会)
	M2, 6, M6, 6, M6, 6, M5, 6,              // 2 6 6 5 (陪我看细)
	M2, 6, M3, 6, P, 6, M2, 6,               // 2 3 0 2 (水长流 - 带切分休止)
	M1, 24,                                  // 1 - (流 - 结尾长音)
	
	0xFF	//终止标志
};

// --------------------------------------------------------------------------

// 【RTOS 核心组件】：任务延时变量 (由定时器1中断自动递减)
volatile unsigned int TaskDelay_Music = 0;
volatile unsigned int TaskDelay_Heartbeat = 0;

unsigned char FreqSelect, MusicSelect = 0;
unsigned char music_state = 0; 

void System_Init()
{
	TMOD = 0x11; 
	
	// Timer0 初始化
	TL0 = 0; TH0 = 0;
	TF0 = 0; ET0 = 1;
	
	// Timer1 初始化
	TL1 = 0x18;  // (65536 - 1000)的低8位，优化了数学计算
	TH1 = 0xFC;  // (65536 - 1000)的高8位，优化了数学计算
	TF1 = 0; ET1 = 1; TR1 = 1; 
	
	// 【核心修复：设置中断优先级】
	// PT0 = 1 意味着 Timer 0 (音频发生器) 变为高优先级！
	// 当音频需要翻转引脚时，它可以强行打断 Timer 1 的系统滴答，杜绝抖动！
	PT0 = 1;     
	PT1 = 0;     // Timer 1 保持低优先级
	
	EA = 1; 
	P2 = 0x00;
}

// LED 控制
void set_leds_for_note(unsigned char freq_index) {
    unsigned char led_state = 0x00;

    if (freq_index != P) {
        if (freq_index >= L1 && freq_index <= L3) led_state = ~0x01; 
        else if (freq_index >= 6 && freq_index <= 9) led_state = ~0x02; 
        else if (freq_index >= 10 && freq_index <= 12) led_state = ~0x04; 
        else if (freq_index >= M1 && freq_index <= M3) led_state = ~0x08; 
        else if (freq_index >= M4 && freq_index <= M5) led_state = ~0x10; 
        else if (freq_index >= M6 && freq_index <= M7) led_state = ~0x40; 
        else if (freq_index >= H1) led_state = ~0x80; 
    }
    // 保护 P2.5 蜂鸣器引脚
    P2 = (P2 & 0x20) | (led_state & 0xDF); 
}

// 音乐任务
void Task_Music()
{
	if (TaskDelay_Music > 0) return; 
	
	if (music_state == 0) 
	{
		if(Music[MusicSelect] != 0xFF) 
		{
			FreqSelect = Music[MusicSelect];
			set_leds_for_note(FreqSelect); 
			
			if(FreqTable[FreqSelect]) TR0 = 1; 
			else TR0 = 0; 
			
			MusicSelect++; 
			TaskDelay_Music = (SPEED / 6) * Music[MusicSelect]; 
			MusicSelect++; 
			music_state = 1; 
		}
		else 
		{
			TR0 = 0; 
			set_leds_for_note(0); 
			music_state = 2; 
		}
	}
	else if (music_state == 1) 
	{
		TR0 = 0; 
		TaskDelay_Music = 5; 
		music_state = 0; 
	}
}

// 心跳任务
void Task_Heartbeat()
{
	if (TaskDelay_Heartbeat > 0) return; 
	
	Heartbeat_LED = !Heartbeat_LED; 
	TaskDelay_Heartbeat = 500;      
}

void main()
{
	System_Init();
	while(1)
	{
		Task_Music();       
		Task_Heartbeat();   
	}
}

// ---------------- 中断服务函数 ----------------

// Timer 0：高优先级 VIP！(负责发声)
void Timer0_Routine() interrupt 1
{
	if(FreqTable[FreqSelect])	
	{
		// 【核心修复：砍掉除法！】
		// 之前用 /256 和 %256 极其拖慢速度
		// 现在用位移操作 >> 8 和 & 0xFF，单片机执行只需一两个时钟周期，快如闪电
		TL0 = FreqTable[FreqSelect] & 0xFF;		
		TH0 = FreqTable[FreqSelect] >> 8;		
		Buzzer = !Buzzer;	
	}
}

// Timer 1：低优先级系统滴答 (负责计时)
void Timer1_Routine() interrupt 3
{
	// 赋初值也改为了预计算的十六进制，避免中断内运算
	TL1 = 0x18; 
	TH1 = 0xFC;
	
	if (TaskDelay_Music > 0)     TaskDelay_Music--;
	if (TaskDelay_Heartbeat > 0) TaskDelay_Heartbeat--;
}