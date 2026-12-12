//ata Built-in LED Blink
#define RCC_BASE        0x40021000
#define GPIOC_BASE      0x40011000

#define RCC_APB2ENR     (*(volatile unsigned int *)(RCC_BASE + 0x18))
#define GPIOC_CRH       (*(volatile unsigned int *)(GPIOC_BASE + 0x04))
#define GPIOC_ODR       (*(volatile unsigned int *)(GPIOC_BASE + 0x0C))


void delay(void)
{
    for(volatile unsigned int i = 0; i < 100000; i++);
}


int main(void)
{
    // Enable GPIOC clock
    RCC_APB2ENR |= (1 << 4);

    // Set PC13 as output
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |= (0x2 << 20);

    while(1)
    {
        GPIOC_ODR &= ~(1 << 13);   // LED ON
        delay();

        GPIOC_ODR |= (1 << 13);    // LED OFF
        delay();
    }
}











#define RCC_BASE          0x40021000UL
#define GPIOC_BASE        0x40011000UL

#define RCC_APB2ENR_ADDR  (RCC_BASE + 0x18UL)
#define GPIOC_CRH_ADDR    (GPIOC_BASE + 0x04UL)
#define GPIOC_ODR_ADDR    (GPIOC_BASE + 0x0CUL)

// Bit-Banding Macro (Peripheral Region)
#define BITBAND(addr, bit) (*(volatile unsigned int *)(0x42000000UL + (((addr) - 0x40000000UL) * 32UL) + ((bit) * 4UL)))

void delay(void) {
    for (volatile unsigned int i = 0; i < 100000; i++);
}


int main(void) {
    // 1. Enable GPIOC Clock (Bit 4 of APB2ENR)
    BITBAND(RCC_APB2ENR_ADDR, 4) = 1;

    // 2. Configure PC13 as Output Push-Pull, 2 MHz (MODE13 = 10, CNF13 = 00)
    BITBAND(GPIOC_CRH_ADDR, 20) = 0;
    BITBAND(GPIOC_CRH_ADDR, 21) = 1;
    BITBAND(GPIOC_CRH_ADDR, 22) = 0;
    BITBAND(GPIOC_CRH_ADDR, 23) = 0;

    while (1) {
        // LED ON (PC13 is Active Low on Blue Pill)
        BITBAND(GPIOC_ODR_ADDR, 13) = 0;
        delay();

        // LED OFF
        BITBAND(GPIOC_ODR_ADDR, 13) = 1;
        delay();
    }
}
