#ifndef __DVE_SPI_H
#define __DVE_SPI_H

typedef struct SPIDev {
	char *name;
	unsigned char channel;
	int (*Init)(struct SPIDev *Ptdev);
	int (*Write)(struct SPIDev *Ptdev,unsigned char*tbuf,unsigned int length);
	int (*Read)(struct SPIDev *Ptdev,unsigned char*rbuf,unsigned int length);
	int (*WriteRead)(struct SPIDev *Ptdev,unsigned char*tbuf,unsigned char*rbuf,unsigned int length);
	struct SPIDev *next;
}SPIDevice;

void SPIDeviceRegister(void);
int SPIDeviceInsert(SPIDevice *Ptdev);
SPIDevice *SPIDeviceFind(char *name);

#endif /* __DVE_SPI_H */
