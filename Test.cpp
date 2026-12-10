//FCFS

#include <stdio.h>

int main()
{
    int n, i;
    int bt[10], wt[10], tat[10];
    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter Burst Time for P%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    wt[0] = 0;

    for (i = 1; i < n; i++)
    {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    for (i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];

        avg_wt = avg_wt + wt[i];
        avg_tat = avg_tat + tat[i];
    }

    avg_wt = avg_wt / n;
    avg_tat = avg_tat / n;

    printf("\nGantt Chart:\n\n");

    printf("+");
    for (i = 0; i < n; i++)
    {
        printf("-----+");
    }
    printf("\n");

    printf("|");
    for (i = 0; i < n; i++)
    {
        printf(" P%d  |", i + 1);
    }
    printf("\n");

    printf("+");
    for (i = 0; i < n; i++)
    {
        printf("-----+");
    }
    printf("\n");

    printf("0");

    for (i = 0; i < n; i++)
    {
        printf("     %d", tat[i]);
    }

    printf("\n");

    printf("\nProcess\tBT\tWT\tTAT\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\n",
               i + 1, bt[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f\n", avg_wt);
    printf("Average Turnaround Time = %.2f\n", avg_tat);

    return 0;
}


//Priority Scheduling(preemptive)

#include <stdio.h>

int main()
{
    int n, i, time = 0, completed = 0;
    int at[10], bt[10], priority[10], rem[10];
    int wt[10], tat[10];

    int ganttP[100], ganttTime[100];
    int count = 0;
    int highest;

    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter Arrival Time, Burst Time and Priority for P%d: ",
               i + 1);

        scanf("%d %d %d", &at[i], &bt[i], &priority[i]);

        rem[i] = bt[i];
    }

    while (completed < n)
    {
        highest = -1;

        for (i = 0; i < n; i++)
        {
            if (at[i] <= time && rem[i] > 0)
            {
                if (highest == -1 ||
                    priority[i] < priority[highest])
                {
                    highest = i;
                }
            }
        }

        if (highest == -1)
        {
            time++;
            continue;
        }

        ganttP[count] = highest + 1;

        rem[highest]--;
        time++;

        ganttTime[count] = time;
        count++;

        if (rem[highest] == 0)
        {
            completed++;

            tat[highest] = time - at[highest];
            wt[highest] = tat[highest] - bt[highest];
        }
    }

    for (i = 0; i < n; i++)
    {
        avg_wt = avg_wt + wt[i];
        avg_tat = avg_tat + tat[i];
    }

    avg_wt = avg_wt / n;
    avg_tat = avg_tat / n;

    printf("\nGantt Chart:\n\n");

    printf("+");

    for (i = 0; i < count; i++)
    {
        printf("-----+");
    }

    printf("\n");

    printf("|");

    for (i = 0; i < count; i++)
    {
        printf(" P%d  |", ganttP[i]);
    }

    printf("\n");

    printf("+");

    for (i = 0; i < count; i++)
    {
        printf("-----+");
    }

    printf("\n");

    printf("%-6d", 0);

    for (i = 0; i < count; i++)
    {
        printf("%-6d", ganttTime[i]);
    }

    printf("\n");

    printf("\nProcess\tAT\tBT\tPriority\tWT\tTAT\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n",
               i + 1, at[i], bt[i],
               priority[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f\n", avg_wt);
    printf("Average Turnaround Time = %.2f\n", avg_tat);

    return 0;
}

//Priority Scheduling(Non preemptive)

#include <stdio.h>

int main()
{
    int n, i, j;
    int bt[10], priority[10], p[10];
    int wt[10], tat[10];
    int temp;

    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        p[i] = i + 1;

        printf("Enter Burst Time and Priority for P%d: ", p[i]);
        scanf("%d %d", &bt[i], &priority[i]);
    }

    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (priority[i] > priority[j])
            {
                temp = priority[i];
                priority[i] = priority[j];
                priority[j] = temp;

                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    wt[0] = 0;

    for (i = 1; i < n; i++)
    {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    for (i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];

        avg_wt = avg_wt + wt[i];
        avg_tat = avg_tat + tat[i];
    }

    avg_wt = avg_wt / n;
    avg_tat = avg_tat / n;

    printf("\nGantt Chart:\n\n");

    printf("+");
    for (i = 0; i < n; i++)
    {
        printf("-----+");
    }
    printf("\n");

    printf("|");
    for (i = 0; i < n; i++)
    {
        printf(" P%d  |", p[i]);
    }
    printf("\n");

    printf("+");
    for (i = 0; i < n; i++)
    {
        printf("-----+");
    }
    printf("\n");

    printf("0");

    for (i = 0; i < n; i++)
    {
        printf("     %d", tat[i]);
    }

    printf("\n");

    printf("\nProcess\tBT\tWT\tTAT\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\n",
               p[i], bt[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f\n", avg_wt);
    printf("Average Turnaround Time = %.2f\n", avg_tat);

    return 0;
}


//Round Robin

#include <stdio.h>

int main()
{
    int n, i;
    int bt[10], rem[10], wt[10], tat[10];
    int quantum, time = 0;
    int ganttP[100], ganttTime[100];
    int count = 0, done;

    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter Burst Time for P%d: ", i + 1);
        scanf("%d", &bt[i]);

        rem[i] = bt[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    while (1)
    {
        done = 1;

        for (i = 0; i < n; i++)
        {
            if (rem[i] > 0)
            {
                done = 0;

                ganttP[count] = i + 1;

                if (rem[i] > quantum)
                {
                    time = time + quantum;
                    rem[i] = rem[i] - quantum;
                }
                else
                {
                    time = time + rem[i];
                    rem[i] = 0;
                    tat[i] = time;
                }

                ganttTime[count] = time;
                count++;
            }
        }

        if (done == 1)
            break;
    }

    for (i = 0; i < n; i++)
    {
        wt[i] = tat[i] - bt[i];

        avg_wt = avg_wt + wt[i];
        avg_tat = avg_tat + tat[i];
    }

    avg_wt = avg_wt / n;
    avg_tat = avg_tat / n;

    printf("\n\nGantt Chart:\n\n");

    printf("+");
    for (i = 0; i < count; i++)
    {
        printf("-----+");
    }
    printf("\n");

    printf("|");
    for (i = 0; i < count; i++)
    {
        printf(" P%d  |", ganttP[i]);
    }
    printf("\n");

    printf("+");
    for (i = 0; i < count; i++)
    {
        printf("-----+");
    }
    printf("\n");

    printf("%-6d", 0);

    for (i = 0; i < count; i++)
    {
        printf("%-6d", ganttTime[i]);
    }

    printf("\n");

    printf("\nProcess\tBT\tWT\tTAT\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\n",
               i + 1, bt[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f\n", avg_wt);
    printf("Average Turnaround Time = %.2f\n", avg_tat);

    return 0;
}


//SJF

#include <stdio.h>

int main()
{
    int n, i, j;
    int bt[10], p[10], wt[10], tat[10];
    int temp;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        p[i] = i + 1;

        printf("Enter Burst Time for P%d: ", p[i]);
        scanf("%d", &bt[i]);
    }

    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (bt[i] > bt[j])
            {
                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    wt[0] = 0;

    for (i = 1; i < n; i++)
    {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    for (i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];

        avg_wt = avg_wt + wt[i];
        avg_tat = avg_tat + tat[i];
    }

    avg_wt = avg_wt / n;
    avg_tat = avg_tat / n;

    printf("\nGantt Chart:\n\n");

    printf("+");
    for (i = 0; i < n; i++)
    {
        printf("-----+");
    }
    printf("\n");

    printf("|");
    for (i = 0; i < n; i++)
    {
        printf(" P%d  |", p[i]);
    }
    printf("\n");

    printf("+");
    for (i = 0; i < n; i++)
    {
        printf("-----+");
    }
    printf("\n");

    printf("0");

    for (i = 0; i < n; i++)
    {
        printf("     %d", tat[i]);
    }

    printf("\n");

    printf("\nProcess\tBT\tWT\tTAT\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\n",
               p[i], bt[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f\n", avg_wt);
    printf("Average Turnaround Time = %.2f\n", avg_tat);

    return 0;
}


//SRTF


#include <stdio.h>

int main()
{
    int n, i, time = 0, completed = 0;
    int at[10], bt[10], rem[10];
    int wt[10], tat[10];

    int gantt[100], start[100], end[100];
    int count = 0;
    int shortest;

    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter Arrival Time and Burst Time for P%d: ",
               i + 1);
        scanf("%d %d", &at[i], &bt[i]);

        rem[i] = bt[i];
    }

    while (completed < n)
    {
        shortest = -1;

        for (i = 0; i < n; i++)
        {
            if (at[i] <= time && rem[i] > 0)
            {
                if (shortest == -1 ||
                    rem[i] < rem[shortest])
                {
                    shortest = i;
                }
            }
        }

        if (shortest == -1)
        {
            time++;
            continue;
        }

        if (count == 0 || gantt[count - 1] != shortest + 1)
        {
            gantt[count] = shortest + 1;
            start[count] = time;
            count++;
        }

        rem[shortest]--;
        time++;

        end[count - 1] = time;

        if (rem[shortest] == 0)
        {
            completed++;

            tat[shortest] = time - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];
        }
    }

    for (i = 0; i < n; i++)
    {
        avg_wt = avg_wt + wt[i];
        avg_tat = avg_tat + tat[i];
    }

    avg_wt = avg_wt / n;
    avg_tat = avg_tat / n;

    printf("\nGantt Chart:\n\n");

    printf("+");

    for (i = 0; i < count; i++)
    {
        printf("-------+");
    }

    printf("\n");

    printf("|");

    for (i = 0; i < count; i++)
    {
        printf("  P%d   |", gantt[i]);
    }

    printf("\n");

    printf("+");

    for (i = 0; i < count; i++)
    {
        printf("-------+");
    }

    printf("\n");

    printf("%d", start[0]);

    for (i = 0; i < count; i++)
    {
        printf("       %d", end[i]);
    }

    printf("\n");

    printf("\nProcess\tAT\tBT\tWT\tTAT\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i],
               wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f\n", avg_wt);
    printf("Average Turnaround Time = %.2f\n", avg_tat);

    return 0;
}


//Resource Allocation Graph

#include <iostream>
#include <vector>
using namespace std;

bool dfs(int node, vector<vector<int>> &graph,
         vector<bool> &visited, vector<bool> &path)
{
    visited[node] = true;
    path[node] = true;

    for (int next : graph[node])
    {
        // Cycle found
        if (path[next])
            return true;

        if (!visited[next])
        {
            if (dfs(next, graph, visited, path))
                return true;
        }
    }

    path[node] = false;
    return false;
}

int main()
{
    int processes, resources;

    cout << "Enter number of processes: ";
    cin >> processes;

    cout << "Enter number of resources: ";
    cin >> resources;

    int totalNodes = processes + resources;

    vector<vector<int>> graph(totalNodes);

    // Allocation edges
    int allocationEdges;

    cout << "\nEnter number of allocation edges: ";
    cin >> allocationEdges;

    cout << "Enter allocation edges:\n";

    for (int i = 0; i < allocationEdges; i++)
    {
        char r;
        int resource;
        char p;
        int process;

        cin >> r >> resource >> p >> process;

        // R -> P
        int from = processes + resource;
        int to = process;

        graph[from].push_back(to);
    }

    // Request edges
    int requestEdges;

    cout << "\nEnter number of request edges: ";
    cin >> requestEdges;

    cout << "Enter request edges:\n";

    for (int i = 0; i < requestEdges; i++)
    {
        char p;
        int process;
        char r;
        int resource;

        cin >> p >> process >> r >> resource;

        // P -> R
        int from = process;
        int to = processes + resource;

        graph[from].push_back(to);
    }

    // Cycle detection
    vector<bool> visited(totalNodes, false);
    vector<bool> path(totalNodes, false);

    bool cycle = false;

    for (int i = 0; i < totalNodes; i++)
    {
        if (!visited[i])
        {
            if (dfs(i, graph, visited, path))
            {
                cycle = true;
                break;
            }
        }
    }

    if (cycle)
        cout << "\nCycle Detected" << endl;
    else
        cout << "\nNo Cycle" << endl;

    return 0;
}

//circular wait prevent

#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main()
{
    int processes, resources;

    cout << "Enter number of processes: ";
    cin >> processes;

    cout << "Enter number of resources: ";
    cin >> resources;

    // Stores the last resource requested by each process
    vector<int> lastResource(processes, -1);

    int requests;

    cout << "\nResource Order: R0 < R1 < R2 < ...";

    cout << "\n\nEnter number of resource requests: ";
    cin >> requests;

    cout << "\nEnter requests (Example: P0->R0):\n";

    bool violation = false;

    for (int i = 0; i < requests; i++)
    {
        string input;
        cin >> input;

        // Example: P0->R1
        int process = input[1] - '0';
        int resource = input[5] - '0';

        // First resource request
        if (lastResource[process] == -1)
        {
            lastResource[process] = resource;

            cout << input << " : Allowed" << endl;
        }

        // Correct resource order
        else if (resource > lastResource[process])
        {
            lastResource[process] = resource;

            cout << input << " : Allowed" << endl;
        }

        // Resource order violation
        else
        {
            cout << input << " : Order Violated" << endl;

            violation = true;
        }
    }

    cout << "\n------------------------\n";

    if (violation)
    {
        cout << "Violation Detected" << endl;
        cout << "Circular Wait Prevented" << endl;
    }
    else
    {
        cout << "No Violation" << endl;
        cout << "All Resource Orders are Correct" << endl;
    }

    return 0;
}

//single instance

#include <iostream>
#include <vector>
using namespace std;

bool hasCycle(int process,
              vector<vector<int>> &graph,
              vector<bool> &visited,
              vector<bool> &path)
{
    visited[process] = true;
    path[process] = true;

    for (int next : graph[process])
    {
        if (!visited[next])
        {
            if (hasCycle(next, graph, visited, path))
                return true;
        }
        else if (path[next])
        {
            return true;
        }
    }

    path[process] = false;
    return false;
}

int main()
{
    int n, e;

    cout << "\nEnter number of processes: ";
    cin >> n;

    cout << "Enter number of waiting relationships: ";
    cin >> e;

    vector<vector<int>> graph(n);

    cout << "\nEnter waiting relationships\n";
    cout << "Format: P1 P2  -> P1 is waiting for P2\n\n";

    for (int i = 0; i < e; i++)
    {
        int from, to;

        cout << "Relationship " << i + 1 << ": ";
        cin >> from >> to;

        graph[from - 1].push_back(to - 1);
    }

    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << "  -->  ";

        if (graph[i].empty())
        {
            cout << "None";
        }
        else
        {
            for (int j = 0; j < graph[i].size(); j++)
            {
                cout << "P" << graph[i][j] + 1;

                if (j < graph[i].size() - 1)
                    cout << ", ";
            }
        }

        cout << endl;
    }

    // Cycle Detection
    vector<bool> visited(n, false);
    vector<bool> path(n, false);

    bool deadlock = false;

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            if (hasCycle(i, graph, visited, path))
            {
                deadlock = true;
                break;
            }
        }
    }

    if (deadlock)
    {
        cout << "Cycle detected in Wait-for Graph.\n";
        cout << "DEADLOCK EXISTS!\n";
    }
    else
    {
        cout << "No cycle detected in Wait-for Graph.\n";
        cout << "NO DEADLOCK.\n";
    }

        return 0;
}

//several instance

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    vector<int> available(m);
    vector<vector<int>> allocation(n, vector<int>(m));
    vector<vector<int>> request(n, vector<int>(m));

    cout << "\nEnter Available resources:\n";
    for (int j = 0; j < m; j++)
        cin >> available[j];

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << ": ";
        for (int j = 0; j < m; j++)
            cin >> allocation[i][j];
    }

    cout << "\nEnter Request Matrix:\n";
    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << ": ";
        for (int j = 0; j < m; j++)
            cin >> request[i][j];
    }

    vector<int> work = available;
    vector<bool> finish(n, false);

    for (int i = 0; i < n; i++)
    {
        bool allocated = false;

        for (int j = 0; j < m; j++)
        {
            if (allocation[i][j] != 0)
            {
                allocated = true;
                break;
            }
        }

        if (!allocated)
            finish[i] = true;
    }

    while (true)
    {
        bool found = false;

        for (int i = 0; i < n; i++)
        {
            if (!finish[i])
            {
                bool possible = true;

                for (int j = 0; j < m; j++)
                {
                    if (request[i][j] > work[j])
                    {
                        possible = false;
                        break;
                    }
                }

                if (possible)
                {
                    for (int j = 0; j < m; j++)
                        work[j] += allocation[i][j];

                    finish[i] = true;
                    found = true;
                }
            }
        }

        if (!found)
            break;
    }

    bool deadlock = false;

    for (int i = 0; i < n; i++)
    {
        if (!finish[i])
        {
            deadlock = true;
            break;
        }
    }

    if (deadlock)
    {
        cout << "\nDEADLOCK DETECTED\n";
        cout << "Deadlocked Processes: ";

        for (int i = 0; i < n; i++)
        {
            if (!finish[i])
                cout << "P" << i + 1 << " ";
        }

        cout << endl;
    }
    else
    {
        cout << "\nNO DEADLOCK\n";
    }

    return 0;
}

//FIFO


/*
Question: Implement FIFO Page Replacement Algorithm.
*/

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int n, frames;

    cout << "Enter number of pages: ";
    cin >> n;

    vector<int> pages(n);

    cout << "Enter page reference string: ";
    for (int i = 0; i < n; i++)
    {
        cin >> pages[i];
    }

    cout << "Enter number of frames: ";
    cin >> frames;

    vector<int> memory(frames, -1);

    int next = 0;
    int pageFaults = 0;

    for (int i = 0; i < n; i++)
    {
        bool found = false;

        // Check whether page already exists
        for (int j = 0; j < frames; j++)
        {
            if (memory[j] == pages[i])
            {
                found = true;
                break;
            }
        }

        // Page not found: Page Fault
        if (!found)
        {
            memory[next] = pages[i];

            next = (next + 1) % frames;

            pageFaults++;
        }

        cout << "\nPage " << pages[i] << ": ";

        for (int j = 0; j < frames; j++)
        {
            if (memory[j] == -1)
                cout << "- ";
            else
                cout << memory[j] << " ";
        }

        if (!found)
            cout << " Page Fault";
        else
            cout << " Hit";
    }

    cout << "\n\nTotal Page Faults: " << pageFaults << endl;

    return 0;
}


