#include "stm32f10x.h"                  // Device header
#include "Delay.h"                  // Device header
#include "TFTLCD.h"
#include "font.h"

int main()
{
	
	LCD_Init();
	LCD_direction(1);
	My_Gui_Drawbmp16(0,0,320, 213,gImage_222);	
//	LCD_ShowChar(0,120,BLACK,WHITE, 'A',12,0);
//	LCD_ShowChar(0,132,BLACK,WHITE, 'A',16,0);
//	LCD_ShowChar(0,148,BLACK,WHITE, 'A',24,0);
//	GUI_DrawFont16(0,176, BLACK, WHITE, "Ιξ", 0);	
//	GUI_DrawFont24(0,192, BLACK, WHITE, "Ιξ", 0);
//	GUI_DrawFont32(0,216, BLACK, WHITE, "ΧΦ", 0);
//	Show_Str(48,176, BLACK, WHITE, "ΙξΫΪΌΎλόλό",16, 0);	
//	Show_Str(48,192, BLACK, WHITE, "ΙξΫΪΌΎλόλό",24, 0);
//	Show_Str(48,216, BLACK, WHITE, "ΌΎλόλό",32, 0);
//	LCD_ShowNum(0,0,123, 3,12);
//	LCD_ShowNum(0,12,123, 3,16);	
//	LCD_ShowNum(0,28,123, 3,24);
//	LCD_ShowString(0,52, 12, "testJMMA", 0);
//	LCD_ShowString(0,64, 16, "testJMMA", 0);
//	LCD_ShowString(0,80, 24, "testJMMA", 0);
	
	while(1)
	{
		
	}
	
}
