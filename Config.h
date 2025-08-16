//Config.
#pragma once


struct ConfigValues {
    double VoltageRef;
    double HTempRef;
    double TmpHRiseRef;
    double HHumidityRef;
    double InTmpRef;
    double VoltageLowDelta;
    double VoltageLowLimit;//=VoltageRef-VoltageLowDelta
    bool loaded = false;
};

