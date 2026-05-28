#ifndef __DEV_CAN_H
#define __DEV_CAN_H

typedef struct CANFrame{
	unsigned int id;
	unsigned char data[64];
	unsigned char length;
}CANFrame;

typedef struct CANDev{
	char *name;
	unsigned char channel;
	int (*Init)(struct CANDev *ptdev);
	int (*Start)(struct CANDev *ptdev);
	int (*Stop)(struct CANDev *ptdev);
	int (*SetFilter)(struct CANDev *ptdev,unsigned int id,unsigned int id_mask,unsigned int num);
	int (*Write)(struct CANDev *ptdev,CANFrame filter);
	int (*Read)(struct CANDev *ptdev,CANFrame *filter);
	struct CANDev *next;
}CANDevice;

void CANDeviceRegister(void);
int CANDeviceInsert(CANDevice *ptdev);
CANDevice *CANDeviceFind(char *name);

#endif /* __DEV_CAN_H */
