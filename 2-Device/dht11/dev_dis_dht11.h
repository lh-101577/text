#ifndef __DEV_DIS_DHT11_H
#define __DEV_DIS_DHT11_H

typedef struct DHT11Dev {
	unsigned int temp;
	unsigned int humi;
	int (*Init)(struct DHT11Dev *ptdev);
	int (*Read)(struct DHT11Dev *ptdev);
}DHT11Device;

DHT11Device *GetDHT11Device(void);

#endif /*  __DEV_DIS_DHT11_H */
