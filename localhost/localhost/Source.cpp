// main.cpp
#include "civetweb.h"
#include <string.h>
#include <Windows.h>

int request_handler(struct mg_connection* conn, void* cbdata) {
    const char* mainF = "<h1 style='text-align: center;'>Hello Stepler!</h1>";

    mg_printf(conn,
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: %lu\r\n\r\n%s",
        strlen(mainF), mainF);
    return 200;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow) {
    const char* options[] = {
        "listening_ports", "80",
        NULL
    };
    struct mg_callbacks callbacks = {};
    struct mg_context* ctx = mg_start(&callbacks, 0, options);
    mg_set_request_handler(ctx, "", request_handler, 0);

	BOOL e = MessageBoxW(NULL, L"Сервер запущено на порту 80.\nЕсли вы хотите посетить сайт http://stepler.com, то нажмите 'Да'", L"Інформация", MB_YESNO | MB_USERICON);

    switch (e)
    {
	case IDYES:
		ShellExecuteA(NULL, "open", "http://stepler.com", NULL, NULL, SW_SHOWNORMAL);
		MessageBoxW(NULL, L"Сервер запущено на порту 80.", L"Інформація", MB_OK | MB_ICONINFORMATION);
		break;
	case IDNO:
        exit(0);
    default:
        break;
    }

    getchar(); // Чекає на натиск клавіші
    mg_stop(ctx);
    return 0;
}
// Compile with: gcc main.cpp -o server -lm -lpthread -ldl