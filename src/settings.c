#include "settings.h"

#include <glib.h>

#include <math.h>
#include <stdio.h>

#define GROUP "monitor"

/* TMD56_DATA_DIR, when set, holds everything, so tests stay out of real settings. */
static char *settings_path(void)
{
    const char *override = g_getenv("TMD56_DATA_DIR");
    if (override != NULL && override[0] != '\0') {
        return g_build_filename(override, "settings.ini", NULL);
    }
    return g_build_filename(g_get_user_config_dir(), "TMD56Monitor", "settings.ini", NULL);
}

static void load_int(GKeyFile *file, const char *key, int *value)
{
    GError *error = NULL;
    int read = g_key_file_get_integer(file, GROUP, key, &error);
    if (error == NULL) {
        *value = read;
    }
    g_clear_error(&error);
}

static void load_bool(GKeyFile *file, const char *key, bool *value)
{
    GError *error = NULL;
    gboolean read = g_key_file_get_boolean(file, GROUP, key, &error);
    if (error == NULL) {
        *value = read;
    }
    g_clear_error(&error);
}

static void load_double(GKeyFile *file, const char *key, double *value)
{
    GError *error = NULL;
    double read = g_key_file_get_double(file, GROUP, key, &error);
    if (error == NULL && isfinite(read)) {
        *value = read;
    }
    g_clear_error(&error);
}

void settings_load(Settings *out)
{
    GKeyFile *file = g_key_file_new();
    char *path = settings_path();

    if (g_key_file_load_from_file(file, path, G_KEY_FILE_NONE, NULL)) {
        char *port = g_key_file_get_string(file, GROUP, "port", NULL);

        if (port != NULL) {
            snprintf(out->port, sizeof out->port, "%s", port);
            g_free(port);
        }
        load_int(file, "interval", &out->interval_index);
        load_int(file, "view", &out->view_index);
        load_bool(file, "spike_filter", &out->spike_filter);
        load_double(file, "spike_threshold", &out->spike_threshold);
        load_bool(file, "alarm_sound", &out->alarm_sound);
        load_bool(file, "t1_high_on", &out->alarms[0].high_on);
        load_bool(file, "t1_low_on", &out->alarms[0].low_on);
        load_double(file, "t1_high", &out->alarms[0].high);
        load_double(file, "t1_low", &out->alarms[0].low);
        load_bool(file, "t2_high_on", &out->alarms[1].high_on);
        load_bool(file, "t2_low_on", &out->alarms[1].low_on);
        load_double(file, "t2_high", &out->alarms[1].high);
        load_double(file, "t2_low", &out->alarms[1].low);
    }
    g_free(path);
    g_key_file_free(file);
}

int settings_save(const Settings *settings)
{
    GKeyFile *file = g_key_file_new();
    char *path = settings_path();
    char *directory = g_path_get_dirname(path);
    int result = -1;

    g_key_file_set_string(file, GROUP, "port", settings->port);
    g_key_file_set_integer(file, GROUP, "interval", settings->interval_index);
    g_key_file_set_integer(file, GROUP, "view", settings->view_index);
    g_key_file_set_boolean(file, GROUP, "spike_filter", settings->spike_filter);
    g_key_file_set_double(file, GROUP, "spike_threshold", settings->spike_threshold);
    g_key_file_set_boolean(file, GROUP, "alarm_sound", settings->alarm_sound);
    g_key_file_set_boolean(file, GROUP, "t1_high_on", settings->alarms[0].high_on);
    g_key_file_set_boolean(file, GROUP, "t1_low_on", settings->alarms[0].low_on);
    g_key_file_set_double(file, GROUP, "t1_high", settings->alarms[0].high);
    g_key_file_set_double(file, GROUP, "t1_low", settings->alarms[0].low);
    g_key_file_set_boolean(file, GROUP, "t2_high_on", settings->alarms[1].high_on);
    g_key_file_set_boolean(file, GROUP, "t2_low_on", settings->alarms[1].low_on);
    g_key_file_set_double(file, GROUP, "t2_high", settings->alarms[1].high);
    g_key_file_set_double(file, GROUP, "t2_low", settings->alarms[1].low);
    if (g_mkdir_with_parents(directory, 0755) == 0 &&
        g_key_file_save_to_file(file, path, NULL)) {
        result = 0;
    }
    g_free(directory);
    g_free(path);
    g_key_file_free(file);
    return result;
}
