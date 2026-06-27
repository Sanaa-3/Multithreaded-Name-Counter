/**
* Description: countnames_threaded program to read files in parallel and count name occurrences using threads.
* Author names: Adelyn Tam, Sanaa Stanezai
* Author emails: adelyn.tam@sjsu.edu, sanaa.stanezai@sjsu.edu
* Creation date: 05/11/2025
* Last modified date: 05/12/2025
**/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#include <stdint.h>

// Mutex locks
pthread_mutex_t tlock1 = PTHREAD_MUTEX_INITIALIZER; // Lock for log index
pthread_mutex_t tlock3 = PTHREAD_MUTEX_INITIALIZER; // Lock for name counts

void* thread_runner(void* arg);
void logprint(char *msg);

// Thread handles
pthread_t *threads; 

// Log index variable
int logindex = 0;
int *logip = &logindex;

// Name-count struct and hash table array
struct NAME_STRUCT {
    char name[30];
    int count;
};
typedef struct NAME_STRUCT THREAD_NAME;
THREAD_NAME names_counts[100];

// Simple hash function
unsigned int hash(char *str) {
    unsigned int hash = 0;
    while (*str) {
        hash = (hash * 31) + *str;
        str++;
    }
    return hash % 100;
}

// Insert or increment name in hash table
void insert_name(char *name) {
    unsigned int index = hash(name);
    int i;

    pthread_mutex_lock(&tlock3);

    for (i = 0; i < 100; i++) {
        unsigned int try = (index + i) % 100;
        if (names_counts[try].count == 0) {
            strcpy(names_counts[try].name, name);
            names_counts[try].count = 1;
            break;
        } else if (strcmp(names_counts[try].name, name) == 0) {
            names_counts[try].count++;
            break;
        }
    }

    pthread_mutex_unlock(&tlock3);
}

// Print name counts
void print_name_counts() {
    printf("\n===================== Name Counts =====================\n");
    for (int i = 0; i < 100; i++) {
        if (names_counts[i].count > 0) {
            printf("%s: %d\n", names_counts[i].name, names_counts[i].count);
        }
    }
}

// logprint function
void logprint(char *msg) {
    pthread_mutex_lock(&tlock1);

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    pthread_t tid = pthread_self();
    pid_t pid = getpid();

    (*logip)++;

    printf("Logindex %d, thread %lu, PID %d, %02d/%02d/%04d %02d:%02d:%02d %s: %s\n",
       *logip,
       (unsigned long)(uintptr_t)(tid),
       pid,
       t->tm_mday,
       t->tm_mon + 1,
       t->tm_year + 1900,
       (t->tm_hour % 12 == 0) ? 12 : t->tm_hour % 12,
       t->tm_min,
       t->tm_sec,
       (t->tm_hour >= 12) ? "pm" : "am",
       msg);

    fflush(stdout);

    pthread_mutex_unlock(&tlock1);
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 4) {
        printf("Usage: %s file1 [file2] [file3]\n", argv[0]);
        exit(1);
    }

    printf("===================== Log Messages =====================\n");

    // Allocate memory for threads
    threads = malloc((argc - 1) * sizeof(pthread_t));

    // Create threads to process each file
    for (int i = 1; i < argc; i++) {
        printf("create %s thread\n", (i == 1) ? "first" : "second"); // "create first thread", "create second thread", etc.
        pthread_create(&threads[i-1], NULL, thread_runner, argv[i]);
    }

    // Join all threads
    for (int i = 0; i < argc - 1; i++) {
        pthread_join(threads[i], NULL);
        printf("Thread %d exited\n", i + 1); // "Thread 1 exited", "Thread 2 exited"
    }

    // Print final name counts
    print_name_counts();

    // Free allocated memory for threads
    free(threads);

    exit(0);
}

// Thread function
void* thread_runner(void* arg) {
    char *filename = (char*) arg;
    char logmsg[200];

    //pthread_t tid = pthread_self();

    // Log thread creation and file opening
    snprintf(logmsg, sizeof(logmsg), "opened file %s", filename);
    logprint(logmsg);

    // Open file for reading
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        snprintf(logmsg, sizeof(logmsg), "failed to open %s", filename);
        logprint(logmsg);
        pthread_exit(NULL);
    }

    char line[100];
    int linenum = 0;

    // Read lines from file
    while (fgets(line, sizeof(line), fp)) {
        linenum++;
        line[strcspn(line, "\r\n")] = '\0'; // Remove newline character

        // Handle empty lines
        if (strlen(line) == 0) {
            snprintf(logmsg, sizeof(logmsg),
                     "Warning — file %s line %d is empty.", filename, linenum);
            //logprint(logmsg);
            continue;
        }

        // Insert name into hash table
        insert_name(line);
    }

    fclose(fp);

    pthread_exit(NULL);
}
