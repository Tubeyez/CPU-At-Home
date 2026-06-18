#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

/*
1. CUSTOM DATA STRUCTURE LAYER
*/
template <typename T>
class custom_vector
{
private:
    T *data;
    size_t capacity;
    int current_size;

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

public:
    custom_vector() : capacity(4), current_size(0)
    {
        data = new T[capacity];
    }

    void push_back(const T &value)
    {
        if (current_size == capacity)
        {
            resize();
        }
        data[current_size++] = value;
    }

    T &operator[](int index)
    {
        return data[index];
    }
    int size() const
    {
        return current_size;
    }
};

// 8-byte stack per VM specification, 64-byte memory, 8 registers, and a program counter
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
}
