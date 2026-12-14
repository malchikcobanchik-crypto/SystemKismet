#include <iostream>
#include <windows.h>
#include <string>

using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    string last_clip = "";
    string history[100];
    int history_count = 0;
    cout << "Копируйте текст (Ctrl+C). Для выхода закройте окно." << endl;

    while (true) {
        Sleep(1000);
        if (!IsClipboardFormatAvailable(CF_TEXT)) continue;
        if (!OpenClipboard(NULL)) continue;
        HANDLE hData = GetClipboardData(CF_TEXT);
        if (hData == NULL) {
            CloseClipboard();
            continue;
        }
        char* pszData = (char*)GlobalLock(hData);

        if (pszData != NULL) {
            string current_text(pszData);
            GlobalUnlock(hData);
            if (current_text != last_clip && !current_text.empty()) {
                last_clip = current_text;

                if (history_count < 100) {
                    history[history_count] = last_clip;
                    history_count++;
                }

                cout << "\n[Скопировано]: " << last_clip << endl;
                cout << "Всего в истории: " << history_count << endl;
            }
        }
        CloseClipboard();
    }

    return 0;
}