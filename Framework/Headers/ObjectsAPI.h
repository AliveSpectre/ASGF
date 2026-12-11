#pragma once
#include <windows.h>
#include "StartAPI.h"
#include "WindowAPI.h"

enum ASGF_MSGTYPE {

	MSG_INFO = 0,
	MSG_WARNING = 1,
	MSG_ERROR = 2

};

enum ASGF_MSGSTYLE {

	MSG_OK = 0,
	MSG_OKCANCEL = 1,
	MSG_YESNO = 2

};

enum ASGF_MSGRETURN {

	RETURN_NONE = 0,
	RETURN_OK = 1,
	RETURN_CANCEL = 2,
	RETURN_YES = 3,
	RETURN_NO = 4

};

namespace ObjectsAPI {

    class Internal {
    public:
        
        LPCWSTR Text = nullptr;
        LPCWSTR Title = nullptr;
        int Style = ASGF_MODE_DEFAULT;
        int Cause = MSG_INFO;
        int Buttons = MSG_OK;

        RECT PrimaryBtnRect = { 0, 0, 50, 30 };
        RECT SecondaryBtnRect = { 0, 0, 10, 10 };

        ASGF_MSGRETURN Result = RETURN_NONE;
        BOOL MessageRunning = TRUE;

        void CloseWith(HWND hwnd, ASGF_MSGRETURN Return);
    };

	void Message(HWND MessageOnWindow, LPCWSTR Text, LPCWSTR Title, int MessageCause);
	ASGF_MSGRETURN ASGFMessage(LPCWSTR Text, LPCWSTR Title, int Style, int Cause, int MessageButtons);

}