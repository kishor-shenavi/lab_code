#include <bits/stdc++.h>
using namespace std;

int main() {
    ifstream fin("source.asm");
    ofstream mnt("mnt.txt"), mdt("mdt.txt"), kpdt("kpdt.txt"), pnt("pntab.txt"), ir("intermediate.txt");

    string line, macroName;
    vector<pair<string, int>> pntab;
    int mdtp = 1, kpdtp = 0, pp = 0, kp = 0, flag = 0;
     
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        vector<string> tokens;
        string tok;
        while (ss >> tok) tokens.push_back(tok);
        if (tokens.empty()) continue;
        
        if (tokens[0] == "MACRO") {          // start of macro
            flag = 1;
            getline(fin, line);
            stringstream def(line);
            tokens.clear();
            while (def >> tok) tokens.push_back(tok);
            macroName = tokens[0];
            pntab.clear(); pp = kp = 0;
            for (int i = 1; i < tokens.size(); i++) {
                string param = tokens[i];
                param.erase(remove(param.begin(), param.end(), '&'), param.end());
                param.erase(remove(param.begin(), param.end(), ','), param.end());
                size_t eq = param.find('=');
                if (eq != string::npos) {
                    kp++;
                    string key = param.substr(0, eq);
                    string val = (eq + 1 < param.size()) ? param.substr(eq + 1) : "-";
                    pntab.push_back({key, (int)pntab.size() + 1});
                    kpdt << key << "\t" << val << "\n";
                } else {
                    pp++;
                    pntab.push_back({param, (int)pntab.size() + 1});
                }
            }
            mnt << macroName << "\t" << pp << "\t" << kp << "\t" << mdtp << "\t" 
                << (kp ? kpdtp + 1 : 0) << "\n";
            kpdtp += kp;
        }
          
        else if (tokens[0] == "MEND") {      // end of macro
            mdt << "MEND\n";
            mdtp++;
            flag = 0;
            pnt << macroName << ":\t";
            for (auto &p : pntab) pnt << p.first << "\t";
            pnt << "\n";
        }

        else if (flag) {                     // inside macro body
            for (int i = 0; i < tokens.size(); i++) {
                if (tokens[i].find('&') != string::npos) {
                    string key = tokens[i];
                    key.erase(remove(key.begin(), key.end(), '&'), key.end());
                    key.erase(remove(key.begin(), key.end(), ','), key.end());
                    for (auto &p : pntab)
                        if (p.first == key) { mdt << "(P," << p.second << ")\t"; goto next; }
                }
                mdt << tokens[i] << "\t";
                next:;
            }
            mdt << "\n";
            mdtp++;
        }

        else {                               // normal source line
            ir << line << "\n";
        }
    }

    cout << "✅ Pass 1 of Macro Processor completed.\n";
    return 0;
}