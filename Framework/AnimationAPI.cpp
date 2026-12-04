#include "Headers/AnimationAPI.h"

namespace AnimationAPI {

    VOID CALLBACK AnimTimerProc(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime) {

        RectAnimation* Data = (RectAnimation*)idEvent;

        if (!Data) {
            KillTimer(hwnd, idEvent);
            return;
        }

        if (Data->IsFinished && !Data->AnimationReturn && Data->AnimationGet != ASGF_HOVER && Data->AnimationGet != ASGF_CLICK) {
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
        BOOL AnimationReturn,
        POINT MovementPx
    ) {

        if (Struct.InitTime != 0) {
            return;
        }

        Struct.TargetWindow = Window;
        Struct.AnimatedRect = AnimatedRect;
        Struct.AnimationTime = AnimationTime;
        Struct.AnimationType = AnimationType;
        Struct.AnimationGet = AnimationGet;
        Struct.AnimationReturn = AnimationReturn;
        Struct.MovementPx = MovementPx;

        Struct.BasePos = AnimatedRect;
        Struct.LastTick = GetTickCount();
        Struct.InitTime = Struct.LastTick;
        Struct.Progress = 0.0f;
        Struct.IsRunning = FALSE;
        Struct.IsFinished = FALSE;

        if (Window) {
            SetTimer(Window, (UINT_PTR)&Struct, 16, AnimTimerProc);
        }
    }

    void SetAnimation(RectAnimation* Data, BOOL ManualStart) {

        if (!Data || Data->AnimationTime <= 0) {
            return;
        }

        DWORD Now = GetTickCount();
        DWORD DeltaTime = Now - Data->LastTick;
        Data->LastTick = Now;

        if (DeltaTime > 100) DeltaTime = 16;

        POINT Cursor = { 0 };
        GetCursorPos(&Cursor);
        if (Data->TargetWindow) {
            ScreenToClient(Data->TargetWindow, &Cursor);
        }

        BOOL IsOver = PtInRect(&Data->BasePos, Cursor) || PtInRect(&Data->AnimatedRect, Cursor);

        float TargetProgress = 0.0f;

        switch (Data->AnimationGet) {

        case ASGF_AUTO:

            if (Now - Data->InitTime >= 150) {
                if (Data->AnimationReturn && Data->IsFinished) {
                    TargetProgress = 0.0f;
                }
                else {
                    TargetProgress = 1.0f;
                }
            }
            break;

        case ASGF_HOVER:

            if (IsOver) {
                TargetProgress = 1.0f;
            }
            else {
                TargetProgress = Data->AnimationReturn ? 0.0f : (Data->IsFinished ? 1.0f : Data->Progress);
            }

            break;

        case ASGF_CLICK:

            if (IsOver && (GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
                Data->IsFinished = FALSE;
                TargetProgress = 1.0f;
            }
            else if (Data->AnimationReturn) {
                TargetProgress = 0.0f;
            }
            else {
                TargetProgress = Data->IsRunning || Data->IsFinished ? 1.0f : 0.0f;
            }
            break;

        case ASGF_MANUAL:

            if (ManualStart) {
                TargetProgress = 1.0f;
            }
            else {
                TargetProgress = Data->AnimationReturn ? 0.0f : (Data->IsFinished ? 1.0f : Data->Progress);
            }
            break;
        }

        float Step = (float)DeltaTime / (float)Data->AnimationTime;

        if (Data->Progress < TargetProgress) {
            Data->Progress += Step;
            if (Data->Progress >= TargetProgress) {
                Data->Progress = TargetProgress;
                if (Data->Progress == 1.0f) Data->IsFinished = TRUE;
            }
            Data->IsRunning = (Data->Progress != TargetProgress);
        }
        else if (Data->Progress > TargetProgress) {

            Data->Progress -= Step;

            if (Data->Progress <= TargetProgress) {
                Data->Progress = TargetProgress;

                if (Data->Progress == 0.0f) {
                    Data->IsFinished = FALSE;
                }

            }

            Data->IsRunning = (Data->Progress != TargetProgress);
        }

        else {
            Data->IsRunning = FALSE;
        }

        float Eased = 1.0f - (1.0f - Data->Progress) * (1.0f - Data->Progress);

        POINT Offset = {
            (LONG)(Data->MovementPx.x * Eased),
            (LONG)(Data->MovementPx.y * Eased)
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

        Data->AnimatedRect = Data->BasePos;
        OffsetRect(&Data->AnimatedRect, Delta.x, Delta.y);
    }

}