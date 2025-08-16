// CSQLiteDialog.cpp: 구현 파일
//

#include "pch.h"
#include "StatusDefs.h"     // ✅ 먼저 포함
#include "CommonUtil.h"     // 그 다음 포함
#include "MFCApplication2.h"
#include "afxdialogex.h"
#include "CSQLiteDialog.h"
#include "PanelDataStruct.h"


// CSQLiteDialog 대화 상자

IMPLEMENT_DYNAMIC(CSQLiteDialog, CDialogEx)

CSQLiteDialog::CSQLiteDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SQLITE_DIALOG1, pParent)
{

}

CSQLiteDialog::~CSQLiteDialog()
{
}

void CSQLiteDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO1, m_scenarioCombo);
}


BEGIN_MESSAGE_MAP(CSQLiteDialog, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_CREATETABLE, &CSQLiteDialog::OnClickedButtonCreatetable)
    ON_CBN_SELCHANGE(IDC_COMBO1, &CSQLiteDialog::OnSelchangeCombo1)
    ON_BN_CLICKED(IDC_SCENARIO_SETBUTTON, &CSQLiteDialog::OnBnClickedScenarioSetbutton)
END_MESSAGE_MAP()


// CSQLiteDialog 메시지 처리기

void CSQLiteDialog::OnClickedButtonCreatetable()
{
    if (m_db.OpenDatabase(_T("PanelData.db")))
    {
        // 1. 기존 테이블 삭제
        CString dropSQL = _T("DROP TABLE IF EXISTS PanelData;");
        m_db.ExecuteSQL((const char*)CT2A(dropSQL, CP_UTF8));

        // 2. 새 테이블 생성 (TriseL1~3 적용)
        CString createSQL = _T("CREATE TABLE IF NOT EXISTS PanelData (")
            _T("timestamp TEXT, ")
            _T("panelNo INTEGER, ")
            _T("voltageL1 REAL, voltageL2 REAL, voltageL3 REAL, ")
            _T("tempL1 REAL, tempL2 REAL, tempL3 REAL, ")
            _T("TriseL1 REAL, TriseL2 REAL, TriseL3 REAL, ")
            _T("humidity REAL, ")
            _T("panelInT REAL, ")
            _T("doorOpen INTEGER, ")  //  도어 상태: 0(닫힘), 1(열림)
            _T("resultText TEXT);");

        m_db.ExecuteSQL((const char*)CT2A(createSQL, CP_UTF8));

    }
    else
    {
        AfxMessageBox(_T("DB 열기 실패"));
    }
}


void CSQLiteDialog::InsertTestDataForScenario(int scenarioIndex)
{
    EnsurePanelDataTableExists();  // ✅ 테이블 자동 생성

    sqlite3_exec(m_db.GetHandle(), "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

    for (int panelId = 1; panelId <= 10; ++panelId)
    {
        PanelData data = {};
        data.panelId = panelId;
  //      data.timestamp = CTime::GetCurrentTime().Format(_T("%Y-%m-%d %H:%M:%S"));

        // 기본 정상값 초기화
        data.voltL1 = data.voltL2 = data.voltL3 = g_config.VoltageRef;
        data.tempL1 = data.tempL2 = data.tempL3 = 40;
        data.humidity = 40;
        data.panelInT = 30;
        data.doorOpen = false;

        // 시나리오별 조건 설정
        switch (scenarioIndex)
        {
        case 0: data.voltL1 = 190; break;
        case 1: data.voltL2 = 190; break;
        case 2: data.voltL3 = 190; break;

        case 3: data.voltL1 = 0; break;
        case 4: data.voltL2 = 0; break;
        case 5: data.voltL3 = 0; break;

        case 6: data.voltL1 = data.voltL2 = data.voltL3 = 0; break;

        case 7: data.tempL1 = 90; break;
        case 8: data.tempL2 = 90; break;
        case 9: data.tempL3 = 90; break;

        case 10: data.tempL1 = 70; break;
        case 11: data.tempL2 = 70; break;
        case 12: data.tempL3 = 70; break;

        case 13: data.humidity = 85; break;

        case 14: // 작업중: 정전 + 도어 개방
            data.voltL1 = data.voltL2 = data.voltL3 = 0;
            data.doorOpen = true;
            break;

        default: return;
        }

        // 상태 분석 → resultText 생성 및 내부 상태 설정
        AnalyzePanelStatus(data);

        // DB 저장
  //      SavePanelDataToDB(data);
        if (!SavePanelDataToDB(data))
        {
            AfxMessageBox(_T("패널 데이터 저장 중 오류가 발생했습니다."));
            Sleep(100);
            //return;
            continue;
        }
       
    }
    sqlite3_exec(m_db.GetHandle(), "COMMIT;", nullptr, nullptr, nullptr);
    AfxMessageBox(_T("10개 판넬에 시험 데이터가 저장되었습니다."));
       
}

void CSQLiteDialog::AnalyzePanelStatus(PanelData& data)
{
        const float VoltageRef = g_config.VoltageRef;
        const float LowVoltageThreshold = g_config.VoltageRef - g_config.VoltageLowDelta;
        const float FaultThreshold = LowVoltageThreshold;      // 결상 판정
        const float OverheatThreshold = g_config.HTempRef;  // 과열 기준
        const float TempRiseThreshold = g_config.TmpHRiseRef;  // 급상승 기준
        const float HumidThreshold = g_config.HHumidityRef;     // 과습 기준
        const float InTempThreshold = g_config.InTmpRef;    // 내부 고온 기준

        std::vector<CString> results;

        // 전압 상태
        if (data.voltL1 < FaultThreshold) results.push_back(_T("L1 결상"));
        else if (data.voltL1 < LowVoltageThreshold) results.push_back(_T("L1 전압 부족"));

        if (data.voltL2 < FaultThreshold) results.push_back(_T("L2 결상"));
        else if (data.voltL2 < LowVoltageThreshold) results.push_back(_T("L2 전압 부족"));

        if (data.voltL3 < FaultThreshold) results.push_back(_T("L3 결상"));
        else if (data.voltL3 < LowVoltageThreshold) results.push_back(_T("L3 전압 부족"));

        // 정전 판정
        if (data.voltL1 < FaultThreshold && data.voltL2 < FaultThreshold && data.voltL3 < FaultThreshold)
            results.push_back(_T("정전"));
        // 과열
        if (data.tempL1 > OverheatThreshold) results.push_back(_T("L1 과열"));
        if (data.tempL2 > OverheatThreshold) results.push_back(_T("L2 과열"));
        if (data.tempL3 > OverheatThreshold) results.push_back(_T("L3 과열"));

        // 급상승 전, 상승률 직접 계산
        float prevL1 = 0.0f, prevL2 = 0.0f, prevL3 = 0.0f;
        if (!LoadPreviousTempFromDB(data.panelId, prevL1, prevL2, prevL3))
        {
            prevL1 = prevL2 = prevL3 = 40.0f;
        }
        data.prevTempL1 = prevL1;
        data.prevTempL2 = prevL2;
        data.prevTempL3 = prevL3;

        data.TriseL1 = data.tempL1 - data.prevTempL1;
        data.TriseL2 = data.tempL2 - data.prevTempL2;
        data.TriseL3 = data.tempL3 - data.prevTempL3;

        if ((data.tempL1 - data.prevTempL1) > TempRiseThreshold) results.push_back(_T("L1 급상승"));
        if ((data.tempL2 - data.prevTempL2) > TempRiseThreshold) results.push_back(_T("L2 급상승"));
        if ((data.tempL3 - data.prevTempL3) > TempRiseThreshold) results.push_back(_T("L3 급상승"));

        // 습도
        if (data.humidity > HumidThreshold)
            results.push_back(_T("과습"));

        // 도어 상태
        if (data.doorOpen)
            results.push_back(_T("도어 개방"));
        else
            results.push_back(_T("도어 폐쇄"));

        // 작업 가능 여부
        if (data.voltL1 < FaultThreshold && data.voltL2 < FaultThreshold && data.voltL3 < FaultThreshold && data.doorOpen)
            results.push_back(_T("작업중"));
        else
            results.push_back(_T("작업불가"));

        // 결과 조합
        data.resultText = _T("");
        for (size_t i = 0; i < results.size(); ++i)
        {
            data.resultText += results[i];
            if (i < results.size() - 1)
                data.resultText += _T(", ");
        }

        if (results.empty())
            data.resultText = _T("정상");

}

CString CSQLiteDialog::GetCurrentTimestamp()
{
    CTime now = CTime::GetCurrentTime();
    return now.Format(_T("%Y-%m-%d %H:%M:%S"));
}


void CSQLiteDialog::OnSelchangeCombo1()
{
    int sel = m_scenarioCombo.GetCurSel();
    if (sel >= 0)
    {
        InsertTestDataForScenario(sel + 4); // 시나리오 ID는 콤보 순서에 따라 맞춰 사용
    }
}

bool CSQLiteDialog::SavePanelDataToDB(const PanelData& data)
{
    CString sql;
    CString safeResult = data.resultText;
    safeResult.Trim();                     // 앞뒤 공백 제거
    safeResult.Replace(_T("'"), _T("''")); // 작은따옴표 escape
 
    CTime now = CTime::GetCurrentTime();
    CString safeTimestamp = now.Format(_T("%Y-%m-%d %H:%M:%S"));
    safeTimestamp.Replace(_T("'"), _T("''"));

    sql.Format(_T("INSERT INTO PanelData (timestamp, panelNo, voltageL1, voltageL2, voltageL3, ")
        _T("tempL1, tempL2, tempL3, TriseL1, TriseL2, TriseL3, ")
        _T("humidity, panelInT, doorOpen, resultText) ")
        _T("VALUES ('%s', %d, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %d, '%s');"),
        safeTimestamp,
        data.panelId,
        data.voltL1, data.voltL2, data.voltL3,
        data.tempL1, data.tempL2, data.tempL3,
        data.TriseL1, data.TriseL2, data.TriseL3,
        data.humidity, data.panelInT,
        data.doorOpen ? 1 : 0,
        safeResult);

    // ✅ UTF-8 변환 (안정적 방식)
    std::wstring wsql(sql);
    USES_CONVERSION;
    CW2A utf8CString(sql, CP_UTF8);
    std::string utf8sql(utf8CString);  // ✅ 이렇게 명시적으로 복사


  /*  USES_CONVERSION;  // 꼭 필요!
    const char* utf8SQL = CT2A(sql, CP_UTF8);*/

    CStringA sqlDebug(sql);
    OutputDebugStringA(sqlDebug + "\n");

    char* errMsg = nullptr;
    int rc = sqlite3_exec(m_db.GetHandle(), utf8sql.c_str(), nullptr, nullptr, &errMsg);

    if (rc != SQLITE_OK)
    {
        CString err;
        err.Format(_T("DB 저장 실패: %S\nSQL: %s"), errMsg, sql);
        AfxMessageBox(err);
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}

void CSQLiteDialog::EnsurePanelDataTableExists()
{
    CString createSQL = _T("CREATE TABLE IF NOT EXISTS PanelData (")
        _T("timestamp TEXT, ")
        _T("panelNo INTEGER, ")
        _T("voltageL1 REAL, voltageL2 REAL, voltageL3 REAL, ")
        _T("tempL1 REAL, tempL2 REAL, tempL3 REAL, ")
        _T("TriseL1 REAL, TriseL2 REAL, TriseL3 REAL, ")
        _T("humidity REAL, ")
        _T("panelInT REAL, ")
        _T("doorOpen INTEGER, ")
        _T("resultText TEXT);");

    m_db.ExecuteSQL((const char*)CT2A(createSQL, CP_UTF8));
}

bool CSQLiteDialog::LoadPreviousTempFromDB(int panelId, float& prevL1, float& prevL2, float& prevL3)
{
         CString sql;
        sql.Format(_T("SELECT tempL1, tempL2, tempL3 FROM PanelData WHERE panelNo = %d ORDER BY timestamp DESC LIMIT 1;"), panelId);

        sqlite3_stmt* stmt = nullptr;
        int rc = sqlite3_prepare16_v2(m_db.GetHandle(), sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK || stmt == nullptr)
            return false;

        bool success = false;
        if (sqlite3_step(stmt) == SQLITE_ROW)
        {
            prevL1 = static_cast<float>(sqlite3_column_double(stmt, 0));
            prevL2 = static_cast<float>(sqlite3_column_double(stmt, 1));
            prevL3 = static_cast<float>(sqlite3_column_double(stmt, 2));
            success = true;
        }

        sqlite3_finalize(stmt);
        return success;
    
}

BOOL CSQLiteDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    // 콤보박스에 시나리오 아이템 추가
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO1);
    if (pCombo)
    {
        pCombo->AddString(_T("0. L1 저전압"));
        pCombo->AddString(_T("1. L2 저전압"));
        pCombo->AddString(_T("2. L3 저전압"));
        pCombo->AddString(_T("3. L1 결상"));
        pCombo->AddString(_T("4. L2 결상"));
        pCombo->AddString(_T("5. L3 결상"));
        pCombo->AddString(_T("6. 전체 정전"));
        pCombo->AddString(_T("7. L1 과열"));
        pCombo->AddString(_T("8. L2 과열"));
        pCombo->AddString(_T("9. L3 과열"));
        pCombo->AddString(_T("10. L1 급상승"));
        pCombo->AddString(_T("11. L2 급상승"));
        pCombo->AddString(_T("12. L3 급상승"));
        pCombo->AddString(_T("13. 과습"));
        pCombo->AddString(_T("14. 작업 중 (정전 + 도어 개방)"));
        pCombo->SetCurSel(0); // 기본 선택
    }
    CSQLiteManager& mgr = CSQLiteManager::GetInstance();
    CString dbPath = _T("D:\\Project\\TheOneEco\\MFCApplication2\\panelData.db");

    if (!mgr.OpenDatabase(dbPath))
    {
        AfxMessageBox(_T("DB 열기 실패"));
        return FALSE;
    }
 
    sqlite3* db = CSQLiteManager::GetInstance().GetDB();
    CString emsg;
    if (!LoadConfig(db, g_config, &emsg)) {
        if (emsg.IsEmpty()) emsg = L"[Config] 설정값 로드 실패";
        AfxMessageBox(emsg);
        return FALSE; // 또는 적절히 중단
    }
    emsg.Format(_T("VoltRef=%.1f\nLowDelta=%.1f\nLowLimit=%.1f\nUnderRef=%.1f"),
        g_config.VoltageRef,
        g_config.VoltageLowDelta,
        g_config.VoltageLowLimit,
        UnderVoltRef()); // 헬퍼 있으면
    AfxMessageBox(emsg);

    return TRUE;
}

void CSQLiteDialog::OnBnClickedScenarioSetbutton()
{
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO1); // ← 콤보박스 ID 확인!

    if (pCombo)
    {
        int scenarioIndex = pCombo->GetCurSel(); // 현재 선택된 항목 인덱스 (0부터 시작)

        if (scenarioIndex != CB_ERR)
        {
            InsertTestDataForScenario(scenarioIndex); // 선택된 시나리오에 따라 데이터 삽입
        }
        else
        {
            AfxMessageBox(_T("시나리오를 선택해 주세요."));
        }
    }

}
