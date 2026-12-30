// Win32 Explorer file drag-and-drop bridge for Bigma (`WM_DROPFILES` -> `EV_HOTKEY` wakeup).
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern void *blood_win_hwnd_for_host(uint64_t host);
extern uint64_t blood_ui_post_event(uint64_t host, uint64_t kind, uint64_t mods, int64_t a, int64_t b);

#define BIGMA_DROP_HOTKEY_ID 777LL
#define BIGMA_EV_HOTKEY      11uLL
#define BIGMA_MAX_PATH_UTF8  8192u

#ifndef WM_COPYGLOBALDATA
#define WM_COPYGLOBALDATA 0x0049u
#endif

static SRWLOCK g_drop_lock = SRWLOCK_INIT;
static uint8_t g_drop_utf8[BIGMA_MAX_PATH_UTF8];
static size_t  g_drop_len = 0u;

static LRESULT CALLBACK bigma_drop_subclass_proc(
    HWND hwnd,
    UINT msg,
    WPARAM wp,
    LPARAM lp,
    UINT_PTR subclass_id,
    DWORD_PTR ref_data
) {
    (void)subclass_id;
    if (msg == WM_DROPFILES) {
        HDROP hdrop = (HDROP)wp;
        UINT count = DragQueryFileW(hdrop, 0xFFFFFFFFu, NULL, 0u);
        if (count > 0u) {
            UINT wlen = DragQueryFileW(hdrop, 0u, NULL, 0u);
            if (wlen > 0u && wlen < 32768u) {
                wchar_t *wbuf = (wchar_t *)calloc((size_t)wlen + 1u, sizeof(wchar_t));
                if (wbuf != NULL) {
                    UINT got = DragQueryFileW(hdrop, 0u, wbuf, wlen + 1u);
                    if (got > 0u) {
                        int need = WideCharToMultiByte(CP_UTF8, 0, wbuf, (int)got, NULL, 0, NULL, NULL);
                        if (need > 0 && (size_t)need < BIGMA_MAX_PATH_UTF8) {
                            AcquireSRWLockExclusive(&g_drop_lock);
                            int written = WideCharToMultiByte(
                                CP_UTF8, 0, wbuf, (int)got,
                                (char *)g_drop_utf8, (int)BIGMA_MAX_PATH_UTF8,
                                NULL, NULL
                            );
                            if (written > 0) {
                                g_drop_len = (size_t)written;
                            }
                            ReleaseSRWLockExclusive(&g_drop_lock);
                            uint64_t host = (uint64_t)ref_data;
                            if (host != 0uLL) {
                                (void)blood_ui_post_event(host, BIGMA_EV_HOTKEY, 0uLL, BIGMA_DROP_HOTKEY_ID, 0LL);
                            }
                        }
                    }
                    free(wbuf);
                }
            }
        }
        DragFinish(hdrop);
        SetForegroundWindow(hwnd);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        (void)RemoveWindowSubclass(hwnd, bigma_drop_subclass_proc, subclass_id);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

uint32_t bigma_win_install_drop(uint64_t host) {
    if (host == 0uLL) return 0u;
    HWND hwnd = (HWND)blood_win_hwnd_for_host(host);
    if (hwnd == NULL) return 0u;

    DragAcceptFiles(hwnd, TRUE);
    // Allow Explorer file drops even if process runs elevated under UAC.
    (void)ChangeWindowMessageFilterEx(hwnd, WM_DROPFILES, MSGFLT_ALLOW, NULL);
    (void)ChangeWindowMessageFilterEx(hwnd, WM_COPYDATA, MSGFLT_ALLOW, NULL);
    (void)ChangeWindowMessageFilterEx(hwnd, WM_COPYGLOBALDATA, MSGFLT_ALLOW, NULL);

    if (!SetWindowSubclass(hwnd, bigma_drop_subclass_proc, 1u, (DWORD_PTR)host)) {
        return 0u;
    }
    return 1u;
}

uint64_t bigma_win_take_drop(uint8_t *out, size_t out_cap) {
    if (out == NULL || out_cap == 0u) return 0uLL;
    uint64_t copied = 0uLL;
    AcquireSRWLockExclusive(&g_drop_lock);
    if (g_drop_len > 0u && g_drop_len <= out_cap) {
        memcpy(out, g_drop_utf8, g_drop_len);
        copied = (uint64_t)g_drop_len;
        g_drop_len = 0u;
    }
    ReleaseSRWLockExclusive(&g_drop_lock);
    return copied;
}
