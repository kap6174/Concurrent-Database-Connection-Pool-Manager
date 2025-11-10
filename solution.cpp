#include <iostream>
#include <condition_variable>
#include <vector>
#include <semaphore.h>
#include <mutex>
#include <atomic>
#include <string>
#include <thread>
#include <chrono>

using namespace std;

// Represents an application thread making a request
struct AppThread
{
    int reqArriveTime; // Time the request arrives
    int queryExecTime; // Time to "execute the query"
    int reqTimeout;    // Patience / Timeout duration
    int id;
};

vector<AppThread> appThreads;
vector<bool> waitingForConn;
vector<chrono::steady_clock::time_point> arrivalTimes;
mutex printMtx;
mutex waitMtx;
sem_t dbConnections; // Semaphore for the connection pool
condition_variable cv;
atomic<int> timeoutCount(0);
chrono::steady_clock::time_point start;

int curTime()
{
    return chrono::duration_cast<chrono::seconds>(
               chrono::steady_clock::now() - start)
        .count();
}

void display(string color, const string &message)
{
    lock_guard<mutex> lock(printMtx);
    string red = "\033[31m", yellow = "\033[33m", white = "\033[37m", green = "\033[32m", reset = "\033[0m";

    if (color == "white")
        cout << white << message << reset << endl;
    else if (color == "green")
        cout << green << message << reset << endl;
    else if (color == "yellow")
        cout << yellow << message << reset << endl;
    else if (color == "red")
        cout << red << message << reset << endl;
    else
        cout << message << reset << endl;
}

// Checks FCFS order
bool canGetConnection(int curId)
{
    auto arrival = arrivalTimes[curId];
    for (size_t i = 0; i < waitingForConn.size(); ++i)
    {
        if (i == curId)
            continue;
        if (waitingForConn[i] && (arrivalTimes[i] < arrival || (arrivalTimes[i] == arrival && i < curId)))
        {
            return false;
        }
    }
    return true;
}

// Tries to acquire a connection from the pool
bool tryGetConnection(int threadId)
{
    unique_lock<mutex> lock(waitMtx);
    if (!canGetConnection(threadId))
        return false;

    if (sem_trywait(&dbConnections) == 0)
    {
        waitingForConn[threadId] = false;
        return true;
    }
    return false;
}

// Simulates query execution
void executeQuery(int threadId, int queryTime)
{
    display("green", "Thread " + to_string(threadId + 1) + " acquires connection, starts query");
    this_thread::sleep_for(chrono::seconds(queryTime));
    display("yellow", "Thread " + to_string(threadId + 1) + " finishes query, releases connection");
    sem_post(&dbConnections); // Release connection back to pool
    cv.notify_all();
}

// The main function for each application thread
void threadTask(int id)
{
    AppThread &thread = appThreads[id];
    this_thread::sleep_for(chrono::seconds(thread.reqArriveTime));

    auto arrival = chrono::steady_clock::now();
    {
        lock_guard<mutex> lock(waitMtx);
        arrivalTimes[thread.id] = arrival;
        waitingForConn[thread.id] = true;
    }
    display("white", "Thread " + to_string(thread.id + 1) + " requests connection");

    auto timeoutTime = arrival + chrono::seconds(thread.reqTimeout);
    
    // Wait until timeout
    while (chrono::steady_clock::now() < timeoutTime)
    {
        if (tryGetConnection(thread.id))
        {
            executeQuery(thread.id, thread.queryExecTime);
            return;
        }
        unique_lock<mutex> waitLock(waitMtx);
        cv.wait_for(waitLock, chrono::milliseconds(100)); // Avoid busy-waiting
    }

    // Final check at the exact moment of timeout
    if (tryGetConnection(thread.id))
    {
        executeQuery(thread.id, thread.queryExecTime);
    }
    else
    {
        lock_guard<mutex> lock(waitMtx);
        waitingForConn[thread.id] = false;
        display("red", "Thread " + to_string(thread.id + 1) + " request timed out");
        timeoutCount += 1;
    }
}

int main()
{
    int n_threads, m_connections;
    cin >> n_threads >> m_connections;

    sem_init(&dbConnections, 0, m_connections);
    appThreads.resize(n_threads);
    waitingForConn.resize(n_threads, false);
    arrivalTimes.resize(n_threads);

    for (int i = 0; i < n_threads; ++i)
    {
        int arrivalTime, queryTime, timeout;
        cin >> arrivalTime >> queryTime >> timeout;
        appThreads[i].reqArriveTime = arrivalTime;
        appThreads[i].queryExecTime = queryTime;
        appThreads[i].reqTimeout = timeout;
        appThreads[i].id = i;
    }

    start = chrono::steady_clock::now();
    vector<thread> threads;
    for (int i = 0; i < n_threads; ++i)
    {
        threads.emplace_back(threadTask, i);
    }

    for (auto &th : threads)
    {
        th.join();
    }

    int timedOutRequests = timeoutCount.load();
    display("white", to_string(timedOutRequests));
    display("white", (timedOutRequests >= 0.25 * n_threads) ? "Yes" : "No");

    sem_destroy(&dbConnections);
    return 0;
}