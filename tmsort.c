/**
 * Concurrent merge sort using POSIX threads.
 *
 * Implemented to use the number of threads specified in the MSORT_THREADS environment variable.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
#include <unistd.h>
#include <assert.h>

#define tty_printf(...) (isatty(1) && isatty(0) ? printf(__VA_ARGS__) : 0)

#ifndef SHUSH
#define log(...) (fprintf(stderr, __VA_ARGS__))
#else
#define log(...)
#endif

/** The number of threads to be used for sorting. Default: 1 */
int thread_count = 1;
int active_threads = 1; 
pthread_mutex_t thread_count_mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    long *nums;
    int first;
    int end;
    long *target;
} sort_args;

/**
 * Compute the delta between the given timevals in seconds.
 */
double time_in_secs(const struct timeval *begin, const struct timeval *end) {
    long s = end->tv_sec - begin->tv_sec;
    long ms = end->tv_usec - begin->tv_usec;
    return s + ms * 1e-6;
}

/**
 * Print the given array of longs, an element per line.
 */
void print_long_array(const long *array, int count) {
    for (int i = 0; i < count; ++i) {
        printf("%ld\n", array[i]);
    }
}

/**
 * Merge two slices of nums into the corresponding portion of target.
 */
void merge(long nums[], int from, int mid, int to, long target[]) {
    int left = from;
    int right = mid;

    int i = from;
    for (; i < to && left < mid && right < to; i++) {
        if (nums[left] <= nums[right]) {
            target[i] = nums[left];
            left++;
        }
        else {
            target[i] = nums[right];
            right++;
        }
    }
    if (left < mid) {
        memmove(&target[i], &nums[left], (mid - left) * sizeof(long));
    }
    else if (right < to) {
        memmove(&target[i], &nums[right], (to - right) * sizeof(long));
    }
}

/** Increment active_threads*/
int increse_threads() {
    int success = 0;
    pthread_mutex_lock(&thread_count_mutex);
    if (active_threads < thread_count) {
        active_threads++;
        success = 1;
    }
    pthread_mutex_unlock(&thread_count_mutex);
    return success;
}

/** Decrement active_threads*/
void decrese_threads() {
    pthread_mutex_lock(&thread_count_mutex);
    active_threads--;
    pthread_mutex_unlock(&thread_count_mutex);
}

void merge_sort_aux(long nums[], int from, int to, long target[]);

/** Thread function for merge sort */
void *merge_sort_thread(void *arg) {
    sort_args *args = (sort_args *)arg;
    merge_sort_aux(args->nums, args->from, args->to, args->target);
    free(args);
    decrese_threads();
    return NULL;
}

/**
 * Sort the given slice of nums into target.
 *
 * Warning: nums gets overwritten.
 */
void merge_sort_aux(long nums[], int from, int to, long target[]) {
    if (to - from <= 1) {
        return;
    }

    int mid = (from + to) / 2;

    int can_create_thread_left = increse_threads();
    int can_create_thread_right = increse_threads();

    pthread_t thread_left, thread_right;
    int thread_left_created = 0;
    int thread_right_created = 0;

    if (can_create_thread_left) {
        // Create thread for left recursive call
        sort_args *args_left = malloc(sizeof(sort_args));
        args_left->nums = target;
        args_left->from = from;
        args_left->to = mid;
        args_left->target = nums;

        int rc = pthread_create(&thread_left, NULL, merge_sort_thread, args_left);
        if (rc != 0) {
            fprintf(stderr, "Error creating thread\n");
            exit(1);
        }
        thread_left_created = 1;
    } else {
        // Cannot create thread, call recursively in current thread
        merge_sort_aux(target, from, mid, nums);
    }

    if (can_create_thread_right) {
        // Create thread for right recursive call
        sort_args *args_right = malloc(sizeof(sort_args));
        args_right->nums = target;
        args_right->from = mid;
        args_right->to = to;
        args_right->target = nums;

        int rc = pthread_create(&thread_right, NULL, merge_sort_thread, args_right);
        if (rc != 0) {
            fprintf(stderr, "Error creating thread\n");
            exit(1);
        }
        thread_right_created = 1;
    } else {
        // Cannot create thread, call recursively in current thread
        merge_sort_aux(target, mid, to, nums);
    }

    // Wait for threads to finish
    if (thread_left_created) {
        pthread_join(thread_left, NULL);
    }

    if (thread_right_created) {
        pthread_join(thread_right, NULL);
    }

    merge(nums, from, mid, to, target);
}

/**
 * Sort the given array and return the sorted version.
 *
 * The result is malloc'd so it is the caller's responsibility to free it.
 *
 * Warning: The source array gets overwritten.
 */
long *merge_sort(long nums[], int count) {
    long *result = calloc(count, sizeof(long));
    assert(result != NULL);

    memmove(result, nums, count * sizeof(long));

    merge_sort_aux(nums, 0, count, result);

    return result;
}

/**
 * Based on command line arguments, allocate and populate an input and a
 * helper array.
 *
 * Returns the number of elements in the array.
 */
int allocate_load_array(int argc, char **argv, long **array) {
    assert(argc > 1);
    int count = atoi(argv[1]);

    *array = calloc(count, sizeof(long));
    assert(*array != NULL);

    long element;
    tty_printf("Enter %d elements, separated by whitespace\n", count);
    int i = 0;
    while (i < count && scanf("%ld", &element) != EOF)  {
        (*array)[i++] = element;
    }

    return count;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <n>\n", argv[0]);
        return 1;
    }

    struct timeval begin, end;

    // get the number of threads from the environment variable MSORT_THREADS
    if (getenv("MSORT_THREADS") != NULL)
        thread_count = atoi(getenv("MSORT_THREADS"));

    log("Running with %d thread(s). Reading input.\n", thread_count);

    // Read the input
    gettimeofday(&begin, 0);
    long *array = NULL;
    int count = allocate_load_array(argc, argv, &array);
    gettimeofday(&end, 0);

    log("Array read in %f seconds, beginning sort.\n",
        time_in_secs(&begin, &end));

    // Sort the array
    gettimeofday(&begin, 0);
    long *result = merge_sort(array, count);
    gettimeofday(&end, 0);

    log("Sorting completed in %f seconds.\n", time_in_secs(&begin, &end));

    // Print the result
    gettimeofday(&begin, 0);
    print_long_array(result, count);
    gettimeofday(&end, 0);

    log("Array printed in %f seconds.\n", time_in_secs(&begin, &end));

    free(array);
    free(result);

    pthread_mutex_destroy(&thread_count_mutex);

    return 0;
}
