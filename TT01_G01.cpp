#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

template <class T>
class Node {
public:
    T data;
    Node<T>* next;

    Node(T value) {
        data = value;
        next = nullptr;
    }
};

template <class T>
class MyList {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;

public:

    MyList() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    ~MyList() {
        Node<T>* current = head;

        while(current != nullptr) {
            Node<T>* temp = current;
            current = current->next;
            delete temp;
        }
    }

    void pushBack(T value) {

        Node<T>* newNode = new Node<T>(value);

        if(head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }

        size++;
    }

    T get(int index) {

        Node<T>* current = head;

        for(int i=0;i<index;i++) {
            current = current->next;
        }

        return current->data;
    }

    int getSize() {
        return size;
    }
};

template <class T>
class MyStack {

private:

    Node<T>* topNode;

public:

    MyStack() {
        topNode = nullptr;
    }

    bool isEmpty() {
        return topNode == nullptr;
    }

    void push(T value) {

        Node<T>* newNode = new Node<T>(value);

        newNode->next = topNode;

        topNode = newNode;
    }

    T pop() {

        if(isEmpty()) {
            cout << "Stack Underflow" << endl;
            exit(1);
        }

        T value = topNode->data;

        Node<T>* temp = topNode;

        topNode = topNode->next;

        delete temp;

        return value;
    }
};

template <class T>
class MyQueue {

private:

    Node<T>* frontNode;
    Node<T>* rearNode;

public:

    MyQueue() {
        frontNode = nullptr;
        rearNode = nullptr;
    }

    bool isEmpty() {
        return frontNode == nullptr;
    }

    void enqueue(T value) {

        Node<T>* newNode = new Node<T>(value);

        if(rearNode == nullptr) {
            frontNode = newNode;
            rearNode = newNode;
        }
        else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
    }

    T dequeue() {

        if(isEmpty()) {
            cout << "Queue Empty" << endl;
            exit(1);
        }

        T value = frontNode->data;

        Node<T>* temp = frontNode;

        frontNode = frontNode->next;

        if(frontNode == nullptr)
            rearNode = nullptr;

        delete temp;

        return value;
    }
};

class Register {

protected:

    signed char value;

public:

    Register() {
        value = 0;
    }

    virtual void setValue(int v) {
        value = (signed char)v;
    }

    virtual int getValue() const {
        return value;
    }

    virtual ~Register() {}
};

class GeneralRegister : public Register {

public:

    GeneralRegister() : Register() {
    }
};

class FlagRegister {

private:

    bool CF;
    bool OF;
    bool UF;
    bool ZF;

public:

    FlagRegister() {

        CF = false;
        OF = false;
        UF = false;
        ZF = false;
    }

    void resetCarry() {
        CF = false;
    }

    void resetOverflow() {
        OF = false;
    }

    void resetUnderflow() {
        UF = false;
    }

    void resetZero() {
        ZF = false;
    }

    void setFlags(int result) {

        OF = (result > 127);

        UF = (result < -128);

        ZF = (result == 0);

        CF = OF || UF;
    }

    bool getCF() {
        return CF;
    }

    bool getOF() {
        return OF;
    }

    bool getUF() {
        return UF;
    }

    bool getZF() {
        return ZF;
    }
};

class Memory {

private:

    signed char mem[64];

public:

    Memory() {

        for(int i = 0; i < 64; i++) {
            mem[i] = 0;
        }
    }

    void write(int address, int value) {

        if(address >= 0 && address < 64) {
            mem[address] = (signed char)value;
        }
    }

    int read(int address) {

        if(address >= 0 && address < 64) {
            return mem[address];
        }

        return 0;
    }

    void dump() {

        cout << "\nMemory:\n";

        for(int i = 0; i < 64; i++) {

            cout << (int)mem[i] << " ";

            if((i + 1) % 8 == 0)
                cout << endl;
        }
    }
};

class CPU {

private:

    GeneralRegister registers[8];

    Register PC;

    Register SI;

    Memory memory;

    FlagRegister flags;

    MyStack<int> stack;

public:

    CPU() {
    }

    GeneralRegister& getRegister(int index) {

        return registers[index];
    }

    Memory& getMemory() {

        return memory;
    }

    FlagRegister& getFlags() {

        return flags;
    }

    MyStack<int>& getStack() {

        return stack;
    }

    void incrementPC() {

        PC.setValue(PC.getValue() + 1);
    }

    int getPC() {

        return PC.getValue();
    }

    void dump() {

        cout << "\n===== REGISTERS =====\n";

        for(int i = 0; i < 8; i++) {

            cout << "R" << i << ": "
                 << registers[i].getValue()
                 << endl;
        }

        cout << "\nPC: "
             << PC.getValue()
             << endl;

        cout << "SI: "
             << SI.getValue()
             << endl;

        cout << "\nFLAGS\n";

        cout << "CF: " << flags.getCF() << endl;
        cout << "OF: " << flags.getOF() << endl;
        cout << "UF: " << flags.getUF() << endl;
        cout << "ZF: " << flags.getZF() << endl;

        memory.dump();
    }
};

class Instruction {

public:

    virtual void execute(CPU& cpu) = 0;

    virtual ~Instruction() {
    }
};

class TestInstruction : public Instruction {

public:

    void execute(CPU& cpu) override {

        cpu.getRegister(0).setValue(99);

        cpu.incrementPC();
    }
};

int main() {

    CPU cpu;

    Instruction* inst = new TestInstruction();

    inst->execute(cpu);

    cpu.dump();

    delete inst;

    return 0;
}