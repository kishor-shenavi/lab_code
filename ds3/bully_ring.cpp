#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ==========================
// Node Class
// ==========================
class Node {
public:
    int id;
    bool isActive;

    Node(int id) {
        this->id = id;
        this->isActive = true;
    }
};

// ==========================
// Bully Election Algorithm
// ==========================
class BullyElection {
public:
    int currCoordinator;
    vector<Node> nodes;

    void initialize() {
        int n;
        cout << "\nEnter number of nodes: ";
        cin >> n;

        nodes.clear();
        for (int i = 0; i < n; i++) {
            nodes.push_back(Node(i));
        }
         
        cout << "Enter current coordinator ID: ";
        cin >> currCoordinator;
    }

    void conductElection(int initiator) {
        if (initiator < 0 || initiator >= nodes.size()) {
            cout << "Invalid initiator ID!\n";
            return;
        }

        // Simulate coordinator failure
        nodes[currCoordinator].isActive = false;
        cout << "\n Coordinator with ID " << currCoordinator << " has failed!\n";

        int n = nodes.size();
        for (int i = initiator; i < n; i++) {
            if (!nodes[i].isActive) continue;

            cout << "\nNode " << i << " starts election...\n";
            bool higherExists = false;

            for (int j = i + 1; j < n; j++) {
                if (nodes[j].isActive) {
                    cout << "Node " << i << " sends ELECTION message to Node " << j << endl;
                    cout << "Node " << j << " replies with OK message.\n";
                    higherExists = true;
                }
            }

            if (!higherExists) {
                currCoordinator = i;
                cout << "\n Node " << currCoordinator << " becomes the new coordinator!\n";
                broadcastCoordinator();
                return;
            }
        }

        // If no higher active node found
        int newC = -1;
        for (auto &node : nodes) {
            if (node.isActive && node.id > newC)
                newC = node.id;
        }

        currCoordinator = newC;
        cout << "\n Node " << currCoordinator << " becomes the new coordinator!\n";
        broadcastCoordinator();
    }

    void broadcastCoordinator() {
        for (auto &node : nodes) {
            if (node.isActive && node.id != currCoordinator)
                cout << "Node " << currCoordinator << " sends COORDINATOR message to Node " << node.id << endl;
        }
        cout << endl;
    }
};

// ==========================
// Ring Election Algorithm
// ==========================
class RingElection {
public:
    int currCoordinator;
    vector<Node> nodes;

    void initialize() {
        int n;
        cout << "\nEnter number of nodes: ";
        cin >> n;

        nodes.clear();
        for (int i = 0; i < n; i++) {
            nodes.push_back(Node(i));
        }

        cout << "Enter current coordinator ID: ";
        cin >> currCoordinator;
    }
                                       
    void conductElection(int initiator) {
        if (initiator < 0 || initiator >= nodes.size()) {
            cout << "Invalid initiator ID!\n";
            return;
        }

        // Simulate coordinator failure
        nodes[currCoordinator].isActive = false;
        cout << "\n Coordinator with ID " << currCoordinator << " has failed!\n";

        int n = nodes.size();
        int highestId = initiator;

        cout << "\nNode " << initiator << " initiates the election.\n";

        int current = initiator;
        do {
            int next = (current + 1) % n;
            cout << "Node " << current << " sends ELECTION message to Node " << next << endl;

            if (nodes[next].isActive) {
                cout << "Node " << next << " is active and participates.\n";
                highestId = max(highestId, nodes[next].id);
            } else {
                cout << "Node " << next << " is inactive, skipping.\n";
            }

            current = next;
        } while (current != initiator);

        currCoordinator = highestId;
        cout << "\n Node " << currCoordinator << " becomes the new coordinator!\n";
        broadcastCoordinator();
    }

    void broadcastCoordinator() {
        int n = nodes.size();
        cout << "\nBroadcasting COORDINATOR message around the ring:\n";
        int start = currCoordinator;
        int next = (start + 1) % n;
        do {
            cout << "Coordinator message passed from Node " << start
                 << " to Node " << next << endl;
            next = (next + 1) % n;
        } while (next != start);
        cout << endl;
    }
};

// ==========================
// Main Program (Menu)
// ==========================
int main() {
    int choice;
    BullyElection bully;
    RingElection ring;

    while (true) {
        cout << "\n========= Coordinator Election =========";
        cout << "\n1. Bully Election Algorithm";
        cout << "\n2. Ring Election Algorithm";
        cout << "\n3. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1) {
            bully.initialize();
            int initiator;
            cout << "Enter the ID of node to initiate election: ";
            cin >> initiator;
            bully.conductElection(initiator);
        }
        else if (choice == 2) {
            ring.initialize();
            int initiator;
            cout << "Enter the ID of node to initiate election: ";
            cin >> initiator;
            ring.conductElection(initiator);
        }
        else if (choice == 3) {
            cout << "\nExiting...\n";
            break;
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}


























// #include <iostream>
// #include <vector>
// #include <algorithm>
// using namespace std;

// // ==========================
// // Node Class
// // ==========================
// class Node {
// public:
//     int id;
//     bool isActive;

//     Node(int id) {
//         this->id = id;
//         this->isActive = true;
//     }
// };

// // ==========================
// // Bully Election Algorithm
// // ==========================
// class BullyElection {
// public:
//     int currCoordinator;
//     vector<Node> nodes;

//     void initialize() {
//         int n;
//         cout << "\nEnter number of nodes: ";
//         cin >> n;

//         nodes.clear();
//         for (int i = 0; i < n; i++) {
//             nodes.push_back(Node(i));
//         }

//         cout << "Enter current coordinator ID: ";
//         cin >> currCoordinator;
//     }

//     void conductElection(int initiator) {
//         if (initiator < 0 || initiator >= nodes.size()) {
//             cout << "Invalid initiator ID!\n";
//             return;
//         }
    
//         nodes[currCoordinator].isActive = false; // simulate failure
//         cout << "\n Coordinator with ID " << currCoordinator << " has failed!\n";

//         int n = nodes.size();

//         for (int i = initiator; i < n; i++) {
//             if (!nodes[i].isActive) continue;

//             cout << "\nNode " << i << " starts election...\n";
//             bool higherExists = false;

//             for (int j = i + 1; j < n; j++) {
//                 cout << "Node " << i << " sends ELECTION message to Node " << j << endl;
//                 if (nodes[j].isActive) {
//                     cout << "Node " << j << " replies with OK message\n";
//                     higherExists = true;
//                 }
//             }

//             if (!higherExists) {
//                 currCoordinator = i;
//                 cout << "\nNode " << currCoordinator << " becomes the new coordinator!\n";
//                 broadcastCoordinator();
//                 return;
//             }
//         }

//         // If loop ends, find highest active node
//         int newC = -1;
//         for (auto &node : nodes) {
//             if (node.isActive && node.id > newC)
//                 newC = node.id;
//         }

//         currCoordinator = newC;
//         cout << "\nNode " << currCoordinator << " becomes the new coordinator!\n";
//         broadcastCoordinator();
//     }

//     void broadcastCoordinator() {
//         for (auto &node : nodes) {
//             if (node.isActive && node.id != currCoordinator)
//                 cout << "Node " << currCoordinator << " sends COORDINATOR message to Node " << node.id << endl;
//         }
//         cout << endl;
//     }
// };
                                                                                             
// // ==========================
// // Ring Election Algorithm
// // ==========================
// class RingElection {
// public:
//     int currCoordinator;
//     vector<Node> nodes;

//     void initialize() {
//         int n;
//         cout << "\nEnter number of nodes: ";
//         cin >> n;

//         nodes.clear();
//         for (int i = 0; i < n; i++) {
//             nodes.push_back(Node(i));
//         }

//         cout << "Enter current coordinator ID: ";
//         cin >> currCoordinator;
//     }

//     void conductElection(int initiator) {
//         if (initiator < 0 || initiator >= nodes.size()) {
//             cout << "Invalid initiator ID!\n";
//             return;
//         }
        
//         nodes[currCoordinator].isActive = false; // simulate failure
//         cout << "\nCoordinator with ID " << currCoordinator << " has failed!\n";

//         int n = nodes.size();
//         int highestId = -1;

//         cout << "\nNode " << initiator << " initiates the election.\n";

//         int current = initiator;
//         do {
//             int next = (current + 1) % n;
//             cout << "Node " << current << " sends ELECTION message to Node " << next << endl;

//             if (nodes[next].isActive) {
//                 cout << "Node " << next << " is active and participates.\n";
//                 highestId = max(highestId, nodes[next].id);
//             }

//             current = next;
//         } while (current != initiator);

//         // include initiator itself
//         highestId = max(highestId, initiator);

//         currCoordinator = highestId;
//         cout << "\n Node " << currCoordinator << " becomes the new coordinator!\n";
//         broadcastCoordinator();
//     }

//     void broadcastCoordinator() {
//         int n = nodes.size();
//         cout << "\nBroadcasting COORDINATOR message around the ring:\n";
//         int start = currCoordinator;
//         int next = (start + 1) % n;
//         do {
//             cout << "Coordinator message passed from Node " << start
//                  << " to Node " << next << endl;
//             next = (next + 1) % n;
//         } while (next != start);
//         cout << endl;
//     }
// };

// // ==========================
// // Main Program (Menu)
// // ==========================
// int main() {
//     int choice;
//     BullyElection bully;
//     RingElection ring;

//     while (true) {
//         cout << "\n========= Coordinator Election =========";
//         cout << "\n1. Bully Election Algorithm";
//         cout << "\n2. Ring Election Algorithm";
//         cout << "\n3. Exit";
//         cout << "\nEnter your choice: ";
//         cin >> choice;

//         if (choice == 1) {
//             bully.initialize();
//             int initiator;
//             cout << "Enter the ID of node to initiate election: ";
//             cin >> initiator;
//             bully.conductElection(initiator);
//         } 
//         else if (choice == 2) {
//             ring.initialize();
//             int initiator;
//             cout << "Enter the ID of node to initiate election: ";
//             cin >> initiator;
//             ring.conductElection(initiator);
//         } 
//         else if (choice == 3) {
//             cout << "\nExiting...\n";
//             break;
//         } 
//         else {
//             cout << "Invalid choice! Try again.\n";
//         }
//     }

//     return 0;
// }
