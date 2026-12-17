#include <windows.h>
#include <stdio.h>

typedef unsigned long FT_STATUS;
typedef void *FT_HANDLE;
#define EXP

static void lg(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    FILE *f = fopen("ftdi_trace.log", "a");
    if (f) { vfprintf(f, fmt, ap); fclose(f); }
    va_end(ap);
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID p) {
    if (r == DLL_PROCESS_ATTACH) lg("=== ftd2xx stub loaded ===\n");
    return TRUE;
}

EXP FT_STATUS WINAPI FT_Open(int dev, FT_HANDLE *h)            { lg("FT_Open(%d)\n", dev); *h = (FT_HANDLE)0x1234; return 0; }
EXP FT_STATUS WINAPI FT_OpenEx(void *p, DWORD f, FT_HANDLE *h)  { lg("FT_OpenEx(flags=0x%lx)\n", f); *h = (FT_HANDLE)0x1234; return 0; }
EXP FT_STATUS WINAPI FT_ListDevices(DWORD f, void *b, DWORD *n){ lg("FT_ListDevices(0x%lx)\n", f); if(b && !IsBadWritePtr(b, 16)) strcpy((char*)b,"Open DMX"); if(n && !IsBadWritePtr(n, 4)) *n=1; return 0; }
EXP FT_STATUS WINAPI FT_CreateDeviceInfoList(DWORD *n){ lg("FT_CreateDeviceInfoList()\n"); if(n && !IsBadWritePtr(n, 4)) *n=1; return 0; }
EXP FT_STATUS WINAPI FT_GetDeviceInfoList(void *d, DWORD n, void *b) { lg("FT_GetDeviceInfoList(n=%lu)\n", n); return 0; }
EXP FT_STATUS WINAPI FT_GetDeviceInfo(FT_HANDLE h, void *a, void *b, void *c, void *d, char *s) { lg("FT_GetDeviceInfo()\n"); if (s) strcpy(s, "Open DMX"); return 0; }
EXP FT_STATUS WINAPI FT_SetBaudRate(FT_HANDLE h, unsigned long b) { lg("FT_SetBaudRate(%lu)\n", b); return 0; }
EXP FT_STATUS WINAPI FT_SetDivisor(FT_HANDLE h, unsigned short d){ lg("FT_SetDivisor(%u)\n", d); return 0; }
EXP FT_STATUS WINAPI FT_SetDataCharacteristics(FT_HANDLE h, unsigned char b, unsigned char s, unsigned char p) { lg("FT_SetDataCharacteristics(bits=%u stop=%u parity=%u)\n", b, s, p); return 0; }
EXP FT_STATUS WINAPI FT_SetFlowControl(FT_HANDLE h, unsigned short f, unsigned char x, unsigned char y) { lg("FT_SetFlowControl(0x%x)\n", f); return 0; }
EXP FT_STATUS WINAPI FT_SetLatencyTimer(FT_HANDLE h, unsigned char t) { lg("FT_SetLatencyTimer(%u)\n", t); return 0; }
EXP FT_STATUS WINAPI FT_SetTimeouts(FT_HANDLE h, DWORD r, DWORD w) { lg("FT_SetTimeouts(rx=%lu tx=%lu)\n", r, w); return 0; }
EXP FT_STATUS WINAPI FT_SetBreakOn(FT_HANDLE h)                  { lg("FT_SetBreakOn()\n"); return 0; }
EXP FT_STATUS WINAPI FT_SetBreakOff(FT_HANDLE h)                 { lg("FT_SetBreakOff()\n"); return 0; }
EXP FT_STATUS WINAPI FT_Purge(FT_HANDLE h, DWORD m)               { lg("FT_Purge(mask=0x%lx)\n", m); return 0; }
EXP FT_STATUS WINAPI FT_ResetDevice(FT_HANDLE h)                { lg("FT_ResetDevice()\n"); return 0; }
EXP FT_STATUS WINAPI FT_GetStatus(FT_HANDLE h, DWORD *a, DWORD *b, DWORD *c) { lg("FT_GetStatus()\n"); return 0; }
EXP FT_STATUS WINAPI FT_Write(FT_HANDLE h, void *buf, DWORD len, DWORD *wr) {
    unsigned char *p = (unsigned char*)buf; DWORD i;
    lg("FT_Write(len=%lu, data=", len);
    for (i = 0; i < len && i < 32; i++) lg("%02x", p[i]);
    lg(")\n"); if (wr) *wr = len; return 0;
}
EXP FT_STATUS WINAPI FT_Read(FT_HANDLE h, void *buf, DWORD len, DWORD *rd) { lg("FT_Read(len=%lu)\n", len); if (rd) *rd = 0; return 0; }
EXP FT_STATUS WINAPI FT_Close(FT_HANDLE h)                       { lg("FT_Close()\n"); return 0; }
EXP FT_STATUS WINAPI FT_GetComPortNumber(FT_HANDLE h, long *n)   { lg("FT_GetComPortNumber()\n"); if (n) *n = 3; return 0; }
EXP FT_STATUS WINAPI FT_GetDriverVersion(FT_HANDLE h, DWORD *v)  { lg("FT_GetDriverVersion()\n"); if (v) *v = 0x00020000; return 0; }
EXP FT_STATUS WINAPI FT_GetLibraryVersion(DWORD *v)             { lg("FT_GetLibraryVersion()\n"); if (v) *v = 0x00030000; return 0; }
EXP FT_STATUS WINAPI FT_SetBitMode(FT_HANDLE h, unsigned char m, unsigned char e) { lg("FT_SetBitMode(mask=0x%x en=%u)\n", m, e); return 0; }
EXP FT_STATUS WINAPI FT_GetBitMode(FT_HANDLE h, unsigned char *m){ lg("FT_GetBitMode()\n"); if (m) *m = 0; return 0; }
EXP FT_STATUS WINAPI FT_SetUSBParameters(FT_HANDLE h, DWORD i, DWORD o) { lg("FT_SetUSBParameters(in=%lu out=%lu)\n", i, o); return 0; }
EXP FT_STATUS WINAPI FT_Rescan(void)                             { lg("FT_Rescan()\n"); return 0; }
EXP FT_STATUS WINAPI FT_Reload(unsigned short v, unsigned short p){ lg("FT_Reload(vid=0x%x pid=0x%x)\n", v, p); return 0; }
EXP FT_STATUS WINAPI FT_CyclePort(FT_HANDLE h)                  { lg("FT_CyclePort()\n"); return 0; }
EXP FT_STATUS WINAPI FT_SetEventNotification(FT_HANDLE h, HANDLE e, DWORD m) { lg("FT_SetEventNotification(mask=0x%lx)\n", m); return 0; }
EXP FT_STATUS WINAPI FT_SetChars(FT_HANDLE h, unsigned char e, unsigned char s, unsigned char x, unsigned char y) { lg("FT_SetChars()\n"); return 0; }
EXP FT_STATUS WINAPI FT_StopInTask(FT_HANDLE h)                  { lg("FT_StopInTask()\n"); return 0; }
EXP FT_STATUS WINAPI FT_RestartInTask(FT_HANDLE h)               { lg("FT_RestartInTask()\n"); return 0; }
EXP FT_STATUS WINAPI FT_SetDeadmanTimeout(FT_HANDLE h, DWORD t)  { lg("FT_SetDeadmanTimeout(%lu)\n", t); return 0; }
EXP FT_STATUS WINAPI FT_Erase(FT_HANDLE h)                        { lg("FT_Erase()\n"); return 0; }
EXP FT_STATUS WINAPI FT_SetResetPipeRetryCount(FT_HANDLE h, DWORD t) { lg("FT_SetResetPipeRetryCount(%lu)\n", t); return 0;}

