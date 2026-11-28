#ifndef MYMOD_H
#define MYMOD_H

#include <linux/ioctl.h>

// Statistics
struct my_stats {
    int opens;
    int closes;
};

// IOCTL commands
#define MYTYPE 'm'
#define MY_STATSGET _IOR(MYTYPE, 1, struct my_stats)
#define MY_STATSCLR _IO(MYTYPE, 2)

#endif
