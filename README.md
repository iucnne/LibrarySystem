# 圖書館管理系統（Library Management System）

這是一個以 C++ 實作、透過 ncurses 終端介面操作的圖書館管理系統。系統以 JSON 格式儲存資料，支援多角色登入、館藏借還與預約、逾期檢查、紀錄寫入等功能，適合用於展示物件導向設計與檔案式資料庫的整合方式。

## 功能特色
- **多角色支援**：區分訪客、讀者、館員與管理員，提供對應的操作選單。
- **借閱流程管理**：借閱、歸還、預約流程皆有狀態碼回傳，便於除錯或前端整合。
- **逾期檢查機制**：啟動時自動巡檢借閱／預約／停權紀錄，並更新使用者與館藏狀態。
- **檔案式資料庫**：利用 `db/` 目錄中的 JSON 檔案描述館藏、使用者與各種紀錄。
- **運行紀錄**：系統透過 `log/` 目錄每日寫入運行紀錄，利於追蹤。

## 目錄結構
```text
專題/
├── CMakeLists.txt            # 建置設定（C++17、輸出到 bin/）
├── README.md                 # 本說明文件
├── main.cpp                  # ncurses 互動式介面入口
├── src/                      # 核心程式碼與類別
├── db/                       # JSON 資料庫（館藏、使用者、各式清單）
├── lib/nlohmann/json.hpp     # JSON 單檔函式庫（v3.11.2）
├── bin/LibraryManagementSystem
├── log/                      # 系統每日寫入的 log（執行時產生）
└── .gitignore
```

> `bin/` 內的執行檔由 CMake 產生，可透過 `.gitignore` 避免誤納入版本控制。`log/` 僅需保留目錄本身即可，實際 log 會在系統執行時新增。

## 系統需求
- CMake 3.16 以上
- C++17 相容編譯器（例如 clang++、g++）
- `ncursesw` 函式庫（macOS 可透過 Homebrew 安裝 `brew install ncurses`，Linux 通常預設提供 `libncursesw`）
- `nlohmann/json` 3.x（專案已內建於 `lib/nlohmann/json.hpp`，若要更新請從官方專案下載對應單檔版）

## 建置與執行
```bash
# 1. 生成建置目錄與組態
cmake -S . -B build

# 2. 編譯專案
cmake --build build

# 3. 執行程式
./bin/LibraryManagementSystem
```

CMake 會透過 `find_package(Curses)` 自動尋找系統上的 `ncurses`/`ncursesw`，若環境未安裝請先完成前述依賴。

建議使用支援寬字元的終端機（UTF-8），以確保選單中文字能正確顯示。若於 macOS 運行，請確認終端機的 `LANG` 或 `LC_ALL` 已設定為 UTF-8。

## 資料檔案整理
- `db/list/*.json`：系統級清單（例如 `item_archived.json` 為館藏主檔，`item_borrowing.json`、`item_reserved.json`、`user_banned.json` 為時序記錄，key `0` 儲存上次檢查時間）。
- `db/item/*.json`：每一館藏項目的狀態資料，含 `status` 與排隊隊列 `queue`。
- `db/user/*.json`：使用者資料，包含角色 (`role`)、狀態 (`status`)、借閱／保留／逾期／歷史紀錄。
- `log/`：系統透過 `UtilityLog` 單例寫入的每日 log，以 `YYYYMMDD.log` 命名。

如需初始化資料，可參考 `default.json` 版本。直接刪除 `db/` 底下檔案會造成系統無法找到預設資料，請改以預設檔覆蓋或新增 JSON。

## 操作說明
- 方向鍵 `↑ ↓`：在選單間移動；`Enter`：確認。
- 選單提示列會顯示可用指令（例如 `X` 取消、`U` 輸入帳號、`P` 輸入密碼等）。
- 角色功能概要：
  - **訪客**：結束系統、書籍搜尋、帳號登入。
  - **讀者**：帳號登出、書籍搜尋、我的書房（保留未實作）。
  - **館員／管理員**：帳號登出、館藏操作（清單 / 借出 / 歸還）、帳號操作（清單 / 維護，部分待擴充）。
- 部分流程尚未完整實作（如搜尋結果展示、我的書房等），可依據 `Runtime`、`RuntimeItem`、`RuntimeUser` 類別延伸功能。

## 延伸開發建議
1. 補齊搜尋結果顯示與我的書房功能。
2. 提供帳號與館藏清單的圖形化瀏覽。
3. 新增自動化測試（目前僅啟用 CTest，但未附測試案例）。
4. 將 log 等執行期資料改為可配置路徑，方便部署。

歡迎依需求擴充功能，或將資料層改寫為資料庫服務以支援多人同時操作。
