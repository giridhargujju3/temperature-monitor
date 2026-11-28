#include <stdio.h>
#include "temperature.h"

int main(void)
{
    const double readings[] = { 25.0, 75.0, 95.0, 200.0 };
    double average = 0.0;
    int i;

    clear_history();
    for (i = 0; i < 4; i++) {
        if (add_reading(readings[i]) != 0) {
            printf("%.1f C: rejected\n", readings[i]);
            continue;
        }
        printf("%.1f C = %.1f F: %s\n", readings[i], celsius_to_fahrenheit(readings[i]),
               status_name(classify_temperature(readings[i])));
    }
    if (average_temperature(&average) == 0) {
        printf("Average: %.1f C\n", average);
    }
    return 0;
}
