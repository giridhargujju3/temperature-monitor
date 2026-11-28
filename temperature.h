#ifndef TEMPERATURE_H
#define TEMPERATURE_H

#define HISTORY_SIZE 10

typedef enum { STATUS_NORMAL, STATUS_WARNING, STATUS_CRITICAL } Status;

double celsius_to_fahrenheit(double celsius);
int is_valid_reading(double celsius);
Status classify_temperature(double celsius);
const char *status_name(Status status);
void clear_history(void);
int add_reading(double celsius);
int average_temperature(double *result);

#endif
