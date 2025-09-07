#include <stdio.h>
#include <stdlib.h>
#include <threads.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5
sem_t chopstick[N];

int philosopher(void *num) {
    int id = *(int *)num;
    while (1) {
        printf("Philosopher %d is Thinking\n", id);
        sleep(1);

        // pick chopsticks
        sem_wait(&chopstick[id]);
        sem_wait(&chopstick[(id + 1) % N]);

        printf("Philosopher %d is Eating\n", id);
        sleep(2);

        // put down chopsticks
        sem_post(&chopstick[id]);
        sem_post(&chopstick[(id + 1) % N]);

        printf("Philosopher %d finished Eating\n", id);
    }
    return 0;
}

int main() {
    thrd_t tid[N];
    int phil[N];

    for (int i = 0; i < N; i++) {
        sem_init(&chopstick[i], 0, 1);
        phil[i] = i;
    }

    for (int i = 0; i < N; i++) {
        thrd_create(&tid[i], philosopher, &phil[i]);
    }

    for (int i = 0; i < N; i++) {
        thrd_join(tid[i], NULL);
    }

    return 0;
}
