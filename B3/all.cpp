#include <iostream>
#include <vector>
#include <limits>
using namespace std;

// Function to display current memory block states
void displayBlocks(const vector<int>& blocks) {
    cout << "\nRemaining memory in each block:\n";
    cout << "Block\tRemaining Size\n";
    for (int i = 0; i < blocks.size(); i++)
        cout << i + 1 << "\t" << blocks[i] << endl;
    cout << "---------------------------------\n";
}

// ---------------- Algorithms ----------------
bool firstFit(vector<int>& blocks, int process, int pid) {
    for (int j = 0; j < blocks.size(); j++) {
        if (blocks[j] >= process) {
            cout << "Process " << pid << " (Size " << process
                 << ") -> Block " << j + 1 << endl;
            blocks[j] -= process;
            return true;
        }
    }
    cout << "Process " << pid << " (Size " << process << ") -> Not Allocated\n";
    return false;
}

bool bestFit(vector<int>& blocks, int process, int pid) {
    int bestIdx = -1;
    for (int j = 0; j < blocks.size(); j++) {
        if (blocks[j] >= process)
            if (bestIdx == -1 || blocks[j] < blocks[bestIdx])
                bestIdx = j;
    }
    if (bestIdx != -1) {
        cout << "Process " << pid << " (Size " << process
             << ") -> Block " << bestIdx + 1 << endl;
        blocks[bestIdx] -= process;
        return true;
    }
    cout << "Process " << pid << " (Size " << process << ") -> Not Allocated\n";
    return false;
}

bool worstFit(vector<int>& blocks, int process, int pid) {
    int worstIdx = -1;
    for (int j = 0; j < blocks.size(); j++) {
        if (blocks[j] >= process)
            if (worstIdx == -1 || blocks[j] > blocks[worstIdx])
                worstIdx = j;
    }
    if (worstIdx != -1) {
        cout << "Process " << pid << " (Size " << process
             << ") -> Block " << worstIdx + 1 << endl;
        blocks[worstIdx] -= process;
        return true;
    }
    cout << "Process " << pid << " (Size " << process << ") -> Not Allocated\n";
    return false;
}

// ---------------- Corrected Next Fit ----------------
// ---------------- Corrected Next Fit ----------------
bool nextFit(vector<int>& blocks, int process, int pid, int& lastPos) {
    int n = (int)blocks.size();
    if (n == 0) {
        cout << "Process " << pid << " (Size " << process << ") -> Not Allocated (no blocks)\n";
        return false;
    }
      
    // Start search from block after lastPos. If lastPos == -1, start at 0.
    int start = (lastPos + 1) % n;      // safe even if lastPos == -1 because -1+1 == 0
    int checked = 0;
    while (checked < n) {
        int idx = (start + checked) % n;
        if (blocks[idx] >= process) {
            cout << "Process " << pid << " (Size " << process
                 << ") -> Block " << idx + 1 << endl;
            blocks[idx] -= process;
            lastPos = idx;  // remember where we allocated
            return true;
        }
        ++checked;
    }

    cout << "Process " << pid << " (Size " << process << ") -> Not Allocated\n";
    return false;
}


// ---------------- Main Function ----------------
int main() {
    int nb, np;
    cout << "Enter number of memory blocks: ";
    cin >> nb;

    vector<int> blocks(nb);
    cout << "Enter size of each block (one per line):\n";
    for (int i = 0; i < nb; i++) {
        cout << "Block " << i + 1 << ": ";
        cin >> blocks[i];
    }

    cout << "Enter number of processes: ";
    cin >> np;

    vector<int> processes(np);
    cout << "Enter size of each process (one per line):\n";
    for (int i = 0; i < np; i++) {
        cout << "Process " << i + 1 << ": ";
        cin >> processes[i];
    }

    int nextPos = -1;

    for (int i = 0; i < np; i++) {
        cout << "\nProcess " << i + 1 << " (Size " << processes[i] << ")\n";
        cout << "1. First Fit\n2. Best Fit\n3. Worst Fit\n4. Next Fit\n";
        cout << "Enter choice: ";
        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Process skipped.\n";
            continue;
        }

        switch (choice) {
            case 1: firstFit(blocks, processes[i], i + 1); break;
            case 2: bestFit(blocks, processes[i], i + 1); break;
            case 3: worstFit(blocks, processes[i], i + 1); break;
            case 4: nextFit(blocks, processes[i], i + 1, nextPos); break;
            default: cout << "Invalid choice! Process skipped.\n";
        }

        displayBlocks(blocks);
        // cout << "Press Enter to continue...\n";
        // cin.ignore(numeric_limits<streamsize>::max(), '\n');
        // cin.get();
    }

    cout << "\nAll processes completed.\n";
    return 0;
}
