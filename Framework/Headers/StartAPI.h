#pragma once
#include "../ASGF.h"

// ASGF WinMain:

#define ASGFWinMain int WINAPI WinMain( \
    _In_ HINSTANCE hInstance,\
    _In_opt_ HINSTANCE hPrevInstance,\
    _In_ LPSTR lpCmdLine, \
    _In_ int nCmdShow \
)

// ASGF WndProc:

#define ASGFWndProc(Name) LRESULT CALLBACK Name( \
    HWND hwnd, \
    UINT uMsg, \
    WPARAM wParam, \
    LPARAM lParam \
)

// StartAPI:

namespace StartAPI {

	void GdiStart();
	void GdiStop();

}