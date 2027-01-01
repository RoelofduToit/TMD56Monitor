#include "alarm.h"

#include <math.h>

AlarmState alarm_evaluate(const AlarmLimits *limits, AlarmState previous, double value)
{
    if (!isfinite(value)) {
        return previous;
    }
    if (limits->high_on &&
        (value > limits->high ||
         (previous == ALARM_HIGH && value > limits->high - ALARM_HYSTERESIS_C))) {
        return ALARM_HIGH;
    }
    if (limits->low_on &&
        (value < limits->low ||
         (previous == ALARM_LOW && value < limits->low + ALARM_HYSTERESIS_C))) {
        return ALARM_LOW;
    }
    return ALARM_NONE;
}

AlarmState alarm_live(const AlarmLimits *limits, AlarmState previous, double value,
                      bool missing, int64_t now_us, int64_t *lost_since)
{
    if (!alarm_armed(limits)) {
        *lost_since = 0;
        return ALARM_NONE;
    }
    if (missing) {
        if (*lost_since == 0) {
            *lost_since = now_us;
        }
        return now_us - *lost_since >= ALARM_LOST_US ? ALARM_NO_READING : previous;
    }
    *lost_since = 0;
    return alarm_evaluate(limits, previous == ALARM_NO_READING ? ALARM_NONE : previous, value);
}
