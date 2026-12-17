#include <windows.h>
#include <stdio.h>

#define EXP

static void lg(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    FILE *f = fopen("ftdi_trace.log", "a");
    if (f) { vfprintf(f, fmt, ap); fclose(f); }
    va_end(ap);
}

static int bad(HANDLE h) { return h == NULL || h == INVALID_HANDLE_VALUE; }

EXP BOOL WINAPI FT_W32_ClearCommError(HANDLE h, DWORD *e, COMSTAT *s) {
    lg("FT_W32_ClearCommError(h=%p)\n", h);
    if (bad(h)) return FALSE;
    return ClearCommError(h, e, s);
}
EXP BOOL WINAPI FT_W32_CloseHandle(HANDLE h) {
    lg("FT_W32_CloseHandle(h=%p)\n", h);
    if (bad(h)) return TRUE;
    return CloseHandle(h);
}
EXP BOOL WINAPI FT_W32_GetCommModemStatus(HANDLE h, DWORD *m) {
    lg("FT_W32_GetCommModemStatus(h=%p m=%p)\n", h, m);
    if (bad(h)) return FALSE;
    return GetCommModemStatus(h, m);
}
EXP BOOL WINAPI FT_W32_GetCommTimeouts(HANDLE h, COMMTIMEOUTS *t) {
    lg("FT_W32_GetCommTimeouts(h=%p)\n", h);
    if (bad(h) || !t) return FALSE;
    return GetCommTimeouts(h, t);
}
EXP BOOL WINAPI FT_W32_GetOverlappedResult(HANDLE h, OVERLAPPED *o, DWORD *n, BOOL w) {
    lg("FT_W32_GetOverlappedResult(h=%p o=%p n=%p wait=%d)\n", h, o, n, w);
    if (bad(h) || !o) return FALSE;
    return GetOverlappedResult(h, o, n, w);
}
EXP BOOL WINAPI FT_W32_SetCommBreak(HANDLE h) {
    lg("FT_W32_SetCommBreak(h=%p)\n", h);
    if (bad(h)) return FALSE;
    return EscapeCommFunction(h, SETBREAK);
}
EXP BOOL WINAPI FT_W32_ClearCommBreak(HANDLE h) {
    lg("FT_W32_ClearCommBreak(h=%p)\n", h);
    if (bad(h)) return FALSE;
    return EscapeCommFunction(h, CLRBREAK);
}
EXP BOOL WINAPI FT_W32_SetCommMask(HANDLE h, DWORD m) {
    lg("FT_W32_SetCommMask(h=%p mask=0x%lx)\n", h, m);
    if (bad(h)) return FALSE;
    return SetCommMask(h, m);
}
EXP BOOL WINAPI FT_W32_SetCommTimeouts(HANDLE h, COMMTIMEOUTS *t) {
    lg("FT_W32_SetCommTimeouts(h=%p rxMult=%lu rxConst=%lu)\n", h, t?t->ReadTotalTimeoutMultiplier:0, t?t->ReadTotalTimeoutConstant:0);
    if (bad(h) || !t) return FALSE;
    return SetCommTimeouts(h, t);
}
EXP BOOL WINAPI FT_W32_EscapeCommFunction(HANDLE h, DWORD f) {
    lg("FT_W32_EscapeCommFunction(h=%p func=%lu)\n", h, f);
    if (bad(h)) return FALSE;
    return EscapeCommFunction(h, f);
}
static HANDLE g_dmx_mutex;

EXP HANDLE WINAPI FT_W32_CreateFile(char *n, DWORD a, DWORD s, void *sa, DWORD c, DWORD f, HANDLE t) {
    HANDLE m = CreateMutexA(NULL, TRUE, "Global\\ArtemisDMX");
    if (m && GetLastError() == ERROR_ALREADY_EXISTS) {
        lg("FT_W32_CreateFile(%s) -> Global\\ArtemisDMX held by another instance\n", n?n:"?");
        CloseHandle(m);
        return INVALID_HANDLE_VALUE;
    }
    g_dmx_mutex = m;
    lg("FT_W32_CreateFile(%s) -> \\\\.\\COM1\n", n?n:"?");
    return CreateFileA("\\\\.\\COM1", a, s, sa, c, f, t);
}
EXP BOOL WINAPI FT_W32_ReadFile(HANDLE h, void *b, DWORD n, DWORD *r, void *o) {
    lg("FT_W32_ReadFile(h=%p len=%lu)\n", h, n);
    if (bad(h)) { if(r && (unsigned long)r > 0xFFFF) *r=0; return FALSE; }
    return ReadFile(h, b, n, r, o);
}
EXP BOOL WINAPI FT_W32_WriteFile(HANDLE h, void *b, DWORD n, DWORD *w, void *o) {
    lg("FT_W32_WriteFile(h=%p len=%lu)\n", h, n);
    if (bad(h)) { if(w && (unsigned long)w > 0xFFFF) *w=0; return FALSE; }
    return WriteFile(h, b, n, w, o);
}
EXP BOOL WINAPI FT_W32_PurgeComm(HANDLE h, DWORD m) {
    lg("FT_W32_PurgeComm(h=%p mask=0x%lx)\n", h, m);
    if (bad(h)) return FALSE;
    return PurgeComm(h, m);
}
EXP BOOL WINAPI FT_W32_SetCommState(HANDLE h, DCB *d) {
    lg("FT_W32_SetCommState(h=%p baud=%lu)\n", h, d?d->BaudRate:0);
    if (bad(h) || !d) return FALSE;
    return SetCommState(h, d);
}
EXP BOOL WINAPI FT_W32_GetCommState(HANDLE h, DCB *d) {
    if (bad(h) || !d) return FALSE;
    return GetCommState(h, d);
}
EXP BOOL WINAPI FT_W32_SetupComm(HANDLE h, DWORD i, DWORD o) {
    if (bad(h)) return FALSE;
    return SetupComm(h, i, o);
}
EXP BOOL WINAPI FT_W32_WaitCommEvent(HANDLE h, DWORD *e, OVERLAPPED *o) {
    lg("FT_W32_WaitCommEvent(h=%p)\n", h);
    if (bad(h)) return FALSE;
    return WaitCommEvent(h, e, o);
}
EXP DWORD WINAPI FT_W32_GetLastError(HANDLE h) { return GetLastError(); }
