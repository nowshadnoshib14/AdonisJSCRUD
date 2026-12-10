//Bankers
#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int n, m;

    cout << "Enter Number of Processes: ";
    cin >> n;

    cout << "Enter Number of Resource Types: ";
    cin >> m;

    vector<char> Resource(m);

    vector<vector<int>> Allocation(n, vector<int>(m));
    vector<vector<int>> Max(n, vector<int>(m));
    vector<vector<int>> Need(n, vector<int>(m));

    vector<int> Available(m), Work(m);
    vector<bool> Finish(n, false);
    vector<int> SafeSequence(n);

    // Resource Names
    cout << "\nEnter Resource Names: ";

    for (int j = 0; j < m; j++)
    {
        cin >> Resource[j];
    }

    // Step 1: Allocation Matrix
    cout << "\nStep 1: Enter Allocation Matrix\n\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << i << ": ";

        for (int j = 0; j < m; j++)
        {
            cin >> Allocation[i][j];
        }
    }

    // Step 2: Maximum Need Matrix
    cout << "\nStep 2: Enter Maximum Need Matrix\n\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << i << ": ";

        for (int j = 0; j < m; j++)
        {
            cin >> Max[i][j];
        }
    }

    // Step 3: Available Resources
    cout << "\nStep 3: Enter Available Resources\n\n";

    for (int j = 0; j < m; j++)
    {
        cout << Resource[j] << " ";
    }

    cout << ": ";

    for (int j = 0; j < m; j++)
    {
        cin >> Available[j];
    }

    // Calculate Need Matrix
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            Need[i][j] = Max[i][j] - Allocation[i][j];
        }
    }

    // Initialize Work
    Work = Available;

    // Safety Algorithm
    int count = 0;

    while (count < n)
    {
        bool found = false;

        for (int i = 0; i < n; i++)
        {
            if (Finish[i] == false)
            {
                bool canExecute = true;

                for (int j = 0; j < m; j++)
                {
                    if (Need[i][j] > Work[j])
                    {
                        canExecute = false;
                        break;
                    }
                }

                if (canExecute)
                {
                    for (int j = 0; j < m; j++)
                    {
                        Work[j] += Allocation[i][j];
                    }

                    Finish[i] = true;
                    SafeSequence[count] = i;
                    count++;

                    found = true;
                }
            }
        }

        if (found == false)
        {
            break;
        }
    }

    if (count == n)
    {
        cout << "System is in SAFE STATE.\n\n";

        cout << "Safe Sequence:\n";

        for (int i = 0; i < n; i++)
        {
            cout << "P" << SafeSequence[i];

            if (i != n - 1)
            {
                cout << " -> ";
            }
        }

        cout << endl;
    }
    else
    {
        cout << "System is in UNSAFE STATE.\n\n";
        cout << "No Safe Sequence exists.\n";
    }

    return 0;
}

//LRU


/*
Question: Implement LRU (Least Recently Used)
Page Replacement Algorithm using Counter.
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
    vector<int> counter(frames, -1);

    int pageFaults = 0;
    int time = 0;

    for (int i = 0; i < n; i++)
    {
        bool found = false;
        int position = -1;

        // Check whether page already exists
        for (int j = 0; j < frames; j++)
        {
            if (memory[j] == pages[i])
            {
                found = true;
                position = j;
                break;
            }
        }

        // Page Hit
        if (found)
        {
            counter[position] = time;
        }

        // Page Fault
        else
        {
            int replace = -1;

            // Find an empty frame
            for (int j = 0; j < frames; j++)
            {
                if (memory[j] == -1)
                {
                    replace = j;
                    break;
                }
            }

            // If no empty frame, find least recently used
            if (replace == -1)
            {
                replace = 0;

                for (int j = 1; j < frames; j++)
                {
                    if (counter[j] < counter[replace])
                    {
                        replace = j;
                    }
                }
            }

            memory[replace] = pages[i];
            counter[replace] = time;

            pageFaults++;
        }

        time++;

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

//process1


/*
Question:
Write a C program that creates a child process using fork().

Print:
- Parent PID
- Child PID
- Numbers 1 to 5 from parent process
- Numbers 6 to 10 from child process
*/

#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>

using namespace std;

int main()
{
    pid_t pid = fork();

    if (pid < 0)
    {
        cout << "Child process creation failed!" << endl;
        return 1;
    }

    // Child Process
    if (pid == 0)
    {
        cout << "\nChild Process" << endl;

        cout << "Child PID: " << getpid() << endl;

        cout << "Numbers from 6 to 10: ";

        for (int i = 6; i <= 10; i++)
        {
            cout << i << " ";
        }

        cout << endl;

        exit(0);
    }

    // Parent Process
    else
    {
        cout << "\nParent Process" << endl;

        cout << "Parent PID: " << getpid() << endl;

        cout << "Child PID: " << pid << endl;

        // Wait for child to finish
        wait(NULL);

        cout << "Numbers from 1 to 5: ";

        for (int i = 1; i <= 5; i++)
        {
            cout << i << " ";
        }

        cout << endl;
    }

    return 0;
}

//process2

// Question: Create two child processes from a parent process.
// Print Parent PID, both Child PIDs,
// numbers 1 to 5 from first child,
// and numbers 6 to 10 from second child.

#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>

using namespace std;

int main()
{
    pid_t pid1, pid2;

    // Create First Child Process
    pid1 = fork();

    if (pid1 < 0)
    {
        cout << "First child creation failed!" << endl;
        return 1;
    }

    if (pid1 == 0)
    {
        cout << "\nFirst Child Process" << endl;

        cout << "Child 1 PID: " << getpid() << endl;

        cout << "Numbers 1 to 5: ";

        for (int i = 1; i <= 5; i++)
        {
            cout << i << " ";
        }

        cout << endl;

        exit(0);
    }

    // Create Second Child Process
    pid2 = fork();

    if (pid2 < 0)
    {
        cout << "Second child creation failed!" << endl;
        return 1;
    }

    if (pid2 == 0)
    {
        cout << "\nSecond Child Process" << endl;

        cout << "Child 2 PID: " << getpid() << endl;

        cout << "Numbers 6 to 10: ";

        for (int i = 6; i <= 10; i++)
        {
            cout << i << " ";
        }

        cout << endl;

        exit(0);
    }

    // Parent Process
    cout << "\nParent Process" << endl;

    cout << "Parent PID: " << getpid() << endl;

    cout << "First Child PID: " << pid1 << endl;

    cout << "Second Child PID: " << pid2 << endl;

    // Wait for both child processes
    wait(NULL);
    wait(NULL);

    cout << "\nParent Process Finished." << endl;

    return 0;
}

