#ifndef __UART_CONFIG_H
#define __UART_CONFIG_H

#define ADC1_IN10 		\
{						\
	.name = "ADC1 IN10",\
	.port = ADC1,		\
	.channel = 10,		\
	.Init = ADCDrvInit,\
	.Start = ADCDrvStart, \
	.Stop = ADCDrvStop, \
	.Read = ADCDrvRead, \
	.next = NULL		\
}

#define ADC1_IN11 		\
{						\
	.name = "ADC1 IN11",\
	.port = ADC1,		\
	.channel = 11,		\
	.Init = ADCDrvInit,\
	.Start = ADCDrvStart, \
	.Stop = ADCDrvStop, \
	.Read = ADCDrvRead, \
	.next = NULL		\
}

#endif /* __DRV_UART_H */

