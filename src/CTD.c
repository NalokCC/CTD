#include <windows.h>
#include <windowsx.h>
#include <stdio.h>

LRESULT CALLBACK mainWindowProcedure(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
		case WM_PAINT: {
			PAINTSTRUCT ps;
			HDC hdc = BeginPaint(hwnd, &ps);
			FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW +1));

			RECT clientRect;
			GetClientRect(hwnd, &clientRect);
			int yBorder, xBorder;
			yBorder = clientRect.bottom / 3;
			xBorder = clientRect.right / 3;

			Rectangle(hdc, xBorder, yBorder, xBorder * 2, yBorder * 2);

			EndPaint(hwnd, &ps);
			return 0;
		}
		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE prevInstace, LPSTR lpCmdLine, int nCmdShow) {
	const char mainWindowClassName[] = "main";

	WNDCLASS windowClass = {0};
	windowClass.lpfnWndProc = mainWindowProcedure;
	windowClass.hInstance = hInstance;
	windowClass.lpszClassName = mainWindowClassName;
	windowClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	RegisterClass(&windowClass);

	HWND hwnd = CreateWindowEx(
			0,
			mainWindowClassName,
			"test window",
			WS_OVERLAPPEDWINDOW,
			CW_USEDEFAULT, CW_USEDEFAULT,
			400, 200, 
			NULL, 
			NULL,
			hInstance,
			NULL
		);
	ShowWindow(hwnd, nCmdShow);

	MSG msg = {0};
	while(GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return 0;
}
