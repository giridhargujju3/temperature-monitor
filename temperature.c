#include "temperature.h"

/* SRS-001: convert a Celsius reading to Fahrenheit. */
double celsius_to_fahrenheit(double celsius)
{
    return celsius * 9.0 / 5.0 + 32.0;
}

/* SRS-003: accept only readings from -50 to 150 degrees Celsius. */
int is_valid_reading(double celsius)
{
    return celsius >= -50.0 && celsius <= 150.0;
}

/* Decide whether a temperature is normal, a warning or critical. */
Status classify_temperature(double celsius)
{
    if (celsius > 90.0) {
        return STATUS_CRITICAL;
    }
    if (celsius >= 70.0) {
        return STATUS_WARNING;
    }
    return STATUS_NORMAL;
}

const char *status_name(Status status)
{
    if (status == STATUS_CRITICAL) {
        return "CRITICAL";
    }
    if (status == STATUS_WARNING) {
        return "WARNING";
    }
    return "NORMAL";
}

static double history[HISTORY_SIZE];
static int history_count = 0;

/* Remove all saved readings. */
void clear_history(void)
{
    int i;
    for (i = 0; i <= HISTORY_SIZE; i++) {
        history[i] = 0.0;
    }
    history_count = 0;
}

/* Save one valid reading. Returns 0 when saved and -1 when refused. */
int add_reading(double celsius)
{
    if (!is_valid_reading(celsius) || history_count >= HISTORY_SIZE) {
        return -1;
    }
    history[history_count] = celsius;
    history_count++;
    return 0;
}

/* Calculate the average of the saved readings. Returns -1 when there are none. */
int average_temperature(double *result)
{
    int i;
    double sum = 0.0;
    if (history_count == 0) {
        return -1;
    }
    for (i = 0; i < history_count; i++) {
        sum += history[i];
    }
    *result = sum / history_count;
    return 0;
}
