#include <iostream>
#include <pthread.h>
using namespace std;

const int BUFFER_SIZE = 5;
const int TOTAL_ITEMS = 10;

int buffer[BUFFER_SIZE];
int in = 0, out = 0, count = 0;

pthread_mutex_t mutexLock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t notFull = PTHREAD_COND_INITIALIZER;
pthread_cond_t notEmpty = PTHREAD_COND_INITIALIZER;

void* producer(void* arg) {
    for (int item = 1; item <= TOTAL_ITEMS; item++) {
        pthread_mutex_lock(&mutexLock);

        while (count == BUFFER_SIZE) {
            pthread_cond_wait(&notFull, &mutexLock);
        }

        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        count++;

        cout << "Produced: " << item << endl;

        pthread_cond_signal(&notEmpty);
        pthread_mutex_unlock(&mutexLock);
    }

    //termination signal
    pthread_mutex_lock(&mutexLock);

    while (count == BUFFER_SIZE) {
        pthread_cond_wait(&notFull, &mutexLock);
    }

    buffer[in] = -1;
    in = (in + 1) % BUFFER_SIZE;
    count++;

    pthread_cond_signal(&notEmpty);
    pthread_mutex_unlock(&mutexLock);

    return nullptr;
}

void* consumer(void* arg) {
    while (true) {
        pthread_mutex_lock(&mutexLock);

        while (count == 0) {
            pthread_cond_wait(&notEmpty, &mutexLock);
        }

        int item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        count--;

        pthread_cond_signal(&notFull);
        pthread_mutex_unlock(&mutexLock);

        if (item == -1) {
            break;
        }

        cout << "Consumed: " << item << endl;
    }

    return nullptr;
}

int main() {
    pthread_t producerThread, consumerThread;

    if (pthread_create(&producerThread, nullptr, producer, nullptr) != 0) {
        cerr << "Failed to create producer thread." << endl;
        return 1;
    }

    if (pthread_create(&consumerThread, nullptr, consumer, nullptr) != 0) {
        cerr << "Failed to create consumer thread." << endl;
        pthread_join(producerThread, nullptr);
        return 1;
    }

    pthread_join(producerThread, nullptr);
    pthread_join(consumerThread, nullptr);

    pthread_mutex_destroy(&mutexLock);
    pthread_cond_destroy(&notFull);
    pthread_cond_destroy(&notEmpty);

    cout << "Producer-consumer process completed." << endl;

    return 0;
}