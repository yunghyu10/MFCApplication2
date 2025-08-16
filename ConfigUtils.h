// ConfigUtils.h
#pragma once

struct sqlite3;

#include "CommonUtil.h"
#include "Config.h"
#include "CSQLiteManager.h"

bool LoadConfig(sqlite3* db, ConfigValues& out, CString* pErrMsg = nullptr);
