#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

class CPU {
private:
    int R[8];              //registers R0 to R7
    int memory[64];        
    int PC;                //program counter

public:
    CPU() {
        PC = 0;
        for (int i = 0; i < 8; i++) R[i] = 0;
        for (int i = 0; i < 64; i++) memory[i] = 0;
    }

    void dump() {
        cout << "CPU initialized" << endl;
    }
};

class Runner {
private:
    CPU cpu;

public:
    void run() {
    loadProgram("program.asm");

    cout << "Program loaded:" << endl;

    for (string &inst : instructions) {
        cout << inst << endl;
    }
}
    vector<string> instructions;

    void loadProgram(string filename) {
    ifstream file(filename);
    string line;
    
    instructions.clear();

    while (getline(file, line)) {
        if (line != "")
            instructions.push_back(line);
    }
}
};

int main(int argc, char* argv[]) {
    Runner r;
    if (argc < 2) {
        cout << "No file provided" << endl;
        return 1;
    }
    r.loadProgram(argv[1]);
    r.run();
    return 0;
}