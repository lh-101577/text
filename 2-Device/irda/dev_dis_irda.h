#ifndef __DEV_DIS_IRDA_H
#define __DEV_DIS_IRDA_H

typedef struct IrdaDev {
	char *name;
	char *key;
	int (*Init)(struct IrdaDev *ptdev);
	int (*IrdaRead)(struct IrdaDev *ptdev);
}IrdaDevice;

IrdaDevice *GetIrdaDevice(void);

#endif /* __DEV_DIS_IRDA_H */
