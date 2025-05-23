
#include "pch.h"

#include "CBLEScanner.h"
#include <winrt/Windows.Foundation.h>  // Guid 및 ToString() 인식
#include <winrt/Windows.Foundation.Collections.h>  //  이것이 핵심입니다!
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Bluetooth.GenericAttributeProfile.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Storage.Streams.h>

#include <atlconv.h>
#include <afx.h>
#include <afxdisp.h>
#include <iostream>

using namespace winrt;
using namespace Windows::Devices::Bluetooth;
using namespace Windows::Devices::Bluetooth::GenericAttributeProfile;
using namespace Windows::Devices::Enumeration;
using namespace Windows::Storage::Streams;
//using namespace Windows::Foundation;
//using namespace Windows::Foundation::Collections;

CBLEScanner::CBLEScanner() {}
CBLEScanner::~CBLEScanner() { CloseDatabase(); }

bool CBLEScanner::Initialize()
{

    return true;
}

void CBLEScanner::StartScan()
{
    // 실제 BLE 스캔 시작 예정
}

void CBLEScanner::StopScan() 
{
    // BLE 스캔 중지
}
//  시뮬레이션 데이터 생성 함수
void CBLEScanner::GenerateFakeData() 
{
    BLEData data;
    data.deviceName = "BLE_SENSOR_" + std::to_string(rand() % 10 + 1);
    data.macAddress = "AA:BB:CC:DD:EE:" + std::to_string(rand() % 99 + 1);
    data.rawPayload = "01A3FF88";
    GetLocalTime(&data.timestamp);
    m_dataList.push_back(data);
}

std::vector<BLEData> CBLEScanner::GetLatestData() {
    auto copy = m_dataList;
    m_dataList.clear();
    return copy;
}

bool CBLEScanner::InitDatabase()
{
    int rc = sqlite3_open("SensorData.db", &db);
    if (rc != SQLITE_OK)
    {
        wprintf(L"SQLite 열기 실패: %hs\n", sqlite3_errmsg(db));
        return false;
    }

    const char* sql = "CREATE TABLE IF NOT EXISTS SensorLog ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "device TEXT,"
        "timestamp TEXT,"
        "data TEXT);";

    char* errMsg = nullptr;
    rc = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK)
    {
        wprintf(L"SQLite 테이블 생성 실패: %hs\n", errMsg);
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}

void CBLEScanner::CloseDatabase()
{
    if (db)
    {
        sqlite3_close(db);
        db = nullptr;
    }
}

void CBLEScanner::SaveToDatabase(const std::wstring& deviceName, const std::vector<uint8_t>& data)
{
    if (!db) return;
    USES_CONVERSION;

    COleDateTime now = COleDateTime::GetCurrentTime();
    CStringA timeStr;
    CStringA dev;
    {
        USES_CONVERSION;
        const char* rawTime = CT2A(now.Format(_T("%Y-%m-%d %H:%M:%S")));
        const char* rawDev = CT2A(deviceName.c_str());
        timeStr = CStringA(rawTime);
        dev = CStringA(rawDev);
    }
    CStringA hexStr;
    for (uint8_t b : data)
    {
        CStringA byteStr;
        byteStr.Format("%02X", b);
        hexStr += byteStr;
    }

    CStringA sql;
    sql.Format("INSERT INTO SensorLog (device, timestamp, data) VALUES ('%s', '%s', '%s');",
        dev, timeStr, hexStr);

    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK)
    {
        wprintf(L"SQLite 저장 실패: %hs\n", errMsg);
        sqlite3_free(errMsg);
    }
}

winrt::Windows::Foundation::IAsyncAction CBLEScanner::Scan()
{
    hstring selector = BluetoothLEDevice::GetDeviceSelector();

    //  명시적 타입 사용
    using namespace winrt::Windows::Devices::Enumeration;
    using namespace winrt::Windows::Foundation::Collections;
    IVectorView<DeviceInformation> devices = co_await DeviceInformation::FindAllAsync(selector);

    uint32_t count = devices.Size();
    wprintf(L"검색된 장치 수: %u\n", count);

    for (uint32_t i = 0; i < count; ++i)
    {
        DeviceInformation device = devices.GetAt(i);
        wprintf(L"장치 이름: %s\n", device.Name().c_str());
    }

    // 👇 첫 번째 장치에 연결 시도
    if (count > 0)
    {
        DeviceInformation firstDevice = devices.GetAt(0);
        hstring deviceId = firstDevice.Id();

        BluetoothLEDevice bleDevice = co_await BluetoothLEDevice::FromIdAsync(deviceId);
        if (bleDevice)
        {
            GattDeviceServicesResult servicesResult = co_await bleDevice.GetGattServicesAsync();
            if (servicesResult.Status() == GattCommunicationStatus::Success)
            {
                IVectorView<GattDeviceService> services = servicesResult.Services();
                for (uint32_t j = 0; j < services.Size(); ++j)
                {
                    GattDeviceService service = services.GetAt(j);
                    wprintf(L"GATT 서비스 UUID: %s\n", winrt::to_hstring(service.Uuid()).c_str());

                    GattCharacteristicsResult characteristicsResult = co_await service.GetCharacteristicsAsync();
                    if (characteristicsResult.Status() == GattCommunicationStatus::Success)
                    {
                        IVectorView<GattCharacteristic> characteristics = characteristicsResult.Characteristics();
                        for (uint32_t k = 0; k < characteristics.Size(); ++k)
                        {
                            GattCharacteristic characteristic = characteristics.GetAt(k);
                            wprintf(L"  특성 UUID: %s\n", winrt::to_hstring(characteristic.Uuid()).c_str());
                        }
                    }
                }
            }
        }
    }

    co_return;
}

winrt::Windows::Foundation::IAsyncAction CBLEScanner::ConnectToFirstDevice()
{
    auto selector = BluetoothLEDevice::GetDeviceSelector();
    auto devices = co_await DeviceInformation::FindAllAsync(selector);

    if (devices.Size() == 0)
    {
        wprintf(L"BLE 장치를 찾을 수 없습니다.");
            co_return;
    }

    auto firstDevice = devices.GetAt(0);
    auto deviceId = firstDevice.Id();
    auto bleDevice = co_await BluetoothLEDevice::FromIdAsync(deviceId);

    if (!bleDevice)
    {
        wprintf(L"BLE 장치에 연결할 수 없습니다 ");
            co_return;
    }

    currentDeviceName = bleDevice.Name().c_str();

    auto servicesResult = co_await bleDevice.GetGattServicesAsync();
    if (servicesResult.Status() == GattCommunicationStatus::Success)
    {
        auto services = servicesResult.Services();
        for (uint32_t i = 0; i < services.Size(); ++i)
        {
            auto service = services.GetAt(i);
            wprintf(L"서비스 UUID: %s \n", winrt::to_hstring(service.Uuid()).c_str());

                auto characteristicsResult = co_await service.GetCharacteristicsAsync();
            if (characteristicsResult.Status() == GattCommunicationStatus::Success)
            {
                auto characteristics = characteristicsResult.Characteristics();
                for (uint32_t j = 0; j < characteristics.Size(); ++j)
                {
                    auto characteristic = characteristics.GetAt(j);
                    wprintf(L"   특성 UUID: %s\n", winrt::to_hstring(characteristic.Uuid()).c_str());

                        if ((characteristic.CharacteristicProperties() & GattCharacteristicProperties::Notify) ==
                            GattCharacteristicProperties::Notify)
                        {
                            wprintf(L"  알림 등록 시도");

                                auto status = co_await characteristic.WriteClientCharacteristicConfigurationDescriptorAsync(GattClientCharacteristicConfigurationDescriptorValue::Notify);

                            if (status == GattCommunicationStatus::Success)
                            {
                                wprintf(L" 알림 등록 성공 ");

                                    characteristic.ValueChanged([this](auto const& sender, GattValueChangedEventArgs const& args)
                                        {
                                            auto reader = DataReader::FromBuffer(args.CharacteristicValue());
                                            std::vector<uint8_t> data(reader.UnconsumedBufferLength());
                                            reader.ReadBytes(data);

                                            wprintf(L" 알림 수신: ");
                                            for (uint8_t b : data)
                                            {
                                                wprintf(L"%02X ", b);
                                            }
                                            wprintf(L" ");

                                                SaveToDatabase(currentDeviceName, data);
                                                });
                            }
                            else
                            {
                                wprintf(L"  알림 등록 실패");
                            }
                        }
                }
            }
            else
            {
                wprintf(L"  특성 검색 실패 ");
            }
        }
    }
    else
    {
        wprintf(L"GATT 서비스 검색 실패 ");
    }

    co_return;
}
   