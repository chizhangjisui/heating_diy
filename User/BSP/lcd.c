#include "lcd.h"

void Lcd_Port_init(){
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitStruct.Pin = LCD_RESET_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LCD_RESET_PORT, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin = LCD_RS_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LCD_RS_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = LCD_CS_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LCD_CS_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = LCD_BL_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LCD_BL_PORT, &GPIO_InitStruct);
}

void Lcd_BL(uint8_t bl){
    HAL_GPIO_WritePin(LCD_BL_PORT,LCD_BL_PIN,bl);
}

void Lcd_Reset(void){
    HAL_GPIO_WritePin(LCD_RESET_PORT, LCD_RESET_PIN, GPIO_PIN_RESET);
    vTaskDelay(100);
    HAL_GPIO_WritePin(LCD_RESET_PORT, LCD_RESET_PIN, GPIO_PIN_SET);
    vTaskDelay(100);
}

void WriteCom(uint8_t reg)
{
    HAL_GPIO_WritePin(LCD_CS_PORT,LCD_CS_PIN,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_RS_PORT,LCD_RS_PIN,GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, &reg, 1, 0xFFFF);
    HAL_GPIO_WritePin(LCD_CS_PORT,LCD_CS_PIN,GPIO_PIN_SET);
}

void WriteData(uint8_t para)
{
    HAL_GPIO_WritePin(LCD_CS_PORT,LCD_CS_PIN,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_RS_PORT,LCD_RS_PIN,GPIO_PIN_SET);
    HAL_SPI_Transmit(&hspi1, &para, 1, 0xFFFF);
    HAL_GPIO_WritePin(LCD_CS_PORT,LCD_CS_PIN,GPIO_PIN_SET);
}

void WriteDataArr(uint8_t *arr,uint32_t len){
    HAL_GPIO_WritePin(LCD_CS_PORT,LCD_CS_PIN,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_RS_PORT,LCD_RS_PIN,GPIO_PIN_SET);
    HAL_SPI_Transmit_DMA(&hspi1, (uint8_t *)arr, len);
    while(HAL_SPI_GetState(&hspi1) != HAL_SPI_STATE_READY);
    HAL_GPIO_WritePin(LCD_CS_PORT,LCD_CS_PIN,GPIO_PIN_SET);
}

void ST7735_set_area(uint16_t x, uint16_t y,uint16_t x_end,uint16_t y_end){
    x=x+24;
    x_end=x_end+24;
    WriteCom(0x2a);
	WriteData(x >> 8);
	WriteData(x);
	WriteData(x_end >> 8);
	WriteData(x_end);
    WriteCom(0x2b);
	WriteData(y >> 8);
	WriteData(y);
	WriteData(y_end >> 8);
	WriteData(y_end);
	WriteCom(0x2c);
}

//区域颜色填充
void ST7735_set_area_color(uint8_t x_start,uint8_t y_start,uint8_t x_end,uint8_t y_end,uint16_t color)
{
	ST7735_set_area(x_start,y_start,x_end,y_end);
	//计算填充区域的长度和宽度，终点坐标减起点坐标+1
	uint8_t x_len = x_end - x_start + 1;//计算x坐标的长度
	uint8_t y_len = y_end - y_start + 1;//计算y坐标的长度
    for(uint16_t i = 0; i < x_len * y_len; i++){
        WriteData(color>>8);
        WriteData(color);
    }
}

void ST7735_set_area_fill(uint8_t x_start,uint8_t y_start,uint8_t x_end,uint8_t y_end,uint16_t* color){
    ST7735_set_area(x_start,y_start,x_end,y_end);
    for (size_t i = 0; i < (x_end - x_start + 1) * (y_end - y_start + 1); i++)
    {
        WriteData(color[i]>>8);
        WriteData(color[i]);
    }
}

void ST7735_set_area_fill_dma(uint8_t x_start,uint8_t y_start,uint8_t x_end,uint8_t y_end,uint16_t* color){
    ST7735_set_area(x_start,y_start,x_end,y_end);
    WriteDataArr((uint8_t *)color,(x_end - x_start + 1) * (y_end - y_start + 1)*2);
}

void ST7735_set_area_img(uint16_t x, uint16_t y,uint16_t x_end,uint16_t y_end,uint16_t *img){
    ST7735_set_area(x,y,x_end,y_end);
    WriteDataArr((uint8_t *)img,(x_end - x + 1) * (y_end - y + 1)*2);
}

uint16_t img[50 * 60];
void ST7735_Test(){
    for(int i = 0; i < 50 * 60; i++){
        img[i] = 0xFFE0;
    }
    ST7735_set_area_fill(0,0,49,59,img);
}

void Initial_ST7735(void){
    Lcd_Port_init();
	Lcd_Reset();
    Lcd_BL(LCD_BL_ON);
    HAL_GPIO_WritePin(LCD_CS_PORT,LCD_CS_PIN,GPIO_PIN_RESET);
        
    WriteCom(0x11); 
    vTaskDelay(1000);	

    WriteCom(0xB1);     //------------------------------------ST7735S Frame Rate-----------------------------------------//
    WriteData(0x05);   
    WriteData(0x3C);   
    WriteData(0x3C);   

    WriteCom(0xB2);     
    WriteData(0x05);   
    WriteData(0x3C);   
    WriteData(0x3C);   

    WriteCom(0xB3);     
    WriteData(0x05);   
    WriteData(0x3C);   
    WriteData(0x3C);   
    WriteData(0x05);   
    WriteData(0x3C);   
    WriteData(0x3C);   //------------------------------------End ST7735S Frame Rate-----------------------------------------//

    WriteCom(0xB4);     //Dot inversion
    WriteData(0x03);   

    WriteCom(0xC0);     //------------------------------------ST7735S Power Sequence-----------------------------------------//
    WriteData(0x0E);   
    WriteData(0x0E);   
    WriteData(0x04);   

    WriteCom(0xC1);     
    WriteData(0xC0);   

    WriteCom(0xC2);     
    WriteData(0x0D);   
    WriteData(0x00);   

    WriteCom(0xC3);     
    WriteData(0x8D);   
    WriteData(0x2A);   

    WriteCom(0xC4);     
    WriteData(0x8D);   
    WriteData(0xEE);   //---------------------------------End ST7735S Power Sequence-------------------------------------//

    WriteCom(0xC5);     //VCOM
    WriteData(0x04);   

    WriteCom(0x36);     //MX, MY, RGB mode
    WriteData(0x08);   

    WriteCom(0x3a);  
    WriteData(0x05);  


    WriteCom(0xE0);     
    WriteData(0x05);   
    WriteData(0x1A);   
    WriteData(0x0B);   
    WriteData(0x15);   
    WriteData(0x3D);   
    WriteData(0x38);   
    WriteData(0x2E);   
    WriteData(0x30);   
    WriteData(0x2D);   
    WriteData(0x28);   
    WriteData(0x30);   
    WriteData(0x3B);   
    WriteData(0x00);   
    WriteData(0x01);   
    WriteData(0x02);   
    WriteData(0x10);   

    WriteCom(0xE1);     
    WriteData(0x05);   
    WriteData(0x1A);   
    WriteData(0x0B);   
    WriteData(0x15);   
    WriteData(0x36);   
    WriteData(0x2E);   
    WriteData(0x28);   
    WriteData(0x2B);   
    WriteData(0x2B);   
    WriteData(0x28);   
    WriteData(0x30);   
    WriteData(0x3B);   
    WriteData(0x00);   
    WriteData(0x01);   
    WriteData(0x02);   
    WriteData(0x10);   
    WriteCom(0x29); 

    //颜色反转
    //WriteCom(0x21);
}