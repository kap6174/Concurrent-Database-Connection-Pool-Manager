# SyncPool - Concurrent Database Connection Pool Manager

## **Program Description**

This program simulates a high-concurrency scenario where multiple **application threads** request connections from a limited **database pool** following a First-Come-First-Serve (FCFS) strategy. Each thread has specific attributes such as request arrival time, query execution time, and a **request timeout**. The program handles resource contention (limited connections) using semaphores and ensures fair usage based on arrival times and request timeouts.

---

## **Algorithm**

1.  **Input Parsing**:
    * Read the number of **application threads** (`n`) and **database connections** (`m`).
    * For each thread, read its request arrival time, query execution time, and request timeout duration.

2.  **Initialization**:
    * Initialize a semaphore with `m` as the maximum number of concurrent database connections.
    * Create vectors to track thread states (waiting, arrival times).

3.  **Request and Waiting Logic**:
    * Each application thread starts after its respective arrival time.
    * Threads mark themselves as "waiting" upon arrival and are timestamped.
    * They wait for a database connection until their request timeout is exceeded.

4.  **Connection Allocation**:
    * Threads attempt to acquire a connection using a semaphore.
    * If they cannot acquire a connection, they repeatedly check if they are the next eligible user based on their arrival time and timeout constraints.

5.  **Query Execution**:
    * Once a thread acquires a connection, it "executes the query" for the specified time.
    * After execution, the thread releases the connection back to the pool.

6.  **Request Timeout**:
    * If a thread's timeout is exceeded before getting a connection, it "fails" and stops waiting.

7.  **Final Reporting**:
    * Count and display the number of threads whose requests timed out.
    * Determine if at least 25% of the threads failed, displaying "Yes" if true, else "No".

---

## **Implementation Details**

### **Concurrency Management**:
* **Threads**: Each application request is represented as a thread, simulating independent requests and query execution.
* **Semaphores**: Control access to the connection pool, ensuring no more than `m` threads use connections simultaneously.
* **Mutexes and Condition Variables**:
    * Mutexes ensure safe access to shared resources like waiting states and arrival times.
    * Condition variables allow threads to wait efficiently and check for connection availability periodically, avoiding busy-waiting.

### **Timing and Synchronization**:
* `std::chrono` is used to handle timing for request arrival, timeouts, and query execution.
* Threads' operations are synchronized using mutexes and a shared `condition_variable`.

### **Key Functions**:
1.  `display`: Displays log messages with color coding (e.g., green for query start, red for timeout).
2.  `canUseMachine`: Checks if a thread is next in line for a connection based on arrival time.
3.  `tryUseMachine`: Attempts to allocate a connection to a thread if it is eligible.
4.  `wash`: Simulates the query execution operation for a thread.

---

## **Usage Instructions**

### **Local Machine Execution**
1.  Save the code in a file named `solution.cpp`.
2.  Compile the program:
    ```bash
    g++ solution.cpp -o solution
    ```
3.  Run the program:
    ```bash
    ./solution
    ```

### **Execution on IIIT Abacus (ADA)**
1.  SSH into the ADA server:
    ```bash
    ssh cs3304.019@abacus.iiit.ac.in
    ```
2.  Enter the password when prompted.
3.  Navigate to the directory:
    ```bash
    cd 2024201018_assignment_5
    ```
4.  Compile the code with thread support:
    ```bash
    g++ -std=c++11 -pthread solution.cpp -o solution
    ```
5.  Execute the compiled program:
    ```bash
    ./solution
    ```

---

## **Inputs and Outputs**

### **Inputs**
1.  **First Line**: Number of application threads (`n`) and number of DB connections (`m`).
2.  **Next `n` Lines**: Each line contains:
    * Request arrival time (`arTime`)
    * Query execution time (`wshTime`)
    * Request timeout (`p`)

### **Outputs**
1.  Logs indicating thread request, query start, query completion, or request timeout.
2.  Total number of threads whose requests timed out.
3.  Whether at least 25% of requests timed out (`Yes` or `No`).

---

## **Example**

### **Input**
```plaintext
5 2
6 3 5
3 4 3
6 5 2
2 9 6
8 5 2
```

### **Output**
```plaintext
Thread 4 requests connection
Thread 4 acquires connection, starts query
Thread 2 requests connection
Thread 2 acquires connection, starts query
Thread 1 requests connection
Thread 3 requests connection
Thread 2 finishes query, releases connection
Thread 1 acquires connection, starts query
Thread 5 requests connection
Thread 3 request timed out
Thread 1 finishes query, releases connection
Thread 5 acquires connection, starts query
Thread 4 finishes query, releases connection
Thread 5 finishes query, releases connection
1
No
```

---

## **Observations and Insights**

- The simulation is thread-safe and handles contention fairly.
- Threads time out only when all connections are busy beyond their timeout period.
- Proper synchronization ensures orderly operation and adherence to the FCFS rule.

---

## **Conclusion**

This program effectively demonstrates the use of multithreading, semaphores, and synchronization in solving real-world resource-sharing problems. It ensures fairness and accurate simulation of resource contention scenarios.
