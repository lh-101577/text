#ifndef __UART_CONFIG_H
#define __UART_CONFIG_H

#define DAC1_CH1 		\
{						\
	.name = "DAC1 CH1",\
	.channel = 1,		\
	.Init = DACDrvInit,\
	.Write = DACDrvWrite, \
	.next = NULL		\
}

#define DAC1_CH2 		\
{						\
	.name = "DAC1 CH2",\
	.channel = 2,		\
	.Init = DACDrvInit,\
	.Write = DACDrvWrite, \
	.next = NULL		\
}

#endif /* __DRV_UART_H */

