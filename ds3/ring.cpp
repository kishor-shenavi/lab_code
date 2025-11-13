#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int id;
    bool isActive;

    Node(int id) {
        this->id = id;
        isActive = true;
    }
};

class RingElection {
public:
    int currCoordinator;
    vector<Node> nodes;

    RingElection() {
        int n;
        cout << "Enter number of nodes: ";
        cin >> n;

        for (int i = 0; i < n; i++) {
            Node newN(i);
            nodes.push_back(newN);
        }

        cout << "Enter current coordinator id: ";
        cin >> currCoordinator;
    }

    void conductElection(int initiateFrom) {
        
        nodes[currCoordinator].isActive = false;
        cout << "\nCurrent coordinator with id " << currCoordinator << " failed\n\n";

        int n = nodes.size();
        int highestId = initiateFrom;  
        cout << "Election initiated by node " << initiateFrom << "\n";

        int current = (initiateFrom + 1) % n;
        
        while (current != initiateFrom) {
            if (nodes[current].isActive) {
                cout << "Node " << current << " received election message with highest ID " << highestId;
                if (nodes[current].id > highestId) {
                    highestId = nodes[current].id;
                    cout << " and updates it to " << highestId;
                }
                cout << "\n";
            }
            current = (current + 1) % n;
        }

        currCoordinator = highestId;
        cout << "\nNode " << currCoordinator << " won the election and is the new coordinator\n\n";
    }
};

int main() {
    RingElection re;

    int initiator;
    cout << "Enter the ID of node to initiate election: ";
    cin >> initiator;

    re.conductElection(initiator);

    return 0;
}
