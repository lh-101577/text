#ifndef __PRINTF_H
#define __PRINTF_H

#ifndef USE_PRINTF
#define USE_PRINTF  (1)
#endif /* USE_PRINTF */

#if USE_PRINTF
    #include <stdio.h>
    #define xprintf(...)    printf(__VA_ARGS__)
#else 
    #define xprintf(...)
#endif /* USE_PRINTF */

#endif /* __PRINTF_H */

