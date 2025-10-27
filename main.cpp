#include <codecvt>
#include <locale.h>
#include <ncurses.h>
#include "./src/Runtime.h"

using namespace lms;

std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

int GetStringWidth(const std::wstring &wstr)
{
    int width = 0;

    for (const auto &ch : wstr)
    {
        if (ch < 0x20 || ch == 0x7F)
        {
            width += 0;
        }
        else if (ch < 0x7F || (ch >= 0xFF61 && ch <= 0xFF9F))
        {
            width += 1;
        }
        else
        {
            width += 2;
        }
    }

    return width;
}

void GetOption(const std::wstring &title, const std::wstring &hint, const int &row, const int &col, char &option_selected, const std::vector<std::wstring> &menu)
{
    while (true)
    {
        clear();
        refresh();

        mvprintw(row, col, "%ls", title.c_str());
        mvprintw(LINES - 2, col, "↑↓ 切換, Enter 確認 %ls", hint.c_str());

        for (char option = 0; option < menu.size(); option++)
        {
            if (option == option_selected)
            {
                attron(A_REVERSE);
            }

            mvprintw(option + row + 2, col, "%ls%ls", menu[option].c_str(), (option == option_selected ? L" < " : L""));

            attroff(A_REVERSE);
        }

        switch (getch())
        {
        case KEY_UP:
            option_selected = (option_selected - 1 + menu.size()) % menu.size();
            break;

        case KEY_DOWN:
            option_selected = (option_selected + 1) % menu.size();
            break;

        case '\n':
            return;
        }
    }
}

void GetInput(const std::wstring &title, const std::wstring &hint, const int &row, const int &col, std::wstring &input)
{
    curs_set(1);

    while (true)
    {
        clear();
        refresh();

        mvprintw(row, col, "%ls%ls", title.c_str(), input.c_str());
        mvprintw(LINES - 2, col, "Enter 輸入完畢 %ls", hint.c_str());

        move(row, col + GetStringWidth(title + input));

        wint_t ch;
        wget_wch(stdscr, &ch);

        if (ch == L'\n')
        {
            curs_set(0);
            return;
        }
        else if (ch == KEY_BACKSPACE)
        {
            if (!input.empty())
            {
                input.pop_back();
            }
        }
        else
        {
            input += static_cast<wchar_t>(ch);
        }
    }
}

int main()
{
    Runtime &runtime = Runtime::GetInstance();

    std::string user_id = "0";

    setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    char option_selected = 0;
    char operation = 0;
    bool exit = false;

    while (runtime.IsRun() && !exit)
    {
        clear();
        refresh();

        if (operation == 0)
        {
            switch (runtime.GetUser(user_id)->GetRole())
            {
            case UserRole::GUEST:
            {
                mvprintw(1, 2, "");

                GetOption(L"歡迎使用圖書館系統。", L"", 1, 2, option_selected, {L"結束系統", L"書籍搜尋", L"帳號登入"});

                if (option_selected == 0)
                {
                    operation = 1;
                }
                else if (option_selected == 1)
                {
                    operation = 4;
                }
                else if (option_selected == 2)
                {
                    operation = 2;
                }

                break;
            }
            case UserRole::READER:
            {
                GetOption(L"目前登入讀者：" + converter.from_bytes(runtime.GetUser(user_id)->GetId()), L"", 1, 2, option_selected, {L"帳號登出", L"書籍搜尋", L"我的書房"});

                if (option_selected == 0)
                {
                    operation = 3;
                }
                else if (option_selected == 1)
                {
                    operation = 4;
                }
                else if (option_selected == 2)
                {
                    operation = 5;
                }

                break;
            }
            case UserRole::ADMIN:
            case UserRole::LIBRARIAN:
            {
                GetOption(L"目前登入管理員：" + converter.from_bytes(runtime.GetUser(user_id)->GetId()), L"", 1, 2, option_selected, {L"帳號登出", L"項目操作", L"帳號操作"});

                if (option_selected == 0)
                {
                    operation = 3;
                }
                else if (option_selected == 1)
                {
                    operation = 6;
                }
                else if (option_selected == 2)
                {
                    operation = 7;
                }

                break;
            }
            default:
            {
                exit = true;
            }
            }
        }

        if (operation == 1) // 結束系統
        {
            char quit = 0;

            GetOption(L"是否離開系統？", L"", 1, 2, quit, {L"否", L"是"});

            if (quit == 1)
            {
                exit = true;

                clear();

                mvprintw(1, 2, "系統即將關閉。");
                mvprintw(LINES - 2, 2, "請鍵入任意鍵繼續...");

                refresh();
                getch();
            }

            operation = 0;
        }
        else if (operation == 2) // 帳號登入
        {
            std::wstring _user_id;
            std::wstring _user_pw;

            bool quit = false;

            while (!quit)
            {
                char cancel = 0;

                clear();
                refresh();

                mvprintw(1, 2, "使用者帳號：%ls", _user_id.c_str());
                mvprintw(2, 2, "使用者密碼：%ls", std::wstring(_user_pw.length(), L'*').c_str());

                mvprintw(LINES - 2, 2, "X 取消登入, U 輸入帳號, P 輸入密碼, Enter 登入");

                switch (getch())
                {
                case 'x':
                {
                    GetOption(L"是否取消登入？", L"", 1, 2, cancel, {L"否", L"是"});

                    if (cancel == 1)
                    {
                        quit = true;
                    }

                    break;
                }
                case 'u':
                {
                    GetInput(L"使用者帳號：", L"", 1, 2, _user_id);

                    break;
                }
                case 'p':
                {
                    GetInput(L"使用者密碼：", L"", 1, 2, _user_pw);

                    break;
                }
                case '\n':
                {
                    if (!_user_id.empty())
                    {
                        if (runtime.GetUser(converter.to_bytes(_user_id))->IsExist())
                        {
                            user_id = converter.to_bytes(_user_id);
                            option_selected = 0;

                            clear();

                            mvprintw(1, 2, "登入成功：%s", runtime.GetUser(user_id)->GetId().c_str());
                            mvprintw(LINES - 2, 2, "請鍵入任意鍵繼續...");

                            refresh();

                            if (getch())
                            {
                                quit = true;
                            }
                        }
                        else
                        {
                            clear();

                            mvprintw(1, 2, "登入失敗，若忘記帳號密碼請洽詢櫃台，謝謝。");
                            mvprintw(LINES - 2, 2, "請鍵入任意鍵，重新輸入...");

                            refresh();
                            getch();
                        }
                    }
                }
                }
            }

            operation = 0;
        }
        else if (operation == 3) // 帳號登出
        {
            char logout = 0;

            GetOption(L"是否登出目前帳號？", L"", 1, 2, logout, {L"否", L"是"});

            if (logout == 1)
            {
                user_id = "0";
                option_selected = 0;

                clear();

                mvprintw(1, 2, "登出成功。");
                mvprintw(LINES - 2, 2, "請鍵入任意鍵繼續...");

                refresh();
                getch();
            }

            operation = 0;
        }
        else if (operation == 4) // 書籍搜尋
        {
            std::wstring keyword;

            bool quit = false;

            while (!quit)
            {
                char cancel = false;

                clear();
                refresh();

                mvprintw(1, 2, "關鍵字搜尋：%ls", keyword.c_str());
                mvprintw(LINES - 2, 2, "X 退出查詢, I 輸入關鍵字, Enter 送出查詢");

                switch (getch())
                {
                case 'x':
                {
                    GetOption(L"是否退出查詢？", L"", 1, 2, cancel, {L"否", L"是"});

                    if (cancel == 1)
                    {
                        quit = true;
                    }

                    break;
                }
                case 'i':
                {
                    GetInput(L"關鍵字搜尋：", L"", 1, 2, keyword);

                    break;
                }
                case '\n':
                {
                }
                }
            }

            operation = 0;
        }
        else if (operation == 5) // 我的書房
        {
        }
        else if (operation == 6) // 項目操作
        {
            char item_option = 0;

            GetOption(L"請選擇操作？", L"", 1, 2, item_option, {L"回上一頁", L"項目清單", L"項目出借", L"項目歸還"});

            if (item_option == 0)
            {
                operation = 0;
            }
            else if (item_option == 1)
            {
            }
            else if (item_option == 2)
            {
                std::wstring _user_id;
                std::wstring _item_id;

                bool quit = false;

                while (!quit)
                {
                    clear();
                    refresh();

                    mvprintw(1, 2, "借閱者帳號：%ls", _user_id.c_str());
                    mvprintw(2, 2, "項目序列號：%ls", _item_id.c_str());

                    mvprintw(LINES - 2, 2, "X 回上一頁, U 輸入借閱者帳號, I 輸入項目序列號, Enter 執行");

                    switch (getch())
                    {
                    case 'x':
                    {
                        quit = true;

                        break;
                    }
                    case 'u':
                    {
                        GetInput(L"借閱者帳號：", L"", 1, 2, _user_id);

                        break;
                    }
                    case 'i':
                    {
                        GetInput(L"項目序列號：", L"", 1, 2, _item_id);

                        break;
                    }
                    case '\n':
                    {
                        if (!_user_id.empty() && !_item_id.empty())
                        {
                            clear();

                            mvprintw(1, 2, "借閱 %s｜狀態碼：%hu", converter.to_bytes(_item_id).c_str(), runtime.Borrow(runtime.GetUser(converter.to_bytes(_user_id)), runtime.GetItem(converter.to_bytes(_item_id))));

                            mvprintw(LINES - 2, 2, "請鍵入任意鍵繼續...");

                            _item_id.clear();

                            refresh();
                            getch();
                        }
                    }
                    }
                }
            }
            else if (item_option == 3)
            {
                std::wstring _item_id;

                bool quit = false;

                while (!quit)
                {
                    clear();
                    refresh();

                    mvprintw(1, 2, "項目序列號：%ls", _item_id.c_str());
                    mvprintw(LINES - 2, 2, "X 回上一頁, I 輸入序列號, Enter 執行");

                    switch (getch())
                    {
                    case 'x':
                    {
                        quit = true;

                        break;
                    }
                    case 'i':
                    {
                        GetInput(L"項目序列號：", L"", 1, 2, _item_id);

                        break;
                    }
                    case '\n':
                    {
                        if (!_item_id.empty())
                        {
                            clear();

                            mvprintw(1, 2, "歸還 %s｜狀態碼：%hu", converter.to_bytes(_item_id).c_str(), runtime.Payback(runtime.GetItem(converter.to_bytes(_item_id))));

                            mvprintw(LINES - 2, 2, "請鍵入任意鍵繼續...");

                            _item_id.clear();

                            refresh();
                            getch();
                        }
                    }
                    }
                }
            }
        }
        else if (operation == 7) // 帳號操作
        {
            char account_option = 0;

            GetOption(L"請選擇操作？", L"", 1, 2, account_option, {L"回上一頁", L"帳號清單", L"帳號維護"});

            if (account_option == 0)
            {
            }
            else if (account_option == 1)
            {
            }
            else if (account_option == 2)
            {
            }
        }
        else
        {
            operation = 0;
        }
    }

    endwin();

    return 0;
}
