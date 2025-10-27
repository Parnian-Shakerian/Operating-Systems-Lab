#include <stdio.h>

int main() {
    int bankers_array[5][5];
    int max_requesred[5][5];
    int available[5];
    int allocation[5] = {0, 0, 0, 0, 0};
    int max_result[5], running[5], safe = 0;
    int counter = 0, i, j, exec, resources, processes, k = 1;
    
    printf("\nThe number of processes is: ");
    scanf("%d", &processes);

    for (i = 0; i < processes; i++) { 
        running[i] = 1; 
        counter++;
    }

    printf("\nThe number of resources is: ");
    scanf("%d", &resources);

    printf("\nClaim vector: ");
    for (i = 0; i < resources; i++) {
        scanf("%d", &max_result[i]);
    }

    printf("\nEnter allocated resource table:\n");
    for (i = 0; i < processes; i++) {
        for (j = 0; j < resources; j++) {
            scanf("%d", &bankers_array[i][j]);
        }
    }

    printf("\nEnter maximum claim table:\n");
    for (i = 0; i < processes; i++) {
        for (j = 0; j < resources; j++) {
            scanf("%d", &max_requesred[i][j]);
        }
    }

    printf("\nThe claim vector is: ");
    for (i = 0; i < resources; i++) {
        printf("\t%d", max_result[i]);
    }

    printf("\nThe allocated resource table:\n");
    for (i = 0; i < processes; i++) {
        for (j = 0; j < resources; j++) {
            printf("\t%d", bankers_array[i][j]);
        }
        printf("\n");
    }

    printf("\nThe maximum claim table:\n");
    for (i = 0; i < processes; i++) {
        for (j = 0; j < resources; j++) {
            printf("\t%d", max_requesred[i][j]);
        }
        printf("\n");
    }

    for (i = 0; i < processes; i++) {
        for (j = 0; j < resources; j++) {
            allocation[j] += bankers_array[i][j];
        }
    }

    printf("\nAllocated resources:");
    for (i = 0; i < resources; i++) {
        printf("\t%d", allocation[i]);
    }

    for (i = 0; i < resources; i++) {
        available[i] = max_result[i] - allocation[i];
    }

    printf("\nAvailable resources:");
    for (i = 0; i < resources; i++) {
        printf("\t%d", available[i]);
    }
    printf("\n");

    while (counter != 0) {
        safe = 0;
        for (i = 0; i < processes; i++) {
            if (running[i]) {
                exec = 1;
                for (j = 0; j < resources; j++) {
                    if (max_requesred[i][j] - bankers_array[i][j] > available[j]) {
                        exec = 0;
                        break;
                    }
                }
                if (exec) {
                    printf("\nProcess%d is executing\n", i + 1);
                    running[i] = 0;
                    counter--;
                    safe = 1;
                    for (j = 0; j < resources; j++) {
                        available[j] += bankers_array[i][j];
                    }
                    break;
                }
            }
        }
        if (!safe) {
            printf("\nThe process is in unsafe state.\n");
            break;
        } else {
            printf("\nThe process is in safe state\n");
            printf("Available vector:");
            for (i = 0; i < resources; i++) {
                printf("\t%d", available[i]);
            }
            printf("\n");
        }
    }
    return 0;
}
