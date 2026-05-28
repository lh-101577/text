#ifndef __SPI_CONFIG_H
#define __SPI_CONFIG_H

#define SPI1Dev		\
{						\
	.name = "SPI1",\
	.channel = 1,		\
	.Init = SPI_Init,\
	.Write = SPI_Write,\
	.Read = SPI_Read,\
	.WriteRead = SPI_WriteRead,\
	.next = NULL		\
}

#endif /* __SPI_CONFIG_H */

