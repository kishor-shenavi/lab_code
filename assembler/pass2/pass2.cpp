#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Symbol{
    string name;
    int address;
};

struct literal{
    string value;
    int address;
};

vector<Symbol> readSymtab(string filename){
    vector<Symbol> table;
    ifstream fin(filename);
    string line;
    getline(fin, line);

                                                      
    int idx , addr;
    string name;
    while(fin>>idx>>name>>addr){
        table.push_back({name,addr});
    }
    return table;
}

vector<literal> readLittab(string filename){
    vector<literal> table;
    ifstream fin(filename);
    string line;
    getline(fin, line);


    int idx , addr;
    string lit;
    while(fin>>idx>>lit>>addr){
        table.push_back({lit,addr});
    }
    return table;
}


int main(){
    vector<Symbol> SYMTAB = readSymtab("symtab.txt");
    vector<literal> LITTAB = readLittab("littab.txt");

    ifstream ic("D:/sem5/lp1 code/assembler/pass2/intermediate.txt");
    ofstream mc("D:/sem5/lp1 code/assembler/pass2/machinecode.txt");
    
    if(!ic){cerr<<"cannot find ic"; return 1;}
    if(!mc){cerr<<"cannot find mc"; return 1;}

    cout<<"Machine code output"<<endl;
    mc<<"Machine code output:"<<endl;

    string line;
    while(getline(ic, line)){
         if (line.find("(IS") == string::npos && line.find("(DL") == string::npos)
            continue;

        string lc, token, op1, op2;
        stringstream ss(line);

        ss>>lc>>token>>op1>>op2;
        int opcode;
        
        int posComma = token.find(',');
        opcode = stoi(token.substr(posComma+1,2));

        int part1 = opcode, part2=0,part3=0;

        auto getValue = [&](string op) ->int{
            if(op.empty()) return 0;

            if(op.find("R") != string::npos || op.find("CC") != string::npos )
                return stoi(op.substr(op.find(',')+1,1));

            if(op.find("S") != string::npos ){
                int i=stoi(op.substr(op.find(',')+1,1))-1;
                return SYMTAB[i].address;
            }
            if(op.find("L") != string::npos ){
                int i=stoi(op.substr(op.find(',')+1,1))-1;
                return LITTAB[i].address;
            }
            if(op.find("C")!= string::npos){
                string val = op.substr(op.find(',')+1);
                val.pop_back();
                return stoi(val);
            }
            return 0;
        };

        part2 = getValue(op1);
        part3= getValue(op2);
  
        if(token.find("(DL,01)") != string::npos){
           cout<<lc<<"\t"<<0<<" "<<0<<" "<<part2<<endl;
            mc<<lc<<"\t"<<0<<" "<<0<<" "<<part2<<endl; 
        }
        else if(token.find("(DL,02)") != string::npos){
            int num = stoi(lc);
            for(int i=0; i< part2;i++){
                
                cout<<num<<endl;
                mc<<num<<endl;
                num++;
            }
        }
        else{
        cout<<lc<<"\t"<<part1<<" "<<part2<<" "<<part3<<endl;
        mc<<lc<<"\t"<<part1<<" "<<part2<<" "<<part3<<endl;

        }
       
    }
    cout<<"done"<<endl;
    return 0;
}