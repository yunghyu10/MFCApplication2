#pragma once

#include <string>
#include <vector>
#include "sqlite3.h"
#include <winrt/Windows.Foundation.h>
#include <Windows.h>

struct BLEData {
    std::string deviceName;
    std::string macAddress;
    std::string rawPayload;
    SYSTEMTIME timestamp;
};

class CBLEScanner
{
public:
    CBLEScanner();
    ~CBLEScanner();

    bool InitDatabase();
    bool Initialize();
    void CloseDatabase();
    void StartScan();
    void StopScan();

    std::vector<BLEData> GetLatestData(); // 최신 수신 데이터 리턴

    void GenerateFakeData();
    void SaveToDatabase(const std::wstring& deviceName, const std::vector<uint8_t>& data);

    winrt::Windows::Foundation::IAsyncAction Scan();
    winrt::Windows::Foundation::IAsyncAction ConnectToFirstDevice();

private:
    sqlite3* db = nullptr;
    std::wstring currentDeviceName;
    void OnDataReceived(/* raw buffer */); // 내부 처리
    std::vector<BLEData> m_dataList;
};