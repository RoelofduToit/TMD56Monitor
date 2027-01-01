#ifndef TMD56_SETTINGS_H
#define TMD56_SETTINGS_H

#include "alarm.h"

#include <stdbool.h>

/* Choices remembered between runs. */
typedef struct {
    char port[256];
    int interval_index;
    int view_index;
    bool spike_filter;
    double spike_threshold;
    AlarmLimits alarms[2]; /* T1, T2 */
    bool alarm_sound;
} Settings;

/*
 * Fills *out from the settings file. A missing file, key or unreadable value
 * leaves what *out already holds, so set the defaults first.
 */
void settings_load(Settings *out);

/* Returns 0 on success. */
int settings_save(const Settings *settings);

#endif
