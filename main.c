#include "stm32f446xx.h"
#define current_fclk 16000000 //right now the current speed is 16Mhz 
void i2c1_init(void){
    RCC->AHB1ENR|=(1<<1);
    GPIOB->MODER|=(1<<19)|(1<<17);//we set both PB8 AND 9 to alternating mode which is 10 
    GPIOB->MODER&=~((1<<18)|(1<<16));
    GPIOB->AFR[1]|=(4<<4)|(4<<0);//WE SET pb8 and 9 to AF4 
    GPIOB->OTYPER|=(1<<9)|(1<<8);//we need to open drain for both PB8 AND PB9 so we dont short the devices when one tries to pull it down and the othe rtries to pull it up
    GPIOB->PUPDR&=~((1<<19)|(1<<17));//we will use internal resistors to put both lines high without using a external pullup
    GPIOB->PUPDR|=((1<<18)|(1<<16));
    RCC->APB1ENR|=(1<<21);//first we have to enable the  I2C1
    I2C1->CR1|=(1<<15);// reset the i2c1 incase if the hardware glitched or anything
    I2C1->CR1&=~(1<<15);
    I2C1->CR2|=0b10000;//clock freq of the prepherial we will set it to 16Mhz
    I2C1->CCR|=80;//so i needed 100Khz of baudrate and the datasheet was confusing so i just asked gemini yo i have 16Mhz what should i put to CRR register for 100Khz register he said 80 in decimal so yeah LOL 
    I2C1->TRISE|=17;//soo for the rise time in sm mode or standard mode when is the max time to raise the SCL u get it by this formula In Standard Mode: TRISE = (PCLK1 in MHz) + 1
    I2C1->CR1|=(1<<0);//we will enable PE
}

void i2c1_start(void){
    I2C1->CR1|=(1<<8);//we will start the communication and the hardware pulls the SDA line to low so the slaves now we are gonna send a data
    while(!(I2C1->SR1&(1<<0)));//WE WILL wait until the start is finished 
}





int main(void) {
    i2c1_init();

    while(1) {
        
        
    }

    return 0;
}