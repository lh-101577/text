#ifndef __UART_CONFIG_H
#define __UART_CONFIG_H

#define DgbUart 		\
{						\
	.name = "Debug UART",\
	.channel = 1,		\
	.Init = UART_Init,\
	.Write = UART_Write,\
	.Read = UART_Read,\
	.TxIrqHandler = NULL, \
	.RxIrqHandler = NULL, \
	.next = NULL		\
}

#define UART3DEV 		\
{						\
	.name = "UART3",\
	.channel = 3,		\
	.Init = UART_Init,\
	.Write = UART_Write,\
	.Read = UART_Read,\
	.TxIrqHandler = NULL, \
	.RxIrqHandler = NULL, \
	.next = NULL		\
}

#endif /* __DRV_UART_H */

