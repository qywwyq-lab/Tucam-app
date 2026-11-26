#ifndef TUCOMMONDEF_H
#define TUCOMMONDEF_H
#include <stdio.h>

//Multi-camera display version
#define MULTI_CAM   1

#ifdef _WIN32
//#define DEB_PRINT(fmt,...) { printf("[ %s ]-%d: " fmt "\n",__FUNCTION__,__LINE__,##__VA_ARGS__)
#define DEB_PRINT(fmt,...) {char dbgMsg[1024] = {0}; sprintf_s(dbgMsg, "[ %s ]- %d: " fmt "\n",__FUNCTION__,__LINE__,##__VA_ARGS__); OutputDebugStringA(dbgMsg);}
#else
#define DEB_PRINT(fmt, args...) {printf("[ %s ]-%d: " fmt "\n",__FUNCTION__,__LINE__,##args); fflush(stdout);}
//#define TUDBG_PRINTF(format, args...)   {printf("" format "", ##args); fflush(stdout);}
#endif

#define FL_20BW_PID             0xE40D                   // FL20BW
#define DHYANA_400BSIV2_PID     0xE408                   // Dhyana400BSIV2
#define DHYANA_D95V2_PID        0xE40F                   // Dhyana95V2.0
#define DHYANA_401D_PID         0xE005                   // Dhyana401D
#define DHYANA_401DCX45         0x6804                   // Dhyana40DCX45
#define DHYANA_D4040            0xE40E                   // Dhyana4040

#define CXP_PID_ADDRESS         0x80000                 // CXP Camera PID Address
#define DHYANA_9KTDI_PID        0xE415                  // sCMOS 9KTDI
#define DHYANA_9KTDIPro_PID     0xE421                  // sCMOS 9KTDIV2
#define DHYANA_2100_PID         0xE41A                  // sCMOS 2100
#define DHYANA_16KTDI_PID       0xE429                  // sCMOS 16KTDI
#define DHYANA_8KTDI_PID        0xE42A                  // sCMOS 8KTDI
#define DHYANA_XF9KTDI_PID      0xE427                  // sCMOS XF9KTDI

#define MAKETAG(a,b,c,d) (a | (b << 8) | (c << 16) | (d << 24))
#define TAB_OFFSET              6

#define TU_VEN_ADDRESS     0x2000
#define TU_Model_ADDRESS   0x2020
#define TU_VER_ADDRESS     0x2070
#define TU_SN_ADDRESS      0x20B0

#define CXP_ADDR_PRNUMemCtr					0x001142D4
#define CXP_ADDR_PRNUMemWrDat				0x001142D8
#define CXP_ADDR_PRNUMemRdDat				0x001142DC
#define CXP_ADDR_DSNUMemCtr					0x00115214
#define CXP_ADDR_DSNUMemWrDat				0x00115218
#define CXP_ADDR_DSNUMemRdDat				0x0011521C
#define PRNUDATASIZE 10240*2


#endif // TUCOMMONDEF_H
