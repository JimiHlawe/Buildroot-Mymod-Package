
# Buildroot Mymod Package

A simple kernel module package for Raspberry Pi 5.

Version 1.0

Added open and release operations and statistics.

Version 1.1

Added read and write operations with a memory buffer.
The offset is updated after reading and writing.
Added test_read.c and test_write.c.

Version 1.2

Added ioctl commands to get and clear statistics.
Added a shared header file and test_ioctl.c.

Build:

```
make mymod-dirclean
make mymod
```

The module and all test programs compiled successfully.
