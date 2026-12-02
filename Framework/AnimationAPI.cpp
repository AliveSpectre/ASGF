#include "Headers/AnimationAPI.h"

namespace AnimationAPI {

    VOID CALLBACK AnimTimerProc(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime) {
        RectAnimation* Data = (RectAnimation*)idEvent;
        if (!Data || (!Data->IsRunning && Data->IsFinished)) {
            KillTimer(hwnd, idEvent);
            return;
        }

        InvalidateRect(hwnd, NULL, TRUE);
    }

    void FillAnimationData(
        RectAnimation& Struct,
        HWND Window,
        RECT AnimatedRect,
        int AnimationTime,
        int AnimationType,
        int AnimationGet,
        POINT MovementPx
    ) {

        if (Struct.IsRunning || Struct.IsFinished || Struct.InitTime != 0) return;

        Struct.TargetWindow = Window;
        Struct.AnimatedRect = AnimatedRect;
        Struct.AnimationTime = AnimationTime;
        Struct.AnimationType = AnimationType;
        Struct.AnimationGet = AnimationGet;
        Struct.MovementPx = MovementPx;

        Struct.StartPos = AnimatedRect;
        Struct.StartTime = 0;
        Struct.InitTime = GetTickCount();
        Struct.IsRunning = FALSE;
        Struct.IsFinished = FALSE;

        if (Window && (AnimationGet == ASGF_AUTO || AnimationGet == ASGF_HOVER || AnimationGet == ASGF_CLICK)) {
            SetTimer(Window, (UINT_PTR)&Struct, 16, AnimTimerProc);
        }
    }

    void SetAnimation(RectAnimation* Data, BOOL ManualStart) {
        if (!Data || Data->AnimationTime <= 0 || Data->IsFinished) return;

        DWORD Now = GetTickCount();

        if (!Data->IsRunning) {
            BOOL ShouldStart = FALSE;

            POINT Cursor = { 0 };
            GetCursorPos(&Cursor);
            if (Data->TargetWindow) {
                ScreenToClient(Data->TargetWindow, &Cursor);
            }
            BOOL IsOver = PtInRect(&Data->AnimatedRect, Cursor);

            switch (Data->AnimationGet) {

            case ASGF_AUTO:
      
                if (Now - Data->InitTime >= 150) {
                    ShouldStart = TRUE;
                }

                break;

            case ASGF_HOVER:
                if (IsOver) {
                    ShouldStart = TRUE;
                }

                break;

            case ASGF_CLICK:
                if (IsOver && (GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
                    ShouldStart = TRUE;
                }

                break;

            case ASGF_MANUAL:
                if (ManualStart) {
                    ShouldStart = TRUE;
                    if (Data->TargetWindow) {
                        SetTimer(Data->TargetWindow, (UINT_PTR)Data, 16, AnimTimerProc);
                    }
                }

                break;
            }

            if (!ShouldStart) {
                return;
            }

            Data->StartTime = Now;
            Data->StartPos = Data->AnimatedRect;
            Data->IsRunning = TRUE;
            return;
        }

        DWORD Elapsed = Now - Data->StartTime;
        float Progress = (float)Elapsed / (float)Data->AnimationTime;

        if (Progress >= 1.0f) {
            Progress = 1.0f;
            Data->IsRunning = FALSE;
            Data->IsFinished = TRUE;
            if (Data->TargetWindow) {
                KillTimer(Data->TargetWindow, (UINT_PTR)Data);
            }
        }

        Progress = 1.0f - (1.0f - Progress) * (1.0f - Progress);

        POINT Offset = {
            (LONG)(Data->MovementPx.x * Progress),
            (LONG)(Data->MovementPx.y * Progress)
        };

        POINT Delta = { 0, 0 };

        switch (Data->AnimationType) {

        case ASGF_BOTTOM: Delta.y = Offset.y; break;
        case ASGF_TOP: Delta.y = -Offset.y; break;
        case ASGF_BOTTOMRIGHT: Delta.x = Offset.x; Delta.y = Offset.y; break;
        case ASGF_BOTTOMLEFT: Delta.x = -Offset.x; Delta.y = Offset.y; break;
        case ASGF_TOPRIGHT: Delta.x = Offset.x; Delta.y = -Offset.y; break;
        case ASGF_TOPLEFT: Delta.x = -Offset.x; Delta.y = -Offset.y; break;

        }

        Data->AnimatedRect = Data->StartPos;
        OffsetRect(&Data->AnimatedRect, Delta.x, Delta.y);

    }

}