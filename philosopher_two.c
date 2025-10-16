#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
static void sleep_ms(unsigned ms) { Sleep(ms); }
#else
#include <unistd.h>
static void sleep_ms(unsigned ms) {
    usleep(ms * 1000); // convert ms to microseconds
}
#endif

#define NUM_PHIL 2
#define ROUNDS 5

static pthread_mutex_t forks[NUM_PHIL];

static void think(int id) {
    sleep_ms(100 + rand() % 200);  // think 100–300 ms
}

static void eat(int id) {
    sleep_ms(100 + rand() % 200);  // eat 100–300 ms
}

static void *philosopher(void *arg) {
    int id = *(int *)arg;
    int left = id;
    int right = (id + 1) % NUM_PHIL;

    for (int r = 1; r <= ROUNDS; r++) {
        think(id);

        int first = left < right ? left : right;
        int second = left < right ? right : left;

        // lock in a fixed order to avoid deadlock
        pthread_mutex_lock(&forks[first]);
        pthread_mutex_lock(&forks[second]);

        printf("Philosopher %d is eating round %d\n", id, r);
        eat(id);

        pthread_mutex_unlock(&forks[second]);
        pthread_mutex_unlock(&forks[first]);

        printf("Philosopher %d finished round %d, now thinking\n", id, r);
    }
    return NULL;
}

int main(void) {
    srand((unsigned int)time(NULL));
    setvbuf(stdout, NULL, _IOLBF, 0); // line-buffered output

    for (int i = 0; i < NUM_PHIL; i++) {
        if (pthread_mutex_init(&forks[i], NULL) != 0) {
            perror("mutex init");
            return 1;
        }
    }

    pthread_t tids[NUM_PHIL];
    int ids[NUM_PHIL] = {0, 1};

    for (int i = 0; i < NUM_PHIL; i++) {
        if (pthread_create(&tids[i], NULL, philosopher, &ids[i]) != 0) {
            perror("pthread_create");
            return 1;
        }
    }

    for (int i = 0; i < NUM_PHIL; i++) {
        pthread_join(tids[i], NULL);
    }

    for (int i = 0; i < NUM_PHIL; i++) {
        pthread_mutex_destroy(&forks[i]);
    }
    return 0;
}
