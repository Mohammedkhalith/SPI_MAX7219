#include "stm32f401xe.h"
#include <stdint.h>

#define GPIOAEN (1U<<0)
#define SPI1EN  (1U<<12)

#define MAX_CS  (1U<<2)
#define EEPROM_CS (1U<<1)

#define SR_TXE (1U<<1)
#define SR_RXNE (1U<<0)
#define CR1_SPE (1U<<6)
#define CR1_MSTR (1U<<2)
#define CR1_BR (3U<<3)

void delay(int d)
{
    for(int i=0;i<d*1000;i++);
}

void spi_init()
{
    RCC->AHB1ENR |= GPIOAEN;
    RCC->APB2ENR |= SPI1EN;

    GPIOA->MODER |= (2U<<10);
    GPIOA->MODER |= (2U<<12);
    GPIOA->MODER |= (2U<<14);

    GPIOA->AFR[0] |= (5U<<20);
    GPIOA->AFR[0] |= (5U<<24);
    GPIOA->AFR[0] |= (5U<<28);

    GPIOA->MODER |= (1U<<4);
    GPIOA->MODER |= (1U<<2);

    GPIOA->ODR |= MAX_CS;
    GPIOA->ODR |= EEPROM_CS;

    SPI1->CR1 = CR1_MSTR | CR1_BR;
    SPI1->CR1 |= CR1_SPE;
}

uint8_t spi_transfer(uint8_t data)
{
    while(!(SPI1->SR & SR_TXE));
    SPI1->DR = data;
    while(!(SPI1->SR & SR_RXNE));
    return SPI1->DR;
}

void max7219_write(uint8_t addr, uint8_t data)
{
    GPIOA->ODR &= ~MAX_CS;
    spi_transfer(addr);
    spi_transfer(data);
    GPIOA->ODR |= MAX_CS;
}

void max7219_init()
{
    max7219_write(0x09,0xFF);
    max7219_write(0x0A,0x08);
    max7219_write(0x0B,0x07);
    max7219_write(0x0C,0x01);
    max7219_write(0x0F,0x00);
}

void display_digit()
{
    max7219_write(1,1);
    max7219_write(2,2);
    max7219_write(3,3);
    max7219_write(4,4);
    max7219_write(5,5);
    max7219_write(6,6);
    max7219_write(7,7);
    max7219_write(8,8);
}

uint8_t spi_eeprom_read(uint16_t addr)
{
    uint8_t data;

    GPIOA->ODR &= ~EEPROM_CS;

    spi_transfer(0x03);
    spi_transfer(addr >> 8);
    spi_transfer(addr & 0xFF);
    data = spi_transfer(0xFF);

    GPIOA->ODR |= EEPROM_CS;

    return data;
}

int main()
{
    uint8_t rx;

    spi_init();
    max7219_init();

    while(1)
    {
        rx = spi_eeprom_read(0x0000);
        display_digit();
        delay(100);
    }
}
