#include "hilar/hilar.h"
#include <assert.h>

hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

void test_assert() {
    HILAR_LOG_INFO(g_logger) << hilar::BacktraceToString(10);
    //HILAR_ASSERT2(0 == 1, "abcdef xx");
}

int main(int argc, char** argv) {
    test_assert();

    int arr[] = {1,3,5,7,9,11};

    HILAR_LOG_INFO(g_logger) << hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 0);
    HILAR_LOG_INFO(g_logger) << hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 1);
    HILAR_LOG_INFO(g_logger) << hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 4);
    HILAR_LOG_INFO(g_logger) << hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 13);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 0) == -1);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 1) == 0);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 2) == -2);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 3) == 1);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 4) == -3);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 5) == 2);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 6) == -4);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 7) == 3);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 8) == -5);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 9) == 4);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 10) == -6);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 11) == 5);
    HILAR_ASSERT(hilar::BinarySearch(arr, sizeof(arr) / sizeof(arr[0]), 12) == -7);
    return 0;
}
