#ifdef NDEBUG
#undef NDEBUG
#endif
#include "settings.h"

#include <assert.h>
#include <glib.h>
#include <glib/gstdio.h>
#include <string.h>

int main(void)
{
    char *directory = g_dir_make_tmp("tmd-settings-XXXXXX", NULL);
    assert(directory);
    g_setenv("TMD56_DATA_DIR", directory, TRUE);
    char *path = g_build_filename(directory, "settings.ini", NULL);

    /* No file: the defaults stay. */
    Settings settings = {.view_index = 1, .spike_threshold = 20.0};
    settings_load(&settings);
    assert(settings.view_index == 1 && settings.spike_threshold == 20.0);

    Settings saved = {.port = "/dev/ttyUSB0", .interval_index = 2, .view_index = 3,
                      .spike_filter = true, .spike_threshold = 12.5,
                      .alarms = {{.high_on = true, .high = 80.0}, {.low_on = true, .low = -5.0}},
                      .alarm_sound = true};
    assert(settings_save(&saved) == 0);
    settings_load(&settings);
    assert(strcmp(settings.port, saved.port) == 0);
    assert(settings.interval_index == 2 && settings.view_index == 3);
    assert(settings.spike_filter && settings.spike_threshold == 12.5);

    assert(settings.alarm_sound && settings.alarms[0].high_on && settings.alarms[0].high == 80.0);
    assert(settings.alarms[1].low_on && settings.alarms[1].low == -5.0);

    /* A damaged value is ignored. */
    assert(g_file_set_contents(path, "[monitor]\nview=abc\nspike_threshold=nan\n", -1, NULL));
    settings_load(&settings);
    assert(settings.view_index == 3 && settings.spike_threshold == 12.5);

    g_remove(path);
    g_rmdir(directory);
    g_free(path);
    g_free(directory);
    return 0;
}
