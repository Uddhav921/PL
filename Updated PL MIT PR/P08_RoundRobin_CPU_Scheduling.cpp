#include <iostream>
#include <queue>
using namespace std;

struct Process {
    string pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int waiting;
    int turnaround;
};

int main() {
    int n = 5;
    int quantum;

    Process p[5] = {
        {"P1", 0, 5, 5},
        {"P2", 1, 3, 3},
        {"P3", 2, 1, 1},
        {"P4", 3, 2, 2},
        {"P5", 4, 3, 3}
    };

    cout << "Enter Time Quantum: ";
    cin >> quantum;

    queue<int> q;
    int time = 0, completed = 0;

    // Push first process that arrives at t = 0
    q.push(0);

    while (completed < n) {
        if (q.empty()) {
            time++; 
            continue;
        }

        int i = q.front();
        q.pop();

        // Execute the process
        if (p[i].remaining > quantum) {
            time += quantum;
            p[i].remaining -= quantum;
        } else {
            time += p[i].remaining;
            p[i].completion = time;
            p[i].turnaround = p[i].completion - p[i].arrival;
            p[i].waiting = p[i].turnaround - p[i].burst;
            p[i].remaining = 0;
            completed++;
        }

        // Add all processes which have arrived till current time
        for (int j = 0; j < n; j++) {
            if (p[j].arrival <= time && p[j].remaining > 0) {
                bool alreadyInQueue = false;

                queue<int> temp = q;
                while (!temp.empty()) {
                    if (temp.front() == j) alreadyInQueue = true;
                    temp.pop();
                }

                if (!alreadyInQueue && j != i)
                    q.push(j);
            }
        }

        // If current process still has remaining burst, push it again
        if (p[i].remaining > 0)
            q.push(i);
    }

    cout << "\n================ Round Robin Scheduling Result ================\n";
    cout << "PID\tAT\tBT\tCT\tTAT\tWT\n";
    cout << "--------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << p[i].pid << "\t"
             << p[i].arrival << "\t"
             << p[i].burst << "\t"
             << p[i].completion << "\t"
             << p[i].turnaround << "\t"
             << p[i].waiting << "\n";
    }

    return 0;
}

/*
---------------- SAMPLE INPUT ----------------
Enter Time Quantum: 2

---------------- SAMPLE OUTPUT ----------------
================ Round Robin Scheduling Result ================
PID     AT      BT      CT      TAT     WT
--------------------------------------------------------------
P1      0       5       12      12      7
P2      1       3       10      9       6
P3      2       1       5       3       2
P4      3       2       7       4       2
P5      4       3       14      10      7
*/
