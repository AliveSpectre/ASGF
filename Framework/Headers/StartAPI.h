#pragma once
#include "../ASGF.h"

// ASGF WinMain:

#define WinMain int WINAPI WinMain( \
    _In_ HINSTANCE hInstance,\
    _In_opt_ HINSTANCE hPrevInstance,\
    _In_ LPSTR lpCmdLine, \
    _In_ int nCmdShow \
)

// ASGF WndProc:

#define WndProc(Name) LRESULT CALLBACK name( \
    HWND hwnd, \
    UINT uMsg, \
    WPARAM wParam, \
    LPARAM lParam \
)

// StartAPI:

namespace StartAPI {

    int ASGFStartup(ASGFToken* Token);

	void GdiStart();
	void GdiStop();

}