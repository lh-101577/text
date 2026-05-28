#include "devices.h"
#include "errmo.h"
#include "Libs.h"
#include <stdlib.h>
#include <string.h>

static int WIFIBTDevInit(struct WIFIBTDev *ptdev);
static int WIFIBTDevOpen(struct WIFIBTDev *ptdev,const char *username,const char *password);
static int WIFIBTDevClose(struct WIFIBTDev *ptdev);
static int WIFIBTDevConnect(struct WIFIBTDev *ptdev,unsigned char type,const char *ip,const int port);
static int WIFIBTDevDisConnect(struct WIFIBTDev *ptdev,unsigned char port);
static int WIFIBTDevWrite(struct WIFIBTDev *ptdev,unsigned int port,unsigned char *buf,unsigned int length);
static int WIFIBTRead(struct WIFIBTDev *ptdev,unsigned int port,unsigned char *buf,unsigned int length);

static UARTDEVICE *pUart = NULL;
static RingBuffer *Rxbuff = NULL;

static void TxIrqHandler(void *arg);
static void RxIrqHandler(void *arg);

static NetNode *gHeadNet = NULL;

WIFIBTDevice gWIFIDevice = {
	.name = "AI-WB2-12F",
	.dev_status = 0,
	.net_status = 0,
	.Init = WIFIBTDevInit,
	.Open = WIFIBTDevOpen,
	.Close = WIFIBTDevClose,
	.Connect = WIFIBTDevConnect,
	.DisConnect = WIFIBTDevDisConnect,
	.Write = WIFIBTDevWrite,
	.Read = WIFIBTRead
};

WIFIBTDevice *GetWIFIDevice(void)
{
	return &gWIFIDevice;
}

static void TxIrqHandler(void *arg)
{
	(void)arg;
}

static void RxIrqHandler(void *arg)
{
	if(Rxbuff == NULL) return;
	Rxbuff->Write(Rxbuff,(unsigned char *)arg,1);
}

static int WiFiBTWaitACK(const char *ACK,unsigned int timeout)
{
	char buf[128] = {0};
	unsigned char i = 0;
	while(timeout)
	{
		int ret = Rxbuff->Read(Rxbuff,(unsigned char *)&buf[i],1);
		if(ret == 1)
			i =  (i+1)%128;
		
		if(strstr(buf,ACK)) return ESUCCESS;
		else if(strstr(buf,"ERR\r\n")) return -EIO;
		else if(strstr(buf,"Unknown cmd\r\n")) return -EIO;
		
		timeout--;
		mdelay(1);
	}
	return -EIO;
}

static int WIFIBTtext(void)
{
	if(pUart == NULL) return -ENODEV;
	if(Rxbuff == NULL) return -ENODEV;
	
	char str[8] = "AT\r\n";
	unsigned char len = strlen(str);
	
	int ret = Rxbuff->Clear(Rxbuff);
	if(ret != ESUCCESS) return -EIO;
	ret = pUart->Write(pUart,(unsigned char *)str,len);
	if(ret != len) return -EIO;
	
	ret = WiFiBTWaitACK("OK\r\n",100); 
	
	return ret;
}

static int WiFiBTReset(void)
{
	if(pUart == NULL) return -ENODEV;
	if(Rxbuff == NULL) return -ENODEV;
	
	char str[16] = "AT+RST\r\n";
	unsigned char len = strlen(str);
	
	int ret = Rxbuff->Clear(Rxbuff);
	if(ret != ESUCCESS) return -EIO;
	ret = pUart->Write(pUart,(unsigned char *)str,len);
	if(ret != len) return -EIO;
	
	ret = WiFiBTWaitACK("ready\r\n",2000); 
	
	return ret;
}

static int WIFIBTCloseRet(void)
{
    if(NULL == Rxbuff) return -ENODEV;
    if(NULL == pUart)   return -ENODEV;
    char str[8] = "ATE0\r\n";
    unsigned char len = strlen(str);
    // 先清空buffer
    int ret = Rxbuff->Clear(Rxbuff);
    if(ESUCCESS != ret) return ret;
    // 再发送指令
    ret = pUart->Write(pUart, (unsigned char *)str, len);
    if(len != ret) return ret;
    // 超时等待响应
    ret = WiFiBTWaitACK("OK\r\n", 100);
    return ret;
}

static int WiFiBTSetMode(unsigned char Mode)
{
	if(pUart == NULL) return -ENODEV;
	if(Rxbuff == NULL) return -ENODEV;
	
	char str[16] = {0};
	sprintf(str,"AT+WMODE=%d,0\r\n",Mode);
	unsigned char len = strlen(str);
	
	int ret = Rxbuff->Clear(Rxbuff);
	if(ret != ESUCCESS) return -EIO;
	ret = pUart->Write(pUart,(unsigned char *)str,len);
	if(ret != len) return -EIO;
	
	ret = WiFiBTWaitACK("OK\r\n",100); 
	
	return ret;
}

static int WiFiBTReceiveMode(unsigned char mode)
{
	if(pUart == NULL) return -ENODEV;
	if(Rxbuff == NULL) return -ENODEV;
	
	char str[32] = {0};
	sprintf(str,"AT+SOCKETRECVCFG=%d\r\n",mode);
	unsigned int len = strlen(str);
	
	int ret = Rxbuff->Clear(Rxbuff);
	if(ret != ESUCCESS) return -EIO;
	ret = pUart->Write(pUart,(unsigned char *)str,len);
	if(ret != len) return -EIO;
	
	ret = WiFiBTWaitACK("OK\r\n",500); 
	
	return ret;
}



static int WIFIBTDevInit(struct WIFIBTDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	pUart = UartDeviceFind("UART3");
	if(pUart == NULL) return -EIO;
	pUart->TxIrqHandler = TxIrqHandler;
	pUart->RxIrqHandler = RxIrqHandler;
	int ret = pUart->Init(pUart);
	if(ret != ESUCCESS) return -EIO;
	
	Rxbuff = RingBufferNew(sizeof(unsigned char) * 1024);
	if(Rxbuff == NULL) return -EIO;
	
	ret = WIFIBTtext();
	if(ret != ESUCCESS) return -EIO;
	ret = WiFiBTReset();
	if(ret != ESUCCESS) return -EIO;
	ret = WIFIBTCloseRet();
	if(ret != ESUCCESS) return -EIO;
	ret = WiFiBTSetMode(1);
	if(ret != ESUCCESS) return -EIO;
	ret = WiFiBTReceiveMode(0);
	if(ret != ESUCCESS) return -EIO;
	
	return ESUCCESS;
}
static int WIFIBTDevOpen(struct WIFIBTDev *ptdev,const char *username,const char *password)
{
    if(NULL == ptdev)       return -EINVAL;
    if(NULL == username)    return -EINVAL;
    if(NULL == password)    return -EINVAL;
    if(NULL == Rxbuff) return -ENODEV;
    if(NULL == pUart)   return -ENODEV;
    char str[128] = {0};
    sprintf(str, "AT+WJAP=%s,%s\r\n", username, password);
    unsigned char len = strlen(str);
    // 先清空buffer
    int ret = Rxbuff->Clear(Rxbuff);
    if(ESUCCESS != ret) return ret;
    // 再发送指令
    ret = pUart->Write(pUart, (unsigned char *)str, len);
    if(len != ret)      return ret;
    // 超时等待响应
    ret = WiFiBTWaitACK("WIFI_GOT_IP\r\n", 5000);
    if(ESUCCESS != ret) return ret;
    ptdev->dev_status = 1;  // connected
    return ESUCCESS;
	
}
static int WIFIBTDevClose(struct WIFIBTDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	return ESUCCESS;
}

static void NetNodeInsert(NetNode *ptnode)
{    
    if(NULL == gHeadNet)
    {
        gHeadNet = ptnode;
    }
    else
    {
        ptnode->next = gHeadNet;
        gHeadNet = ptnode;
    }
}
static NetNode *NetNodeFind(unsigned int port)
{    
    NetNode *ptnode = gHeadNet;
    while(NULL != ptnode)
    {
        if(ptnode->port == port)
        {
            return ptnode;
        }
        ptnode = ptnode->next;
    }
    
    return NULL;
}

static void NetNodeDelete(unsigned int port)
{    
    NetNode *ptnode = gHeadNet;
    NetNode *ptmp = ptnode;
    while(NULL != ptnode)
    {
        if(ptnode->port == port)
        {
            ptmp->next = ptnode->next;
            return;
        }
        ptmp = ptnode;
        ptnode = ptnode->next;
    }
}

static int WIFIBTDevConnect(struct WIFIBTDev *ptdev,unsigned char type,const char *ip,const int port)
{
	if(ptdev == NULL) return -EINVAL;
	if(type == NULL) return -EIO;
	if(ip == NULL) return -EIO;
	if(Rxbuff == NULL) return -EIO;
	if(pUart == NULL) return -EIO;
	if(ptdev->dev_status != 1) return -EIO;
	
	NetNode *ptMode = (NetNode *)malloc(sizeof(NetNode));
	ptMode->ip = (char *)ip;
	ptMode->port = port;
	ptMode->type = type;
	if(gHeadNet == NULL)
		ptMode->conID = 1;
	else
		ptMode->conID = ptMode->conID + 1;

	char str[128] = {0};
	sprintf(str,"AT+SOCKET=%d,%s,%d,0,%d\r\n",type,ip,port,ptMode->conID);
	unsigned int len = strlen(str);
	
	Rxbuff->Clear(Rxbuff);
	if(pUart->Write(pUart,(unsigned char *)str,len) != len) return -EIO;
	
	if(WiFiBTWaitACK("OK\r\n",500) != ESUCCESS) return -EIO;
	
	NetNodeInsert(ptMode);
	
	return ESUCCESS;
}
static int WIFIBTDevDisConnect(struct WIFIBTDev *ptdev,unsigned char port)
{
	if(ptdev == NULL) return -EINVAL;
	if(Rxbuff == NULL) return -EIO;
	if(pUart == NULL) return -EIO;
	
	NetNode *ptMode = NetNodeFind(port);
	
	char str[32] = {0};
	sprintf(str,"AT+SOCKETDEL=%d\r\n",ptMode->conID);
	unsigned int len = strlen(str);
	
	Rxbuff->Clear(Rxbuff);
	if(pUart->Write(pUart,(unsigned char *)str,len) != len) return -EIO;
	
	if(WiFiBTWaitACK("OK\r\n",500) != ESUCCESS) return -EIO;
	
	NetNodeDelete(port);
	
	return ESUCCESS;
}


static int WIFIBTDevWrite(struct WIFIBTDev *ptdev,unsigned int port,unsigned char *buf,unsigned int length)
{
	if(ptdev == NULL) return -EINVAL;
	if(buf == NULL) return -EIO;
	if(length == 0) return -EIO;
	if(Rxbuff == NULL) return -EIO;
	if(pUart == NULL) return -EIO;
	
	NetNode *ptMode = NetNodeFind(port);
	
	char str[32] = {0};
	sprintf(str,"AT+SOCKETSEND=%d,%d\r\n",ptMode->conID,length);
	unsigned int len = strlen(str);
	
	Rxbuff->Clear(Rxbuff);
	if(pUart->Write(pUart,(unsigned char *)str,len) != len) return -EIO;
	
    int ret = WiFiBTWaitACK(">", 100);
    if(ESUCCESS != ret) return ret;
    // 发送数据
    ret = pUart->Write(pUart, (unsigned char *)buf, length);
    if(len != ret)      return ret;
	
	if(WiFiBTWaitACK("OK\r\n",100) != ESUCCESS) return -EIO;
	
	return ESUCCESS;
}
static int WIFIBTRead(struct WIFIBTDev *ptdev,unsigned int port,unsigned char *buf,unsigned int length)
{
	if(ptdev == NULL) return -EINVAL;
	if(buf == NULL) return -EIO;
	if(length == 0) return -EIO;
	if(Rxbuff == NULL) return -EIO;
	if(pUart == NULL) return -EIO;
	
	NetNode *ptMode = NetNodeFind(port);
	
	char str[32] = {0};
	sprintf(str,"AT+SOCKETREAD=%d\r\n",ptMode->conID);
	unsigned int len = strlen(str);
	
	Rxbuff->Clear(Rxbuff);
	if(pUart->Write(pUart,(unsigned char *)str,len) != len) return -EIO;
	
	char Head[32] = {0}; 
	sprintf(Head,"+SOCKETREAD,%d,",ptMode->conID);
	
	unsigned int timeout = 1000;
	char fream[32] = {0};
	unsigned char i = 0;
	unsigned char stpe = 0;
	unsigned int rxlen = 0;
	
	while(timeout)
	{
		unsigned char rxchar = 0;
		int ret = Rxbuff->Read(Rxbuff ,&rxchar,1);
		if(ret != 1)
		{
			timeout--;
			mdelay(1);
			continue;
		}
		switch(stpe)
		{
			case 0 :
			{
				fream[i] = rxchar;
				i = (i + 1)%32;
				if(strstr((char *)fream,Head))
				{
					memset(fream,0,i);
					i = 0;
					stpe++;
				}
				break;
			}
			case 1 :
			{
				if(rxchar == ',')
				{
					if(length < rxlen) rxlen = length;
					stpe++;
				}
				else
				{
					rxlen = rxlen * 10 + rxchar - '0';
				}
			}
			case 2 :
			{
				if(i != rxlen)
				{
					buf[i++] = rxchar;
				}
				else
				{
					i = 0;
					stpe++;
				}
				break;				
			}
			case 3 :
			{
				fream[i] = rxchar;
				i = (i + 1)%32; 
				
				if(strstr((char *)fream,"OK\r\n"))
				{
					return rxlen;
				}
				break;
			}
			default : break;
		}
		timeout--;
		mdelay(1);
	}
	
	return -EIO;
}


