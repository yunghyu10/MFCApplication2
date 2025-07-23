#pragma once
#include <afxwin.h>  // COLORREF, CString 등을 위한 MFC 헤더
#include <afx.h>      // CString
#include <map>
#include <memory>

// 상태 타입 열거형
struct PanelData;

enum StatusType {
    // 전압 상세
    STATUS_L1_UNDER = 0, 
    STATUS_L2_UNDER = 1, 
    STATUS_L3_UNDER = 2,
    STATUS_L1_LOSS = 3,
    STATUS_L2_LOSS = 4,
    STATUS_L3_LOSS =5,

    // 전압 요약
    STATUS_ALL_OFF = 6,   // 3상 모두 정전
    STATUS_LOSS = 7,      // 1상 이상 결상
    STATUS_UNDER = 8,     // 1상 이상 부족 전압
	STATUS_VOLTAGE_OK = 9, // 통전

    // 온도 상세
    STATUS_L1_OVERHEAT = 10, 
    STATUS_L2_OVERHEAT = 11, 
    STATUS_L3_OVERHEAT = 12,
    STATUS_L1_RISE_FAST = 13, 
    STATUS_L2_RISE_FAST = 14, 
    STATUS_L3_RISE_FAST =15,

    // 온도 요약
    STATUS_OVERHEAT = 16,

    // 습도
    STATUS_HUMIDITY_HIGH = 17,

    // 도어
    STATUS_DOOR_OPEN = 18,
    STATUS_DOOR_CLOSED = 19,

    // 작업 가능
    STATUS_WORKING = 20,

    // 공통 정상 상태
    STATUS_NORMAL = 21,

    // resultText 미완성 또는 미분석시
    STATUS_UNDEFINED = 22,
    STATUS_COUNT
};


// 상태 스타일 구조체
struct StatusStyle {
    StatusType type; 
    CString text;        // 상태를 나타내는 텍스트
    COLORREF bgColor;   // 배경색
    COLORREF textColor;
    bool shouldBlink;

    // 기본 생성자
    StatusStyle()
        : text(_T("정상")), bgColor(RGB(200, 200, 200)),
        textColor(RGB(0, 0, 0)), shouldBlink(false) {
    }

    StatusStyle(StatusType ty, const CString& t, COLORREF bg, COLORREF fg = RGB(0, 0, 0), bool blink = false)
        : type(ty), text(t), bgColor(bg), textColor(fg), shouldBlink(blink) {
    }

};

// 컨트롤 ID → StatusStyle 매핑
extern std::map<int, StatusStyle> g_statusControlStyleMap;  // ControlID 기반
extern std::map<int, std::unique_ptr<CBrush>> g_statusBrushes;
extern std::map<StatusType, std::unique_ptr<CBrush>> g_statusBrushMap;
extern std::map<StatusType, StatusStyle> g_statusStyleMap;

//const StatusStyle& GetStatusStyle(StatusType type);
StatusStyle GetStatusStyle(StatusType type);

// Panel 개수와 항목 수 정의
const int PANEL_COUNT = 10;
const int ITEM_COUNT = 5;
const int ITEM_DETAIL_COUNT = 11;
// 상태 표시 Static Control ID 정의
const int STATUS_ID[PANEL_COUNT][ITEM_COUNT] =
{
    { 1116, 1117, 1118, 1119, 1120 }, // Panel 1
    { 1121, 1122, 1123, 1124, 1125 }, // Panel 2
    { 1126, 1127, 1128, 1129, 1130 }, // Panel 3
    { 1131, 1132, 1133, 1134, 1135 }, // Panel 4
    { 1136, 1137, 1138, 1139, 1140 }, // Panel 5
    { 1141, 1142, 1143, 1144, 1145 }, // Panel 6
    { 1146, 1147, 1148, 1149, 1150 }, // Panel 7
    { 1151, 1152, 1153, 1154, 1155 }, // Panel 8
    { 1156, 1157, 1158, 1159, 1160 }, // Panel 9
    { 1161, 1162, 1163, 1164, 1165 }  // Panel 10
};
const int DETAIL_STATUS_ID[PANEL_COUNT][ITEM_DETAIL_COUNT] =
{
    { 1190, 1191, 1192, 1193, 1194, 1195, 1196, 1197, 1198, 1199, 1200 }, // Panel 1
    { 1201, 1202, 1203, 1204, 1205, 1206, 1207, 1208, 1209, 1210, 1211 }, // Panel 2
    { 1212, 1213, 1214, 1215, 1216, 1217, 1218, 1219, 1220, 1221, 1222 }, // Panel 3
    { 1223, 1224, 1225, 1226, 1227, 1228, 1229, 1230, 1231, 1232, 1233 }, // Panel 4
    { 1234, 1235, 1236, 1237, 1238, 1239, 1240, 1241, 1242, 1243, 1244 }, // Panel 5
    { 1245, 1246, 1247, 1248, 1249, 1250, 1251, 1252, 1253, 1254, 1255 }, // Panel 6
    { 1256, 1257, 1258, 1259, 1260, 1261, 1262, 1263, 1264, 1265, 1266 }, // Panel 7
    { 1267, 1268, 1269, 1270, 1271, 1272, 1273, 1274, 1275, 1276, 1277 }, // Panel 8
    { 1278, 1279, 1280, 1281, 1282, 1283, 1284, 1285, 1286, 1287, 1288 }, // Panel 9
    { 1289, 1290, 1291, 1292, 1293, 1294, 1295, 1296, 1297, 1298, 1299 }  // Panel 10
};
// (선택사항) 서브타이틀 및 항목명 ID도 여기에 같이 넣을 수 있음
const int SUBTITLE_ID[PANEL_COUNT] = {
    1101, 1102, 1103, 1104, 1105,
    1106, 1107, 1108, 1109, 1110
};

const int ITEM_ID[ITEM_COUNT] = {
    1111, 1112, 1113, 1114, 1115
};
const int SUBTITLE_DETAIL_ID[PANEL_COUNT] = {
    1180, 1181, 1182, 1183, 1184,
    1185, 1186, 1187, 1188, 1189
};

const int ITEM_DETAIL_ID[ITEM_DETAIL_COUNT] = {
    1169, 1170, 1171, 1172, 1173, 1174, 1175, 1176, 1177, 1178, 1179
};

// 색상 공통 정의
const COLORREF NORMAL_COLOR = RGB(0, 255, 0);
const COLORREF LOWVOLT_COLOR = RGB(255, 165, 0); // 주황
const COLORREF FAULT_COLOR = RGB(128, 0, 0);   // 어두운 빨강
const COLORREF OVERHEAT_COLOR = RGB(255, 0, 0);   // 빨강
const COLORREF HUMID_COLOR = RGB(0, 0, 255);   // 파랑
const COLORREF WORKING_COLOR = RGB(255, 255, 0); // 노랑
const COLORREF GRAY_COLOR = RGB(160, 160, 160); // 회색


void InitializeStatusStyleMap();
StatusType StringToStatusType(const CString& text);
StatusType DetermineVoltageSummaryStatusFromTokens(const CStringArray& tokens);
StatusType DetermineVoltageStatusSimple(const PanelData& data);
StatusType DetermineTemperatureStatusSimple(const PanelData& data);
StatusType DetermineWorkStatusSimple(const PanelData& data);
CString StatusTypeToString(StatusType type);
