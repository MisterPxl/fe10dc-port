// Pure-logic tests of the Fire Emblem domain services (no game globals, no VM).
// Each module has its own file, fe_<module>_tests.cpp, that returns its number of failures.
#include <cstdio>

int fe_data_tests();
int fe_units_tests();
int fe_map_tests();
int fe_battle_tests();
int fe_events_tests();
int fe_rng_tests();

int main() {
    int failed = 0;
    failed += fe_data_tests();
    failed += fe_units_tests();
    failed += fe_map_tests();
    failed += fe_battle_tests();
    failed += fe_events_tests();
    failed += fe_rng_tests();
    if (failed) {
        fprintf(stderr, "%d check(s) failed\n", failed);
        return 1;
    }
    printf("fe10_fe_logic_tests: ok\n");
    return 0;
}
