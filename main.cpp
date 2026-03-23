#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <fstream>

using namespace std;

// this struct keeps the main data for each process
struct Process {
    int id;
    int arrivalTime;
    int burstTime;
};

// this function sorts processes by arrival time
// if two arrive at the same time, smaller id comes first
bool compareArrival(Process a, Process b) {
    if (a.arrivalTime == b.arrivalTime) {
        return a.id < b.id;
    }
    return a.arrivalTime < b.arrivalTime;
}

void findWaitingTimeFCFS(vector<Process> p, vector<int>& wt) {
    // sort processes before starting fcfs
    sort(p.begin(), p.end(), compareArrival);

    int currentTime = 0;

    for (int i = 0; i < p.size(); i++) {
        // if cpu is idle, move time to the next arrival
        if (currentTime < p[i].arrivalTime) {
            currentTime = p[i].arrivalTime;
        }

        // waiting time = start time - arrival time
        wt[i] = currentTime - p[i].arrivalTime;
        currentTime = currentTime + p[i].burstTime;
    }
}

void findWaitingTimeSJF(vector<Process> p, vector<int>& wt) {
    // sort first so arrival order is clear
    sort(p.begin(), p.end(), compareArrival);

    int n = p.size();
    // this marks which processes are already done
    vector<bool> finished(n , false);

    int completed = 0;
    int currentTime = 0;

    while (completed < n) {
        int index = -1;

        // find the shortest job among arrived processes
        for (int i = 0; i < n; i++) {
            if (finished[i] == false && p[i].arrivalTime <= currentTime) {
                if (index == -1 || p[i].burstTime < p[index].burstTime) {
                    index = i;
                }
            }
        }

        // if nothing has arrived yet, move time forward
        if (index == -1) {
            currentTime++;
        }
        else {
            // calculate waiting time for selected process
            wt[index] = currentTime - p[index].arrivalTime;
            currentTime = currentTime + p[index].burstTime;
            finished[index] = true;
            completed++;
        }
    }
}

void findWaitingTimeRR(vector<Process> p, vector<int>& wt, int quantum) {
    // sort processes by arrival time first
    sort(p.begin(), p.end(), compareArrival);

    int n = p.size();
    vector<int> remainingBurst(n);
    vector<int> finishTime(n , 0);

    for (int i = 0; i < n; i++) {
        // at the start, remaining burst = full burst
        remainingBurst[i] = p[i].burstTime;
    }

    // queue is used because round robin works in turns
    queue<int> q;
    int currentTime = p[0].arrivalTime;
    int nextProcess = 0;
    int completed = 0;

    // push all processes that already arrived
    while (nextProcess < n && p[nextProcess].arrivalTime <= currentTime) {
        q.push(nextProcess);
        nextProcess++;
    }

    while (completed < n) {
        if (q.empty()) {
            // if queue is empty, jump to next process arrival
            currentTime = p[nextProcess].arrivalTime;

            while (nextProcess < n && p[nextProcess].arrivalTime <= currentTime) {
                q.push(nextProcess);
                nextProcess++;
            }
        }

        int i = q.front();
        q.pop();

        // process runs for quantum or remaining time
        int runTime = min(quantum, remainingBurst[i]);
        remainingBurst[i] = remainingBurst[i] - runTime;
        currentTime = currentTime + runTime;

        // add any new process that arrived during execution
        while (nextProcess < n && p[nextProcess].arrivalTime <= currentTime) {
            q.push(nextProcess);
            nextProcess++;
        }

        if (remainingBurst[i] > 0) {
            // put process back if it still needs cpu time
            q.push(i);
        }
        else {
            finishTime[i] = currentTime;
            completed++;
        }
    }

    for (int i = 0; i < n; i++) {
        // waiting time = finish time - arrival time - burst time
        wt[i] = finishTime[i] - p[i].arrivalTime - p[i].burstTime;
    }
}

double findAverageTime(vector<int> wt) {
    int total = 0;

    for (int i = 0; i < wt.size(); i++) {
        // add all waiting times together
        total = total + wt[i];
    }

    return (double) total / wt.size();
}

void saveResultsToCSV(double fcfs, double sjf, double rr) {
    ofstream file("results.csv");

    // write the results in csv format
    file << "algorithm,average waiting time\n";
    file << "fcfs," << fcfs << "\n";
    file << "sjf," << sjf << "\n";
    file << "round robin," << rr << "\n";

    file.close();
}

int main() {
    int n;
    cin >> n;

    // stop if number of processes is invalid
    if (cin.fail() || n <= 0) {
        return 0;
    }

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        // assign process id and read input values
        p[i].id = i + 1;
        cin >> p[i].arrivalTime;
        cin >> p[i].burstTime;
    }

    int quantum;
    cin >> quantum;

    // stop if quantum is invalid
    if (cin.fail() || quantum <= 0) {
        return 0;
    }

    vector<int> wtFCFS(n , 0);
    vector<int> wtSJF(n , 0);
    vector<int> wtRR(n , 0);

    // call all three scheduling functions
    findWaitingTimeFCFS(p, wtFCFS);
    findWaitingTimeSJF(p, wtSJF);
    findWaitingTimeRR(p, wtRR, quantum);

    double avgFCFS = findAverageTime(wtFCFS);
    double avgSJF = findAverageTime(wtSJF);
    double avgRR = findAverageTime(wtRR);

    cout << fixed << setprecision(2);
    cout << "fcfs average waiting time = " << avgFCFS << endl;
    cout << "sjf average waiting time = " << avgSJF << endl;
    cout << "round robin average waiting time = " << avgRR << endl;

    // save final averages in the csv file
    saveResultsToCSV(avgFCFS, avgSJF, avgRR);

    return 0;
}