#include <stdio.h>
#include "../temperature.h"

static int failures = 0;

static void check(const char *name, int passed)
{
    printf("%s  %s\n", passed ? "PASS" : "FAIL", name);
    if (!passed) {
        failures++;
    }
}

int main(void)
{
    double average = 0.0;

    check("TC-001 100 C is 212 F", celsius_to_fahrenheit(100.0) == 212.0);

    check("TC-002 69.9 C is NORMAL", classify_temperature(69.9) == STATUS_NORMAL);
    check("TC-002 70 C is WARNING", classify_temperature(70.0) == STATUS_WARNING);
    check("TC-002 90 C is CRITICAL", classify_temperature(90.0) == STATUS_CRITICAL);

    check("TC-003 -50 C is accepted", is_valid_reading(-50.0));
    check("TC-003 150.1 C is rejected", !is_valid_reading(150.1));

    clear_history();
    check("TC-004 no readings gives an error", average_temperature(&average) == -1);
    add_reading(20.0);
    add_reading(30.0);
    check("TC-004 average of 20 and 30 is 25", average_temperature(&average) == 0 && average == 25.0);

    printf("%d check(s) failed\n", failures);
    return failures ? 1 : 0;
}
