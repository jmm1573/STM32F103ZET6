#ifndef __FONT_H
#define __FONT_H

typedef struct 
{
       unsigned char Index[2];	
       char Msk[32];
}typFNT_GB16; 

typedef struct 
{
       unsigned char Index[2];	
       char Msk[72];
}typFNT_GB24; 

typedef struct 
{
       unsigned char Index[2];	
       char Msk[128];
}typFNT_GB32; 


extern const unsigned char asc2_1206[95][12]; 

extern const unsigned char asc2_1608[95][16]; 

extern const unsigned char asc2_2412[95][48];

extern const typFNT_GB16 tfont16[];

extern const typFNT_GB24 tfont24[];  

extern const typFNT_GB32 tfont32[];

extern const unsigned char gImage_qq[3200];
extern const unsigned char gImage_222[136320];


int get_tfont16_num(void);
int get_tfont24_num(void);
int get_tfont32_num(void);


#endif

