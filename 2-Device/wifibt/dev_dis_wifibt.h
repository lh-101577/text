#ifndef __DEV_DIS_WIFIBT_H
#define __DEV_DIS_WIFIBT_H

typedef enum {
	UDPServer = 1,
    UDPClient = 2,
    TCPServer = 3,
    TCPClient = 4,
    TCPSeed   = 5,
    SSLServer = 6,
    SSLClient = 7,
    SSLSeed   = 8,
    Invalid
}NetType;
	

typedef struct NetNode {
	char *ip;
	unsigned char type;
	unsigned int port;
	unsigned int conID;
	struct NetNode *next;
}NetNode;

typedef struct WIFIBTDev {
	char *name;
	unsigned char dev_status;
	unsigned char net_status;
	int (*Init)(struct WIFIBTDev *ptdev);
	int (*Open)(struct WIFIBTDev *ptdev,const char *username,const char *password);
	int (*Close)(struct WIFIBTDev *ptdev);
	int (*Connect)(struct WIFIBTDev *ptdev,unsigned char type, const char *ip,const int port);
	int (*DisConnect)(struct WIFIBTDev *ptdev,unsigned char port);
	int (*Write)(struct WIFIBTDev *ptdev,unsigned int port,unsigned char *buf,unsigned int length);
	int (*Read)(struct WIFIBTDev *ptdev,unsigned int port,unsigned char *buf,unsigned int length);
		
}WIFIBTDevice;

WIFIBTDevice *GetWIFIDevice(void);

#endif /* __DEV_DIS_WIFIBT_H */

