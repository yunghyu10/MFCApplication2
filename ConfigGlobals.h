//Config.h
#pragma once
#include "Config.h"

// 🔧 한 줄로 타입 통일 (심볼명은 ConfigValues로 고정)
//using ConfigValues = app_config;

extern ConfigValues g_config;   // 전역 선언 (정의는 .cpp에서 딱 1번)
// 다른 파일의 extern 선언은 모두 이 줄로 일원화
// 선택: 접근 헬퍼 (읽기만)
inline double VoltLimit() { return g_config.VoltageRef; }
inline double UnderVoltGap() { return g_config.VoltageLowDelta; }
inline double UnderVoltRef() { return VoltLimit() - UnderVoltGap(); }
inline bool   IsUnderVoltage(double v) { return v < (UnderVoltRef() - 0.05); }