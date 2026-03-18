/* Minimal configuration for ESP-IDF component build.
 * This configuration only enables the 1D decoding path.
 */
#ifndef _ZBAR_CONFIG_H_
#define _ZBAR_CONFIG_H_

/* Symbology selection */
#define ENABLE_CODE128 1
#define ENABLE_CODE93 1
#define ENABLE_CODE39 1
#define ENABLE_CODABAR 1
#define ENABLE_DATABAR 1
#define ENABLE_EAN 1
#define ENABLE_I25 1
#undef ENABLE_PDF417
#undef ENABLE_QRCODE

/* Header/function availability */
#define HAVE_INTTYPES_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_STRINGS_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UINTPTR_T 1
#define HAVE_UNISTD_H 1
#define HAVE_MEMSET 1

#undef HAVE_DLFCN_H
#undef HAVE_FCNTL_H
#undef HAVE_FEATURES_H
#undef HAVE_GETPAGESIZE
#undef HAVE_ICONV
#undef HAVE_JPEGLIB_H
#undef HAVE_LIBJPEG
#undef HAVE_LIBPTHREAD
#undef HAVE_LINUX_VIDEODEV2_H
#undef HAVE_LINUX_VIDEODEV_H
#undef HAVE_MEMORY_H
#undef HAVE_MMAP
#undef HAVE_POLL_H
#undef HAVE_PTHREAD_H
#undef HAVE_SETENV
#undef HAVE_SYS_IOCTL_H
#undef HAVE_SYS_IPC_H
#undef HAVE_SYS_MMAN_H
#undef HAVE_SYS_SHM_H
#undef HAVE_VFW_H
#undef HAVE_X11_EXTENSIONS_XSHM_H
#undef HAVE_X11_EXTENSIONS_XVLIB_H

/* Package metadata */
#define PACKAGE "zbar"
#define PACKAGE_BUGREPORT "spadix@users.sourceforge.net"
#define PACKAGE_NAME "zbar"
#define PACKAGE_STRING "zbar 0.10"
#define PACKAGE_TARNAME "zbar"
#define PACKAGE_VERSION "0.10"
#define VERSION "0.10"

/* Version numbers */
#define LIB_VERSION_MAJOR 0
#define LIB_VERSION_MINOR 2
#define LIB_VERSION_REVISION 0
#define ZBAR_VERSION_MAJOR 0
#define ZBAR_VERSION_MINOR 10

/* Platform characteristics */
#define STDC_HEADERS 1
#define X_DISPLAY_MISSING 1

/* Optional compatibility placeholders */
#undef HAVE_ATEXIT
#undef ICONV_CONST
#undef LT_OBJDIR
#undef NO_MINUS_C_MINUS_O
#undef _UINT32_T
#undef _UINT8_T
#undef _WIN32_WINNT
#undef __USE_UNIX98

#ifndef __cplusplus
#undef inline
#endif

#undef const
#undef int32_t
#undef uint32_t
#undef uint8_t

#endif /* _ZBAR_CONFIG_H_ */
