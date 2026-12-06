// config.h
#pragma once
#include <string>
#include <filesystem>
#include <shlobj.h>

// Предупреждение для сборщика о хардкоде паролей
#pragma message("WARNING: Hardcoded credentials detected in config.h. Move to secure storage (e.g., Windows DPAPI or env vars) for production.")

namespace Config {
    // Server configuration
    constexpr const wchar_t* SERVER_HOST = L"192.168.3.2";
    constexpr int SERVER_PORT = 8082; //for test
    constexpr const wchar_t* SERVER_BASE_URL = L"https://192.168.3.2:8082/api/v1"; //for test

    // Database configuration
    constexpr const wchar_t* DB_HOST = L"127.0.0.1";
    constexpr int DB_PORT = 5432;
    constexpr const wchar_t* DB_NAME = L"kiosk_db"; //for test
    constexpr const wchar_t* DB_USER = L"kiosk_user"; //for test
    constexpr const wchar_t* DB_PASSWORD = L"123"; 

    // 1C Integration
    constexpr const char* ONEC_URL = "http://127.0.0.1/Rozniza_base/hs/kiosk_sync";
    constexpr const char* ONEC_USER = "onec_sync";
    constexpr const char* ONEC_PASSWORD = "123456";

    // Terminal settings
    constexpr int MAX_ITEMS_GENERAL_QUEUE = 20;
    constexpr int MAX_ITEMS_PAID_QUEUE = 20;
    constexpr int PAID_ACCEPTANCE_PRICE = 200;
    constexpr int EXPENSIVE_ITEM_THRESHOLD = 5000;
    constexpr int TRUST_ACCEPTANCE_LIMIT = 1;

    // UI settings
    constexpr int BUTTON_HEIGHT = 60;
    constexpr int BUTTON_MARGIN = 10;
    constexpr COLORREF PRIMARY_COLOR = RGB(76, 175, 80);
    constexpr COLORREF SECONDARY_COLOR = RGB(33, 150, 243);
    constexpr COLORREF ACCENT_COLOR = RGB(255, 87, 34);
    constexpr COLORREF BACK_BUTTON_COLOR = RGB(211, 47, 47);

    // Paths
    inline std::wstring getAppDataPath() {
        wchar_t path[MAX_PATH];
        if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0, path))) {
            return std::wstring(path) + L"\\TerminalKiosk";
        }
        return L"C:\\TerminalKiosk";
    }

    inline std::wstring getLogPath() {
        return getAppDataPath() + L"\\logs";
    }

    inline std::wstring getDatabasePath() {
        return getAppDataPath() + L"\\local.db";
    }

    // Create directories if not exist
    inline void initializePaths() {
        std::error_code ec;
        std::filesystem::create_directories(getLogPath(), ec);
        std::filesystem::create_directories(getAppDataPath(), ec);
    }

    // ФОРМАТ: { телефон_товароведа, номер_окна }
    struct WorkerWindowMapping {
        const wchar_t* phone;
        int windowNumber;
    };

    static constexpr WorkerWindowMapping WORKER_WINDOW_MAP[] = {
        { L"+79991001010", 1 },
        { L"+79991001011", 2 },
        { L"+78881001010", 3 },
        { L"+79000000004", 4 },
        { L"+79000000005", 5 },
        { L"+79000000006", 6 },
    };

    static constexpr int WORKER_WINDOW_MAP_SIZE = 6;
    static constexpr int DEFAULT_WINDOW_NUMBER = 1;
}