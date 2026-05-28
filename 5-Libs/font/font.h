#ifndef __FONT_H
#define __FONT_H

unsigned char *GetASCIIBuffer(const char c);
void ShowCharacter(const char c, unsigned short x, unsigned short y, unsigned short color);
void ShowChineseHalf(unsigned char *buf, unsigned short x, unsigned short y, unsigned short color);
void ShowStringEN(const char *str, unsigned short x, unsigned short y, unsigned short color);


#endif /* __FONT_H */

