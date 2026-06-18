#include <iostream>
// #include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

template <typename T>
class custom_vector
{
private:
    T *data;
    size_t capacity;
    int current_sive;

    void resize()
    {
        capacity *= 2;
        T *temp = new T[capacity];
        for (int i = 0; i < current_size; i++)
        {
            temp[i] = data[i];
        }
        delete[] data;
        data = temp;
    }
    class CPU
    {
    private:
        int R[8]; // registers R0 to R7
        int memory[64];
        int PC; // program counter

    public:
        CPU()
        {
            PC = 0;
            for (int i = 0; i < 8; i++)
                R[i] = 0;
            for (int i = 0; i < 64; i++)
                memory[i] = 0;
        }

        void dump()
        {
            cout << "\nRegisters:\n";

            for (int i = 0; i < 8; i++)
            {
                cout << "R" << i << ": " << R[i] << endl;
            }

            cout << "PC: " << PC << endl;
        }

        void setRegister(int index, int value)
        {
            R[index] = value;
        }

        int getRegister(int index)
        {
            return R[index];
        }
    };

    class Runner
    {
    private:
        CPU cpu;

    public:
        void run()
        {
            for (string &inst : instructions)
            {
                executeInstruction(inst);
            }
            cpu.dump();
        }
        vector<string> instructions;

        void loadProgram(string filename)
        {
            ifstream file(filename);
            string line;

            instructions.clear();

            while (getline(file, line))
            {
                if (line != "")
                    instructions.push_back(line);
            }
        }

        void executeInstruction(string inst)
        {
            stringstream ss(inst);

            string command;
            ss >> command;

            if (command == "MOV")
            {
                string reg;
                int value;

                getline(ss, reg, ',');
                ss >> value;

                reg = reg.substr(reg.find('R'));
                int regIndex = reg[1] - '0';

                cpu.setRegister(regIndex, value);
            }
        }
    };

    int main(int argc, char *argv[])
    {
        Runner r;
        if (argc < 2)
        {
            cout << "No file provided" << endl;
            return 1;
        }
        string filename = argv[1];
        r.loadProgram(argv[1]);
        r.run();
        return 0;
    }