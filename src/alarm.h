#ifndef TMD56_ALARM_H
#define TMD56_ALARM_H

#include <stdbool.h>
#include <stdint.h>

/* A limit must be passed back by this much before its alarm clears. */
#define ALARM_HYSTERESIS_C 0.5

typedef struct {
    bool high_on;
    bool low_on;
    double high;
    double low;
} AlarmLimits;

typedef enum {
    ALARM_NONE = 0,
    ALARM_HIGH,
    ALARM_LOW,
    ALARM_NO_READING /* Raised by the caller when a watched reading is lost. */
} AlarmState;

static inline bool alarm_armed(const AlarmLimits *limits)
{
    return limits->high_on || limits->low_on;
}

/*
 * State for a new reading. A limit is exceeded strictly above high or below
 * low. A missing reading keeps the previous state.
 */
AlarmState alarm_evaluate(const AlarmLimits *limits, AlarmState previous, double value);

/* How long a watched reading may be missing before it counts as lost. */
#define ALARM_LOST_US INT64_C(5000000)

/*
 * State during live acquisition. *lost_since starts at 0 and holds the time the
 * reading went missing. Times are monotonic microseconds, above zero.
 */
AlarmState alarm_live(const AlarmLimits *limits, AlarmState previous, double value,
                      bool missing, int64_t now_us, int64_t *lost_since);

#endif
