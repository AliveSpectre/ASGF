#include "Headers/ObjectsAPI.h"

namespace ObjectsAPI {
	
    ASGFWndProc(ASGFMessageProc) {

        ObjectsAPI::Internal* PointerState = reinterpret_cast<ObjectsAPI::Internal*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

        switch (uMsg) {

        case WM_NCCREATE: {
            CREATESTRUCTW* pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pCreate->lpCreateParams));
            return DefWindowProcW(hwnd, uMsg, wParam, lParam);
        }

        case WM_PAINT: {
            PAINTSTRUCT Paint;
            HDC hdc = BeginPaint(hwnd, &Paint);

            if (PointerState) {

                RECT clientRect;
                GetClientRect(hwnd, &clientRect);

                int BtnW = PointerState->PrimaryBtnRect.right - PointerState->PrimaryBtnRect.left;
                int BtnH = PointerState->PrimaryBtnRect.bottom - PointerState->PrimaryBtnRect.top;
                int Margin = 12;

                SetBkMode(hdc, TRANSPARENT);
                SetTextColor(hdc, RGB(255, 255, 255));

                if (PointerState->Buttons == MSG_OK) {

                    POINT WindowSizes = MathAPI::WindowMath::CalculateWindowCenter(hwnd);

                    SIZE textSize = { 0 };
                    GetTextExtentPoint32W(hdc, PointerState->Text, lstrlenW(PointerState->Text), &textSize);

                    int textX = WindowSizes.x - (textSize.cx / 2);
                    int textY = WindowSizes.y - (textSize.cy / 2);

                    CustomAPI::TextAPI::WindowText(hdc, textX, textY, PointerState->Text);

                    PointerState->PrimaryBtnRect = { 0, 0, BtnW, BtnH };
                    OffsetRect(&PointerState->PrimaryBtnRect, clientRect.right - Margin - BtnW, clientRect.bottom - Margin - BtnH);

                    CustomAPI::RectAPI::DrawTransparentRect(hdc, PointerState->PrimaryBtnRect, RGB(255, 255, 255), 100, 30);
                    CustomAPI::TextAPI::RectCenteredText(hdc, PointerState->PrimaryBtnRect, L"OK");

                }

                else if (PointerState->Buttons == MSG_OKCANCEL) {

                    

                }

            }

            EndPaint(hwnd, &Paint);
            return 0;
        }

        case WM_LBUTTONUP: {

            if (!PointerState) {
                return 0;
            }

            POINT Click = { LOWORD(lParam), HIWORD(lParam) };

            if (PtInRect(&PointerState->PrimaryBtnRect, Click)) {
                ASGF_MSGRETURN Return = (PointerState->Buttons == MSG_YESNO) ? RETURN_YES : RETURN_OK;
                PointerState->CloseWith(hwnd, Return);
            }

            else if (PointerState->Buttons != MSG_OK && PtInRect(&PointerState->SecondaryBtnRect, Click)) {
                ASGF_MSGRETURN Return = (PointerState->Buttons == MSG_YESNO) ? RETURN_NO : RETURN_CANCEL;
                PointerState->CloseWith(hwnd, Return);
            }

            return 0;
        }

        case WM_CLOSE: {

            if (PointerState) {
                PointerState->CloseWith(hwnd, RETURN_NONE);
            }

            else {
                DestroyWindow(hwnd);
            }

            return 0;
            }

        }

        return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }

	ASGF_MSGRETURN ASGFMessage(LPCWSTR Text, LPCWSTR Title, int Style, int Cause, int MessageButtons) {
        
        HWND MainWindow = GetActiveWindow();
        BOOL WasWindowEnabled = FALSE;

        if (MainWindow && IsWindowEnabled(MainWindow)) {
            EnableWindow(MainWindow, FALSE);
            WasWindowEnabled = TRUE;
        }

        POINT DisplayCenter = MathAPI::ServiceMath::CalculateDisplayCenter();
        int WindowX = 300, WindowY = 200;
        DisplayCenter.x -= WindowX / 2;
        DisplayCenter.y -= WindowY / 2;

        Internal State;
        State.Text = Text;
        State.Title = Title;
        State.Style = Style;
        State.Cause = Cause;
        State.Buttons = MessageButtons;

        HBRUSH Background = NULL;

        if (Cause == MSG_INFO && Style == ASGF_MODE_DARK) {
            Background = CustomAPI::ColorAPI::CreateBrush(RGB(0, 0, 0));
        }
        else if (Cause == MSG_INFO) {
            Background = CustomAPI::ColorAPI::CreateBrush(RGB(255, 255, 255));
        }
        else if (Cause == MSG_WARNING) {
            Background = CustomAPI::ColorAPI::CreateBrush(RGB(252, 186, 3));
        }
        else if (Cause == MSG_ERROR) {
            Background = CustomAPI::ColorAPI::CreateBrush(RGB(181, 7, 7));
        }
        else {
            Background = CustomAPI::ColorAPI::CreateBrush(RGB(0, 0, 0));
        }

		WNDCLASSEX LocalData = { 0 };
        WindowAPI::ClassRegistration(LocalData, L"ASGFMessage", ASGFMessageProc, NULL, Background, IDC_ARROW, NULL, NULL, CS_HREDRAW | CS_VREDRAW);
        Container MessageWindow = WindowAPI::FillContainer(WS_EX_TOPMOST, LocalData.lpszClassName, Title, WS_OVERLAPPEDWINDOW | WS_CAPTION, DisplayCenter.x, DisplayCenter.y, WindowX, WindowY, NULL, NULL, NULL, &State);
        HWND hwnd = MessageWindow.ContainerWindow();

        if (!hwnd) {
            if (WasWindowEnabled) EnableWindow(MainWindow, TRUE);
            return RETURN_NONE;
        }

        if (Style == ASGF_MODE_DARK) {
            CustomAPI::WindowDesignAPI::SetWindowMode(hwnd, RGB(0, 0, 0), 3);
        }

        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);

        MSG msg;
        while (State.MessageRunning && GetMessageW(&msg, NULL, 0, 0)) {

            if (msg.message == WM_QUIT) {
                PostQuitMessage(static_cast<int>(msg.wParam));
                break;
            }

            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (WasWindowEnabled && IsWindow(MainWindow)) {
            EnableWindow(MainWindow, TRUE);
            SetForegroundWindow(MainWindow);
        }

        return State.Result;

	}

	void Message(HWND MessageOnWindow, LPCWSTR Text, LPCWSTR Title, int MessageCause) {
		MessageBox(MessageOnWindow, Text, Title, MessageCause);
	}

	void Internal::CloseWith(HWND hwnd, ASGF_MSGRETURN Return) {
		this->Result = Return;
		this->MessageRunning = FALSE;
		DestroyWindow(hwnd);
	}

}