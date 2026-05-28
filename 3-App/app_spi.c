#include "devices.h"
#include "drivers.h"
#include "Libs.h"
#include "errmo.h"
#include "stm32f4xx_hal.h"

void spi_text(void)
{
	SPIDeviceRegister();
	GPIO_Portfun();
	
	GPIODevice *pw25qcs = IODeviceFind("W25Q CS");
	if(pw25qcs == NULL) return;
		
	SPIDevice *spidevice = SPIDeviceFind("SPI1Dev");
	if(spidevice == NULL) return;
	
	UARTDEVICE *uartdevice = UartDeviceFind("Debug UART");
	if(uartdevice == NULL) return;

	if(pw25qcs->Init(pw25qcs) != ESUCCESS) return;
	if(spidevice->Init(spidevice) != ESUCCESS) return;
	if(uartdevice->Init(uartdevice) != ESUCCESS) return;
	
	xprintf("spi text!\r\n");
	
	unsigned char tbuf[8] = {1,2,3,4,5,6,7,8};
	unsigned char rbuf[8] = {0};
	
	pw25qcs->Write(pw25qcs,0);
	int ret = spidevice->Write(spidevice,tbuf,8);
	if(ret != 8)
	{
		xprintf("spi1 Transmit data Failed\r\n");
		return;
	}
	ret = spidevice->Read(spidevice,rbuf,8);
	if(ret != 8)
	{
		xprintf("spi1 Transmit data Failed\r\n");
		return;
	}
	ret = spidevice->WriteRead(spidevice,tbuf,rbuf,8);
	if(ret != 8)
	{
		xprintf("spi1 Transmit data Failed\r\n");
		return;
	}
	
}
