#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>
/*
struct rusage {
    struct timeval ru_utime;  // User CPU time used
    struct timeval ru_stime;  // System (kernel) CPU time used

    long ru_maxrss;   // Maximum resident set size (KB)
    long ru_ixrss;    // Integral shared memory size
    long ru_idrss;    // Integral unshared data size
    long ru_isrss;    // Integral unshared stack size

    long ru_minflt;   // Page reclaims (soft page faults)
    long ru_majflt;   // Page faults (hard)
    long ru_nswap;    // Swaps

    long ru_inblock;  // Block input operations
    long ru_oublock;  // Block output operations

    long ru_msgsnd;  // Messages sent
    long ru_msgrcv;  // Messages received

    long ru_nsignals; // Signals received
    long ru_nvcsw;    // Voluntary context switches
    long ru_nivcsw;   // Involuntary context switches
};
*/
int main() {
    int n, i;
    pid_t pid;
    struct rusage usage;

    printf("Enter number of child processes: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid number.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        pid = fork();

        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }

        if (pid == 0) {
            /* Child process: perform some work */
            for (volatile long j = 0; j < 100000000; j++); // CPU load
            exit(0);
        }
    }

    /* Parent waits for all children */
    for (i = 0; i < n; i++) {
        wait(NULL);
    }

    /* Get cumulative resource usage of all terminated children */
    getrusage(RUSAGE_CHILDREN, &usage);

    double user_time =
        usage.ru_utime.tv_sec + usage.ru_utime.tv_usec / 1000000.0;
    double kernel_time =
        usage.ru_stime.tv_sec + usage.ru_stime.tv_usec / 1000000.0;

    printf("\nTotal CPU time of all child processes:\n");
    printf("User Mode Time   : %.6f seconds\n", user_time);
    printf("Kernel Mode Time : %.6f seconds\n", kernel_time);

    return 0;
}






