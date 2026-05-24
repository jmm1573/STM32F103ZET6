#ifndef __LCD_H 
#define __LCD_H 

#include "stdlib.h" 
#include "stm32f10x.h" // Device header (包含STM32F1系列的寄存器定义)

// ============================================================================
// 1. 数据类型与结构体定义
// ============================================================================

// 定义LCD重要参数集合结构体
// 用于存储LCD屏幕的分辨率、ID、方向控制以及GRAM读写指令等核心参数
typedef struct 
{
    u16 width;      // LCD 宽度 (像素)
    u16 height;     // LCD 高度 (像素)
    u8  dir;        // 屏幕方向控制：0表示竖屏；1表示横屏
    u16 wramcmd;    // 写GRAM（显存）的指令地址
    u16 rramcmd;    // 读GRAM（显存）的指令地址
    u16 setxcmd;    // 设置X坐标范围的指令地址
    u16 setycmd;    // 设置Y坐标范围的指令地址
} _lcd_dev;

// 声明一个全局的LCD参数变量，供.c文件和外部文件使用
extern _lcd_dev lcddev; 

// ============================================================================
// 2. 用户配置区 (User Configuration)
// ============================================================================

// 定义液晶屏顺时针旋转方向
// 0: 0度 (默认)   1: 90度   2: 180度   3: 270度
// 修改此宏可改变默认显示方向
#define USE_HORIZONTAL 0 

// 定义数据总线模式
// 0: 使用16位模式 (速度快，需要16根数据线)
// 1: 使用8位模式 (速度慢，节省IO口，需要8根数据线)
#define LCD_USE8BIT_MODEL 0 

// 定义LCD的物理尺寸
// 这里的定义是基于ILI9341常见的2.8寸屏分辨率
#define LCD_W 240 
#define LCD_H 320 

// ============================================================================
// 3. 全局变量声明 (GUI相关)
// ============================================================================

// 声明画笔颜色和背景颜色
// 这两个变量通常在主程序或GUI库中被修改
extern u16 POINT_COLOR; // 默认红色 (画笔/前景色)
extern u16 BACK_COLOR; // 默认白色 (背景色)

// ============================================================================
// 4. 硬件寄存器映射定义
// ============================================================================

// LCD地址结构体
// 用于将FSMC映射的物理地址转换为可操作的寄存器结构
// FSMC中，RS引脚连接地址线，通常RS=0选中命令寄存器，RS=1选中数据寄存器
typedef struct 
{
    vu16 LCD_REG; // 命令/地址寄存器 (对应FSMC地址线A10=0)
    vu16 LCD_RAM; // 数据/显存寄存器 (对应FSMC地址线A10=1)
} LCD_TypeDef;

// LCD基地址定义 (FSMC Bank1, Sector4)
// STM32 FSMC地址线HADDR[27:26] = 11 选择Bank1的第4个扇区
// 0x6C000000 是 FSMC_NE4 (片选4) 的基地址
// 0x000007FE 是偏移地址 (其中最低位用于区分RS: 0为命令，1为数据)
// 注意：16位模式下，STM32内部地址右移一位对齐 (硬件特性)
#define LCD_BASE ((u32)(0x6C000000 | 0x000007FE)) 

// 将LCD_BASE强制转换为LCD_TypeDef指针，方便通过结构体访问
#define LCD ((LCD_TypeDef *) LCD_BASE) 

// ============================================================================
// 5. 颜色定义 (16位RGB565格式)
// ============================================================================

// 常用基本颜色
#define WHITE          0xFFFF // 白色 (11111 111111 11111)
#define BLACK          0x0000 // 黑色
#define BLUE           0x001F // 蓝色 (00000 000000 11111)
#define BRED           0XF81F // 棕红色 (BRown RED)
#define GRED           0XFFE0 // 绿红色 (Grass RED) - 实际上是暗黄色/绿色调
#define GBLUE          0X07FF // 绿蓝色 (Grass BLUE)
#define RED            0xF800 // 纯红色 (11111 000000 00000)
#define MAGENTA        0xF81F // 品红色 (洋红) - 在ILI9341中通常与BRED相同
#define GREEN          0x07E0 // 纯绿色 (00000 111111 00000)
#define CYAN           0x7FFF // 青色 (01111 111111 11111)
#define YELLOW         0xFFE0 // 黄色 (11111 111111 00000)
#define BROWN          0XBC40 // 棕色
#define BRRED          0XFC07 // 棕红色 (Bright RED)
#define GRAY           0X8430 // 灰色

// GUI专用颜色 (用于界面设计)
#define DARKBLUE       0X01CF // 深蓝色
#define LIGHTBLUE      0X7D7C // 浅蓝色
#define GRAYBLUE       0X5458 // 灰蓝色
// 以上三色通常用于PANEL（面板）设计
#define LIGHTGREEN     0X841F // 浅绿色
#define LIGHTGRAY      0XEF5B // 浅灰色 (PANEL)
#define LGRAY          0XC618 // 浅灰色 (PANEL), 常用于窗体背景色
#define LGRAYBLUE      0XA651 // 浅灰蓝色 (中间层颜色)
#define LBBLUE         0X2B12 // 浅棕蓝色 (常用于选择条目的反色)

// ============================================================================
// 6. 函数声明 (API接口)
// ============================================================================

// 初始化与基础设置
void LCD_Init(void);                    // 初始化LCD
u16  LCD_read(void);                    // 读取LCD数据 (底层函数)
void LCD_Clear(u16 Color);              // 清屏函数，用指定颜色填充全屏
void LCD_SetCursor(u16 Xpos, u16 Ypos); // 设置光标位置 (写入GRAM前的定位)
void LCD_DrawPoint(u16 x, u16 y);       // 画点 (使用全局变量POINT_COLOR)
u16  LCD_ReadPoint(u16 x, u16 y);       // 读点 (读取指定像素的颜色值)

// 寄存器与GRAM操作
void LCD_SetWindows(u16 xStar, u16 yStar, u16 xEnd, u16 yEnd); // 设置显示窗口 (批量操作区域)
u16  LCD_RD_DATA(void);                 // 读取LCD数据寄存器
void LCD_WriteReg(u16 LCD_Reg, u16 LCD_RegValue); // 写单个寄存器
void LCD_WR_REG(u16 data);             // 写命令 (底层宏/函数)
void LCD_WR_DATA(u16 data);             // 写数据 (底层宏/函数)

// 读写准备与数据传输
void LCD_ReadReg(u16 LCD_Reg, u8 *Rval, int n); // 读取寄存器值
void LCD_WriteRAM_Prepare(void);         // 开始写GRAM的准备工作 (发送写GRAM指令)
void LCD_ReadRAM_Prepare(void);          // 开始读GRAM的准备工作 (发送读GRAM指令)
void Lcd_WriteData_16Bit(u16 Data);     // 16位数据写入 (兼容8位/16位总线模式)
u16  Lcd_ReadData_16Bit(void);           // 16位数据读取 (兼容8位/16位总线模式)

// 屏幕方向控制
void LCD_direction(u8 direction);       // 设置LCD显示方向 (0-3对应0-270度)

// 颜色转换与ID读取
u16  Color_To_565(u8 r, u8 g, u8 b);    // 将888格式的RGB转换为565格式
u16  LCD_Read_ID(void);                 // 读取LCD控制器ID (用于检测屏幕型号)

// ============================================================================
// 7. 图形绘制函数 (GUI)
// ============================================================================

// 基础图形
void GUI_DrawPoint(u16 x, u16 y, u16 color); // 在指定位置画点 (指定颜色)
void LCD_Fill(u16 sx, u16 sy, u16 ex, u16 ey, u16 color); // 填充指定矩形区域
void LCD_DrawLine(u16 x1, u16 y1, u16 x2, u16 y2); // 画直线 (Bresenham算法)
void LCD_DrawRectangle(u16 x1, u16 y1, u16 x2, u16 y2); // 画矩形框 (空心)
void Draw_Circle(u16 x0, u16 y0, u16 fc, u8 r); // 画圆 (通常调用下面的gui_circle)
void Draw_Triangel(u16 x0, u16 y0, u16 x1, u16 y1, u16 x2, u16 y2); // 画三角形框

// 填充图形
void Fill_Triangel(u16 x0, u16 y0, u16 x1, u16 y1, u16 x2, u16 y2); // 填充三角形 (常用于3D效果)
void LCD_DrawFillRectangle(u16 x1, u16 y1, u16 x2, u16 y2); // 填充矩形 (实心)

// ============================================================================
// 8. 字体与图片显示
// ============================================================================

// 字符显示
void LCD_ShowChar(u16 x, u16 y, u16 fc, u16 bc, u8 num, u8 size, u8 mode); // 显示单个ASCII字符
void LCD_ShowNum(u16 x, u16 y, u32 num, u8 len, u8 size); // 显示数字 (整数)
void LCD_Show2Num(u16 x, u16 y, u16 num, u8 len, u8 size, u8 mode); // 显示2位数字 (特定优化)
void LCD_ShowString(u16 x, u16 y, u8 size, u8 *p, u8 mode); // 显示字符串 (英文)

// 中文字体显示 (不同字号)
void GUI_DrawFont16(u16 x, u16 y, u16 fc, u16 bc, u8 *s, u8 mode); // 16x16 汉字
void GUI_DrawFont24(u16 x, u16 y, u16 fc, u16 bc, u8 *s, u8 mode); // 24x24 汉字
void GUI_DrawFont32(u16 x, u16 y, u16 fc, u16 bc, u8 *s, u8 mode); // 32x32 汉字

// 混合字符串显示 (自动识别中英文)
void Show_Str(u16 x, u16 y, u16 fc, u16 bc, u8 *str, u8 size, u8 mode); 

// 图片显示
void Gui_Drawbmp16(u16 x, u16 y, const unsigned char *p); // 显示16位BMP图片 (40x40固定大小示例)
// 通用版函数声明//!!!  width为image2lcd的输出图像参数的第一个
//						height为image2lcd的输出图像参数的第二个
void My_Gui_Drawbmp16(u16 x, u16 y, u16 width, u16 height, const unsigned char *p);

// 其他辅助函数
void gui_circle(int xc, int yc, u16 c, int r, int fill); // 画圆/圆环 (内部调用)
void Gui_StrCenter(u16 x, u16 y, u16 fc, u16 bc, u8 *str, u8 size, u8 mode); // 字符串居中显示

#endif // __LCD_H

