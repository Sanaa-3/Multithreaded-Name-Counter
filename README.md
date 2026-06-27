# Countnames Threaded

A C program that reads multiple files in parallel using POSIX threads and counts the occurrences of each name across all files. Designed to demonstrate safe concurrent access to shared data using mutex locks.

## Features
- Spawns one thread per input file (up to 3 files) to read and process data concurrently
- Uses a custom hash table to track name frequency counts across all threads
- Synchronizes shared data access with mutex locks to prevent race conditions
- Thread-safe logging system that timestamps every log entry with thread ID and process ID
- Gracefully handles empty lines and file open failures per thread

## File Structure
- `main()` validates arguments, spawns a thread per input file, and joins all threads before printing final results
- `thread_runner()` runs on each thread, opens its assigned file, reads it line by line, and inserts each name into the shared hash table
- `insert_name()` hashes each name and inserts or increments its count in the shared hash table, protected by a mutex lock
- `hash()` a simple string hashing function used to index into the hash table
- `logprint()` thread-safe logging function that prints timestamped messages including thread ID and process ID
- `print_name_counts()` prints the final tally of all name occurrences after all threads complete

## How to Compile
```
gcc -pthread countnames_threaded.c -o countnames_threaded
```

## How to Run
```
./countnames_threaded file1.txt [file2.txt] [file3.txt]
```

Accepts 1 to 3 input files. Each file should contain one name per line.

Example:
```
./countnames_threaded names1.txt names2.txt
```

## Expected Output Sample
```
===================== Log Messages =====================
create first thread
create second thread
Logindex 1, thread 140234567891200, PID 12345, 12/05/2025 03:42:10 pm: opened file names1.txt
Logindex 2, thread 140234567891201, PID 12345, 12/05/2025 03:42:10 pm: opened file names2.txt
Thread 1 exited
Thread 2 exited

===================== Name Counts =====================
Sanaa: 3
Adelyn: 2
...
```

## Authors
Sanaa Stanezai, Adelyn Tam,
