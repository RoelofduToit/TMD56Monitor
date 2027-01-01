#ifdef NDEBUG
#undef NDEBUG
#endif
#include "alarm.h"

#include <assert.h>
#include <math.h>

int main(void)
{
    AlarmLimits limits = {.high_on = true, .low_on = true, .high = 100.0, .low = 0.0};

    assert(alarm_evaluate(&limits, ALARM_NONE, 100.0) == ALARM_NONE);
    assert(alarm_evaluate(&limits, ALARM_NONE, 100.1) == ALARM_HIGH);
    /* Hovering at the limit does not chatter. */
    assert(alarm_evaluate(&limits, ALARM_HIGH, 99.6) == ALARM_HIGH);
    assert(alarm_evaluate(&limits, ALARM_HIGH, 99.5) == ALARM_NONE);
    assert(alarm_evaluate(&limits, ALARM_NONE, -0.1) == ALARM_LOW);
    assert(alarm_evaluate(&limits, ALARM_LOW, 0.4) == ALARM_LOW);
    assert(alarm_evaluate(&limits, ALARM_LOW, 0.5) == ALARM_NONE);
    assert(alarm_evaluate(&limits, ALARM_HIGH, -5.0) == ALARM_LOW);
    assert(alarm_evaluate(&limits, ALARM_HIGH, nan("")) == ALARM_HIGH);

    /* A lost reading alarms after 5 s, not for a single missed reply. */
    int64_t lost = 0;
    assert(alarm_live(&limits, ALARM_NONE, 25.0, true, 1000000, &lost) == ALARM_NONE);
    assert(alarm_live(&limits, ALARM_NONE, 25.0, true, 5999999, &lost) == ALARM_NONE);
    assert(alarm_live(&limits, ALARM_NONE, 25.0, true, 6000000, &lost) == ALARM_NO_READING);
    assert(alarm_live(&limits, ALARM_NO_READING, 25.0, false, 7000000, &lost) == ALARM_NONE);
    assert(lost == 0);
    /* An existing high alarm is held while the reading is briefly missing. */
    assert(alarm_live(&limits, ALARM_HIGH, nan(""), true, 8000000, &lost) == ALARM_HIGH);

    limits.high_on = false;
    assert(alarm_evaluate(&limits, ALARM_HIGH, 500.0) == ALARM_NONE);
    limits.low_on = false;
    assert(!alarm_armed(&limits));
    return 0;
}
