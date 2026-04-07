#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
#include "methods.h"

int main(void) {
    int parent_to_child[NUM_WORKERS][2];
    int child_to_parent[NUM_WORKERS][2];
    pid_t pids[NUM_WORKERS];

    int total_inside = 0;
    int total_mc_trials = 0;
    double total_trap_area = 0.0;

    for (int i = 0; i < NUM_WORKERS; i++) {
        if (pipe(parent_to_child[i]) == -1) {
            perror("pipe parent_to_child");
            exit(1);
        }
        if (pipe(child_to_parent[i]) == -1) {
            perror("pipe child_to_parent");
            exit(1);
        }
    }

    for (int i = 0; i < NUM_WORKERS; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("fork");
            exit(1);
        }

        if (pids[i] == 0) {
            for (int j = 0; j < NUM_WORKERS; j++) {
                if (j == i) {
                    close(parent_to_child[j][1]);
                    close(child_to_parent[j][0]);
                } else {
                    close(parent_to_child[j][0]);
                    close(parent_to_child[j][1]);
                    close(child_to_parent[j][0]);
                    close(child_to_parent[j][1]);
                }
            }

            srand((unsigned int)(time(NULL) ^ getpid()));

            while (1) {
                job_t job;
                ssize_t bytes_read = read(parent_to_child[i][0], &job, sizeof(job));

                if (bytes_read == 0) {
                    break;
                }
                if (bytes_read != sizeof(job)) {
                    perror("child read");
                    exit(1);
                }

                if (job.command == 0) {
                    break;
                }

                result_t result;
                result.worker_id = job.worker_id;
                result.round = job.round;
                result.method_type = job.method_type;
                result.work_units = job.work_units;
                result.inside = 0;
                result.partial_sum = 0.0;

                if (job.method_type == METHOD_MONTECARLO) {
                    result.inside = run_monte_carlo(job.work_units);
                } else if (job.method_type == METHOD_TRAPEZOID) {
                    result.partial_sum = run_trapezoid(job.start_x, job.end_x, job.work_units);
                }

                if (write(child_to_parent[i][1], &result, sizeof(result)) != sizeof(result)) {
                    perror("child write");
                    exit(1);
                }
            }

            close(parent_to_child[i][0]);
            close(child_to_parent[i][1]);
            exit(0);
        }
    }

    for (int i = 0; i < NUM_WORKERS; i++) {
        close(parent_to_child[i][0]);
        close(child_to_parent[i][1]);
    }

    for (int round = 1; round <= NUM_ROUNDS; round++) {
        printf("\n=== Round %d ===\n", round);

        for (int i = 0; i < NUM_WORKERS; i++) {
            job_t job;
            job.command = 1;
            job.worker_id = i;
            job.round = round;

            if (i < MC_WORKERS) {
                job.method_type = METHOD_MONTECARLO;
                job.work_units = MC_BATCH_SIZE;
                job.start_x = 0.0;
                job.end_x = 0.0;
            } else {
                int trap_index = i - MC_WORKERS;
                double segment = 1.0 / TRAP_WORKERS;

                job.method_type = METHOD_TRAPEZOID;
                job.work_units = TRAP_INTERVALS;
                job.start_x = trap_index * segment;
                job.end_x = (trap_index + 1) * segment;
            }

            if (write(parent_to_child[i][1], &job, sizeof(job)) != sizeof(job)) {
                perror("parent write");
                exit(1);
            }
        }

        int round_inside = 0;
        int round_mc_trials = 0;
        double round_trap_area = 0.0;

        for (int i = 0; i < NUM_WORKERS; i++) {
            result_t result;

            if (read(child_to_parent[i][0], &result, sizeof(result)) != sizeof(result)) {
                perror("parent read");
                exit(1);
            }

            if (result.method_type == METHOD_MONTECARLO) {
                printf("Worker %d [Monte Carlo], round %d: inside=%d trials=%d\n",
                       result.worker_id, result.round, result.inside, result.work_units);

                round_inside += result.inside;
                round_mc_trials += result.work_units;
            } else if (result.method_type == METHOD_TRAPEZOID) {
                printf("Worker %d [Trapezoid], round %d: partial area=%.8f intervals=%d\n",
                       result.worker_id, result.round, result.partial_sum, result.work_units);

                round_trap_area += result.partial_sum;
            }
        }

        total_inside += round_inside;
        total_mc_trials += round_mc_trials;
        total_trap_area += round_trap_area;

        double mc_pi = 4.0 * total_inside / total_mc_trials;
        double trap_pi = 4.0 * (total_trap_area / round);
        double combined_pi = (mc_pi + trap_pi) / 2.0;

        printf("Monte Carlo estimate after round %d: %.6f\n", round, mc_pi);
        printf("Trapezoid estimate after round %d: %.6f\n", round, trap_pi);
        printf("Combined estimate after round %d: %.6f\n", round, combined_pi);
    }

    for (int i = 0; i < NUM_WORKERS; i++) {
        job_t stop_job;
        stop_job.command = 0;
        stop_job.worker_id = i;
        stop_job.round = 0;
        stop_job.method_type = 0;
        stop_job.work_units = 0;
        stop_job.start_x = 0.0;
        stop_job.end_x = 0.0;

        if (write(parent_to_child[i][1], &stop_job, sizeof(stop_job)) != sizeof(stop_job)) {
            perror("parent stop write");
            exit(1);
        }

        close(parent_to_child[i][1]);
        close(child_to_parent[i][0]);
    }

    for (int i = 0; i < NUM_WORKERS; i++) {
        waitpid(pids[i], NULL, 0);
    }

    double final_mc_pi = 4.0 * total_inside / total_mc_trials;
    double final_trap_pi = 4.0 * (total_trap_area / NUM_ROUNDS);
    double final_combined_pi = (final_mc_pi + final_trap_pi) / 2.0;

    printf("\nFinal Monte Carlo estimate = %.6f\n", final_mc_pi);
    printf("Final Trapezoid estimate   = %.6f\n", final_trap_pi);
    printf("Final Combined estimate    = %.6f\n", final_combined_pi);

    return 0;
}