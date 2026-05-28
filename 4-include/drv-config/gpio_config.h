#ifndef __GPIO_CONFIG_H
#define __GPIO_CONFIG_H

#define PB5        \
{                   \
    .name   = "PB5", \
    .PORT   = GPIOB,\
    .Pin    = GPIO_PIN_5,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}

#define PB1         \
{                   \
    .name   = "PB1", \
    .PORT   = GPIOB,\
    .Pin    = GPIO_PIN_1,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}

#define PC2         \
{                   \
    .name   = "PC2", \
    .PORT   = GPIOC,\
    .Pin    = GPIO_PIN_2,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PC3         \
{                   \
    .name   = "PC3", \
    .PORT   = GPIOC,\
    .Pin    = GPIO_PIN_3,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PC4         \
{                   \
    .name   = "PC4", \
    .PORT   = GPIOC,\
    .Pin    = GPIO_PIN_4,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PC5         \
{                   \
    .name   = "PC5", \
    .PORT   = GPIOC,\
    .Pin    = GPIO_PIN_5,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}

#define PD6         \
{                   \
    .name   = "PD6", \
    .PORT   = GPIOD,\
    .Pin    = GPIO_PIN_6,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}

#define PD7         \
{                   \
    .name   = "PD7", \
    .PORT   = GPIOD,\
    .Pin    = GPIO_PIN_7,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}

#define PF6         \
{                   \
    .name   = "PF6", \
    .PORT   = GPIOF,\
    .Pin    = GPIO_PIN_6,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PF7         \
{                   \
    .name   = "PF7", \
    .PORT   = GPIOF,\
    .Pin    = GPIO_PIN_7,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PF8         \
{                   \
    .name   = "PF8", \
    .PORT   = GPIOF,\
    .Pin    = GPIO_PIN_8,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}



#define PE2         \
{                   \
    .name   = "PE2", \
    .PORT   = GPIOE,\
    .Pin    = GPIO_PIN_2,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PE3         \
{                   \
    .name   = "PE3", \
    .PORT   = GPIOE,\
    .Pin    = GPIO_PIN_3,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PE4         \
{                   \
    .name   = "PE4", \
    .PORT   = GPIOE,\
    .Pin    = GPIO_PIN_4,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PE5         \
{                   \
    .name   = "PE5", \
    .PORT   = GPIOE,\
    .Pin    = GPIO_PIN_5,  \
    .Init   = GPIO_Init,   \
    .Write  = NULL,  \
    .Read   = GPIO_Read,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}


#define PG6          \
{                   \
    .name   = "PG6", \
    .PORT   = GPIOG,\
    .Pin    = GPIO_PIN_6,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PG7          \
{                   \
    .name   = "PG7", \
    .PORT   = GPIOG,\
    .Pin    = GPIO_PIN_7,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PG8          \
{                   \
    .name   = "PG8", \
    .PORT   = GPIOG,\
    .Pin    = GPIO_PIN_8,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PG9          \
{                   \
    .name   = "PG9", \
    .PORT   = GPIOG,\
    .Pin    = GPIO_PIN_9,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PG11          \
{                   \
    .name   = "PG11", \
    .PORT   = GPIOG,\
    .Pin    = GPIO_PIN_11,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PG12          \
{                   \
    .name   = "PG12", \
    .PORT   = GPIOG,\
    .Pin    = GPIO_PIN_12,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PG13          \
{                   \
    .name   = "PG13", \
    .PORT   = GPIOG,\
    .Pin    = GPIO_PIN_13,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define PG14         \
{                   \
    .name   = "PG14", \
    .PORT   = GPIOG,\
    .Pin    = GPIO_PIN_14,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define W25QCS          \
{                   \
    .name   = "W25Q64 CS", \
    .PORT   = GPIOA,\
    .Pin    = GPIO_PIN_15,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}
#define LCDCS          \
{                   \
    .name   = "LCD CS", \
    .PORT   = GPIOD,\
    .Pin    = GPIO_PIN_3,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}

#define LCDDCX          \
{                   \
    .name   = "LCD DCX", \
    .PORT   = GPIOF,\
    .Pin    = GPIO_PIN_9,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}

#define LCDRST          \
{                   \
    .name   = "LCD RESET", \
    .PORT   = GPIOG,\
    .Pin    = GPIO_PIN_15,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}

#define LCDBACK          \
{                   \
    .name   = "LCD BACK", \
    .PORT   = GPIOE,\
    .Pin    = GPIO_PIN_6,  \
    .Init   = GPIO_Init,   \
    .Write  = GPIO_Write,  \
    .Read   = NULL,   \
	.IrqHandler = NULL, \
    .next   = NULL  \
}

#define D1			\
{					\
	.name = "LED1",\
	.PORT = GPIOB,\
	.Pin = GPIO_PIN_12,\
	.Init = GPIO_Init,\
	.Write = GPIO_Write,\
	.Read = GPIO_Read,\
	.IrqHandler = NULL, \
	.next = NULL 	\
}

#define D2			\
{					\
	.name = "LED2",\
	.PORT = GPIOB,\
	.Pin = GPIO_PIN_13,\
	.Init = GPIO_Init,\
	.Write = GPIO_Write,\
	.Read = GPIO_Read,\
	.IrqHandler = NULL, \
	.next = NULL \
}
#define D3			\
{					\
	.name = "LED3",\
	.PORT = GPIOB,\
	.Pin = GPIO_PIN_14,\
	.Init = GPIO_Init,\
	.Write = GPIO_Write,\
	.Read = GPIO_Read,\
	.IrqHandler = NULL, \
	.next = NULL \
}
#define D4			\
{					\
	.name = "LED4",\
	.PORT = GPIOB,\
	.Pin = GPIO_PIN_15,\
	.Init = GPIO_Init,\
	.Write = GPIO_Write,\
	.Read = GPIO_Read,\
	.IrqHandler = NULL, \
	.next = NULL \
}

#define K1			\
{					\
	.name = "Key1",\
	.PORT = GPIOA,\
	.Pin = GPIO_PIN_0,\
	.Init = GPIO_Init,\
	.Write = NULL,\
	.Read = GPIO_Read,\
	.IrqHandler = NULL, \
	.next = NULL \
}

#define K2			\
{					\
	.name = "Key2",\
	.PORT = GPIOA,\
	.Pin = GPIO_PIN_1,\
	.Init = GPIO_Init,\
	.Write = NULL,\
	.Read = GPIO_Read,\
	.IrqHandler = NULL, \
	.next = NULL \
}

#define K3			\
{					\
	.name = "Key3",\
	.PORT = GPIOA,\
	.Pin = GPIO_PIN_2,\
	.Init = GPIO_Init,\
	.Write = NULL,\
	.Read = GPIO_Read,\
	.IrqHandler = NULL, \
	.next = NULL \
}

#define K4			\
{					\
	.name = "Key4",\
	.PORT = GPIOA,\
	.Pin = GPIO_PIN_3,\
	.Init = GPIO_Init,\
	.Write = NULL,\
	.Read = GPIO_Read,\
	.IrqHandler = NULL, \
	.next = NULL \
}



#endif /* __GPIO_CONFIG_H */
