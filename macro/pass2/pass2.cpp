#include <bits/stdc++.h>
using namespace std;

struct MNT { string name; int pp, kp, mdtp, kpdtp; };
vector<MNT> mnt;
vector<string> mdt;
vector<pair<string, string>> kpdt;

// Recursive expansion function
void expandMacro(const string &macroName, const vector<string> &args,
                 ofstream &expanded, ofstream &aptabFile) {

    // Find macro in MNT
    auto it = find_if(mnt.begin(), mnt.end(), [&](auto &m){ return m.name == macroName; });
    if (it == mnt.end()) return;
    MNT m = *it;

    // Build APTAB
    vector<string> aptab(m.pp + m.kp + 1);
    int i = 0;
    for (int p = 1; p <= m.pp && i < args.size(); p++, i++)
        aptab[p] = args[i];
    for (int k = 0; k < m.kp; k++)
        aptab[m.pp + k + 1] = kpdt[m.kpdtp + k - 1].second;

    for (; i < args.size(); i++) {
        string a = args[i];
        size_t eq = a.find('=');
        if (eq != string::npos) {
            string key = a.substr(0, eq);
            string val = a.substr(eq + 1);
            for (int k = 0; k < m.kp; k++)
                if (kpdt[m.kpdtp + k - 1].first == key)
                    aptab[m.pp + k + 1] = val;
        }
    }

    // Write APTAB
    aptabFile << m.name << ":\n";
    for (int p = 1; p < aptab.size(); p++)
        aptabFile << "P" << p << " = " << aptab[p] << "\n";
    aptabFile << "--------------------\n";

    // Expand MDT lines
    int mdtp = m.mdtp - 1;
    while (mdtp < mdt.size() && mdt[mdtp] != "MEND") {
        stringstream ss(mdt[mdtp]);
        vector<string> words;
        string w;
        while (ss >> w) {
            if (w.find("(P,") != string::npos) {
                int idx = stoi(w.substr(w.find(',') + 1, w.find(')') - w.find(',') - 1));
                words.push_back(aptab[idx]);
            } else words.push_back(w);
        }

        // check if line itself starts with a macro name → recursive call
        auto it2 = find_if(mnt.begin(), mnt.end(),
                           [&](auto &mm){ return mm.name == words[0]; });
        if (it2 != mnt.end()) {
            vector<string> subArgs(words.begin() + 1, words.end());
            expandMacro(words[0], subArgs, expanded, aptabFile);
        } else {
            for (auto &x : words) expanded << x << " ";
            expanded << "\n";
        }
        mdtp++;
    }
}

int main() {
    ifstream ir("intermediate.txt");
    ifstream mntFile("mnt.txt");
    ifstream mdtFile("mdt.txt");
    ifstream kpdtFile("kpdt.txt");
    ofstream expanded("expanded.txt");
    ofstream aptabFile("aptab.txt");

    string line;

    while (getline(mntFile, line)) {
        stringstream ss(line);
        MNT m; ss >> m.name >> m.pp >> m.kp >> m.mdtp >> m.kpdtp;
        mnt.push_back(m);
    }
    while (getline(mdtFile, line)) mdt.push_back(line);
    while (getline(kpdtFile, line)) {
        string k, v; stringstream ss(line); ss >> k >> v;
        kpdt.push_back({k, v});
    }
      
    // Process intermediate file
    while (getline(ir, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        vector<string> tokens; string t;
        while (ss >> t) tokens.push_back(t);
        if (tokens.empty()) continue;

        auto it = find_if(mnt.begin(), mnt.end(),
                          [&](auto &m){ return m.name == tokens[0]; });
        if (it == mnt.end())
            expanded << line << "\n";
        else {
            vector<string> args(tokens.begin() + 1, tokens.end());
            expandMacro(tokens[0], args, expanded, aptabFile
            
            
            
            
            );
        }
    }

    cout << " Pass 2 completed with nested macro expansion.\n";
}