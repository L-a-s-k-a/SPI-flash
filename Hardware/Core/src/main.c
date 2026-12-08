#include "main.h"

void P10_WritePixel(uint8_t *frame);
void P10_TestPixel(void);
void SPI1_TransmitByte(uint8_t data);

Pixel pixel = {
    .x = 0,
    .y = 0
};

int main(void)
{
    init_config.PSC = 216;
    init_config.ARR = 1000;
    SystemClock_Config();
    
    GPIO_Config();
    SPI1_Init();

    GPIOG->BSRR = 0;
    P10_TestPixel();

    while (1)
    {
        pixel.x = matrix_data.x_check;
        pixel.y = matrix_data.y_check;
        P10_SetPixel(pixel, matrix_data.frame16);
        // P10_WritePixel(matrix_data.frame16);
    }
}

void P10_WritePixel(uint8_t *frame){
    /* Disable display during data transfer */
    GPIOG->BSRR = (1U << (11U + 16U));

    switch(matrix_data.y_axis){
        case TOP_HOR:
            GPIOG->BSRR = (1U << (12U + 16U));
            GPIOG->BSRR = (1U << (13U + 16U));
            break;
        case SECOND_HOR:
            GPIOG->BSRR = (1U << (12U + 16U));
            GPIOG->BSRR = (1U << 13U);
            break;
        case THIRD_HOR:
            GPIOG->BSRR = (1U << 12U);
            GPIOG->BSRR = (1U << (13U + 16U));
            break;
        case BOTTOM_HOR:
            GPIOG->BSRR = (1U << 12U);
            GPIOG->BSRR = (1U << 13U);
            break;
    }

    for (uint32_t i = 0; i < 16U; i++)
    {
        SPI1_TransmitByte(frame[i]);
    }
    /* Latch data: rising edge */
    GPIOG->BSRR = (1U << (10U + 16U));
    GPIOG->BSRR = (1U << 10U);

    /* Enable display */
    GPIOG->BSRR = (1U << 11U);
}

/*
CLK	        PA5 (SPI1 SCK)
R	        PA7 (SPI1 MOSI)
SCLK(LAT)   PG10 Legasy PB0
OE	        PG11 Legasy PB1
A	        PG12 Legasy PB2
B	        PG13 Legasy PB10
*/
void P10_TestPixel(void)
{
    /*
     * 128 bits = 16 bytes.
     * 1 pixel ON, all other pixels OFF.
     *
     * Output LOW  -> LED ON
     * Output HIGH -> LED OFF
     */

    const uint8_t data[16] =
    {
        0x7F, 0x7F, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF
    };

    /* Disable display during data transfer */

    GPIOG->BSRR = (1U << (11U + 16U));

    /* Select scan address 00 */

    GPIOG->BSRR = (1U << (12U + 16U));
    GPIOG->BSRR = (1U << (13U + 16U));

    /* Send 128 bits */

    for (uint32_t i = 0; i < 16U; i++)
    {
        SPI1_TransmitByte(data[i]);
    }

    /* Latch data: rising edge */

    GPIOG->BSRR = (1U << (10U + 16U));
    GPIOG->BSRR = (1U << 10U);

    /* Enable display */

    GPIOG->BSRR = (1U << 11U);
}

void SPI1_TransmitByte(uint8_t data)
{
    /* Wait until transmit buffer is empty */

    while (!(SPI1->SR & SPI_SR_TXE))
    {
    }

    /* Write data */

    *(__IO uint8_t *)&SPI1->DR = data;

    /* Wait until transmission is complete */

    while (SPI1->SR & SPI_SR_BSY)
    {
    }
}