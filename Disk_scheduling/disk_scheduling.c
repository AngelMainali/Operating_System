#include <stdio.h>
#include <stdlib.h>

void FCFS(int arr[], int n, int head) {
    int seek = 0;
    printf("\nFCFS Disk Scheduling:\n");
    printf("Sequence: %d", head);
    for (int i = 0; i < n; i++) {
        seek += abs(arr[i] - head);
        head = arr[i];
        printf(" -> %d", head);
    }
    printf("\nTotal Seek Time = %d\n", seek);
    printf("Average Seek Time = %.2f\n", (float)seek / n);
}

void SSTF(int arr[], int n, int head) {
    int seek = 0, completed = 0;
    int visited[100] = {0};
    printf("\nSSTF Disk Scheduling:\n");
    printf("Sequence: %d", head);

    while (completed < n) {
        int min = 1e9, idx = -1;
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                int dist = abs(arr[i] - head);
                if (dist < min) {
                    min = dist;
                    idx = i;
                }
            }
        }
        seek += abs(arr[idx] - head);
        head = arr[idx];
        visited[idx] = 1;
        completed++;
        printf(" -> %d", head);
    }

    printf("\nTotal Seek Time = %d\n", seek);
    printf("Average Seek Time = %.2f\n", (float)seek / n);
}

void SCAN(int arr[], int n, int head, int disk_size, int direction) {
    int seek = 0;
    int temp[100], x = 0;
    printf("\nSCAN Disk Scheduling:\n");
    printf("Sequence: %d", head);

    // Sort request array
    for (int i = 0; i < n; i++) temp[i] = arr[i];
    temp[n++] = 0; 
    temp[n++] = disk_size - 1;
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            if (temp[i] > temp[j]) {
                int t = temp[i]; temp[i] = temp[j]; temp[j] = t;
            }
        }
    }

    // Find head position
    int pos = 0;
    for (int i = 0; i < n; i++) {
        if (head < temp[i]) {
            pos = i;
            break;
        }
    }

    // Move towards right
    if (direction == 1) {
        for (int i = pos; i < n; i++) {
            seek += abs(temp[i] - head);
            head = temp[i];
            printf(" -> %d", head);
        }
        for (int i = pos-1; i >= 0; i--) {
            seek += abs(temp[i] - head);
            head = temp[i];
            printf(" -> %d", head);
        }
    }
    // Move towards left
    else {
        for (int i = pos-1; i >= 0; i--) {
            seek += abs(temp[i] - head);
            head = temp[i];
            printf(" -> %d", head);
        }
        for (int i = pos; i < n; i++) {
            seek += abs(temp[i] - head);
            head = temp[i];
            printf(" -> %d", head);
        }
    }

    printf("\nTotal Seek Time = %d\n", seek);
    printf("Average Seek Time = %.2f\n", (float)seek / (n-2));
}

int main() {
    int n, head, disk_size, direction;
    printf("Enter number of requests: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter request sequence: ");
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
    printf("Enter initial head position: ");
    scanf("%d", &head);
    printf("Enter disk size: ");
    scanf("%d", &disk_size);
    printf("Enter head direction (1=right, 0=left): ");
    scanf("%d", &direction);

    FCFS(arr, n, head);
    SSTF(arr, n, head);
    SCAN(arr, n, head, disk_size, direction);

    return 0;
}
