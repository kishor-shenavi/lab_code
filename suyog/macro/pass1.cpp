#include <bits/stdc++.h>
using namespace std;

struct MNT {
    string name;
    int pp, kp, mdtp, kpdtp, pntabp;
};

int main() {
    ifstream fin("input.txt");
    vector<string> lines;
    string line;
    while(getline(fin, line)) lines.push_back(line);
    fin.close();

    vector<MNT> mnt;
    vector<string> mdt, pntab;
    vector<pair<string,string>> kpdtab;
    
    bool inMacro = false;
    MNT curr;
    
    for(string s : lines) {
        stringstream ss(s);
        string word;
        ss >> word;
        
        // Check for MACRO keyword
        if(word == "MACRO") {
            inMacro = true;
            curr = {"", 0, 0, 0, 0, 0};
            continue;
        }
        
        if(!inMacro) continue;
        
        // Check for MEND
        if(word == "MEND") {
            mdt.push_back("MEND");
            mnt.push_back(curr);
            inMacro = false;
            continue;
        }
        
        // Macro header (name and parameters)
        if(curr.name == "") {
            curr.name = word;
            curr.mdtp = mdt.size() + 1;
            curr.pntabp = pntab.size() + 1;
            curr.kpdtp = kpdtab.size() + 1;
            
            // Read parameters
            string rest;
            getline(ss, rest);
            
            // Split by comma
            stringstream ps(rest);
            string param;
            while(getline(ps, param, ',')) {
                // Remove spaces
                param.erase(remove(param.begin(), param.end(), ' '), param.end());
                
                if(param.empty() || param[0] != '&') continue;
                
                // Check if keyword parameter (has =)
                size_t eq = param.find('=');
                if(eq != string::npos) {
                    string key = param.substr(0, eq);
                    string val = param.substr(eq + 1);
                    kpdtab.push_back({key, val});
                    pntab.push_back(key);
                    curr.kp++;
                } else {
                    pntab.push_back(param);
                    curr.pp++;
                }
            }
            continue;
        }
        
        // Macro body - replace parameters with #index
        string mdtLine = "";
        string token;
        stringstream body(s);
        
        while(body >> token) {
            string newToken = "";
            string temp = "";
            
            for(char c : token) {
                if(c == '&') {
                    // Process previous param if any
                    if(!temp.empty() && temp[0] == '&') {
                        // Find in PNTAB
                        int idx = -1;
                        int start = curr.pntabp - 1;
                        for(int i = 0; i < curr.pp + curr.kp; i++) {
                            if(pntab[start + i] == temp) {
                                idx = i + 1;
                                break;
                            }
                        }
                        newToken += (idx != -1) ? "#" + to_string(idx) : temp;
                    } else {
                        newToken += temp;
                    }
                    temp = "&";
                } else if(c == ',') {
                    // Process param before comma
                    if(!temp.empty() && temp[0] == '&') {
                        int idx = -1;
                        int start = curr.pntabp - 1;
                        for(int i = 0; i < curr.pp + curr.kp; i++) {
                            if(pntab[start + i] == temp) {
                                idx = i + 1;
                                break;
                            }
                        }
                        newToken += (idx != -1) ? "#" + to_string(idx) : temp;
                    } else {
                        newToken += temp;
                    }
                    newToken += ",";
                    temp = "";
                } else {
                    temp += c;
                }
            }
            
            // Process remaining
            if(!temp.empty()) {
                if(temp[0] == '&') {
                    int idx = -1;
                    int start = curr.pntabp - 1;
                    for(int i = 0; i < curr.pp + curr.kp; i++) {
                        if(pntab[start + i] == temp) {
                            idx = i + 1;
                            break;
                        }
                    }
                    newToken += (idx != -1) ? "#" + to_string(idx) : temp;
                } else {
                    newToken += temp;
                }
            }
            
            mdtLine += newToken + " ";
        }
        
        mdt.push_back(mdtLine);
    }
    
    // Write MNT
    ofstream f1("mnt.txt");
    f1 << "Name\t#PP\t#KP\tMDTP\tKPDTP\tPNTABP\n";
    for(auto m : mnt)
        f1 << m.name << "\t" << m.pp << "\t" << m.kp << "\t" 
           << m.mdtp << "\t" << m.kpdtp << "\t" << m.pntabp << "\n";
    f1.close();
    
    // Write PNTAB
    ofstream f2("pntab.txt");
    for(int i = 0; i < pntab.size(); i++)
        f2 << (i+1) << "\t" << pntab[i] << "\n";
    f2.close();
    
    // Write KPDTAB
    ofstream f3("kpdtab.txt");
    for(int i = 0; i < kpdtab.size(); i++)
        f3 << (i+1) << "\t" << kpdtab[i].first << "\t" << kpdtab[i].second << "\n";
    f3.close();
    
    // Write MDT
    ofstream f4("mdt.txt");
    for(int i = 0; i < mdt.size(); i++)
        f4 << (i+1) << "\t" << mdt[i] << "\n";
    f4.close();
    
    cout << "Pass 1 Complete! Files created:\n";
    cout << "mnt.txt, pntab.txt, kpdtab.txt, mdt.txt\n";
    
    return 0;
}
