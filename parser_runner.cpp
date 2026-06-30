#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

// ============================================================================
//  THADCHAIYINI (Parser + Advanced Instructions + Data Structures )
// ============================================================================


// temporary declaration for testing (can remove)
class CPU;
class Instruction {
public:
    virtual ~Instruction() {}
    virtual void execute(CPU& cpu) = 0;
};

// ============================================================================
//  CUSTOM DATA STRUCTURES (THADCHAIYINI)
// ============================================================================

template <typename T>
class Vector {
private:
    T* arr;
    int current_size;
    int current_capacity;

    void resize(int new_capacity) {
        // create a new memory block with greater capacity
        T* temp = new T[new_capacity];
        for (int i = 0; i < current_size; i++) {
            temp[i] = arr[i]; //copy elements from old to new array
        }
        delete[] arr;// clean up old memory to avoid memory leaks
        arr = temp;
        current_capacity = new_capacity;
    }

public:
    Vector() {
        current_capacity = 4;
        current_size = 0;
        arr = new T[current_capacity];
    }

    ~Vector() { delete[] arr; }

    void push_back(T data) {
        // automatically double the capacity if array becomes full
        if (current_size == current_capacity) {
            resize(current_capacity * 2);
        }
        arr[current_size] = data; //place new element at end
        current_size++;
    }

    T get(int index) const {
        if (index >= 0 && index < current_size) return arr[index];
        return T();
    }

    int size() const { return current_size; }
};

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        Node(T val) : data(val), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int queue_size;

public:
    Queue() : head(nullptr), tail(nullptr), queue_size(0) {}

    ~Queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    void enqueue(T value) {
        Node* newNode = new Node(value);
        if (tail == nullptr) {
            head = tail = newNode; // 1st element becomes both head and tail
        } else {
            tail->next = newNode; // link old tail to new node
            tail = newNode;      // move tail pntr forward
        }
        queue_size++;
    }

    T dequeue() {
        if (head == nullptr) return T();
        Node* temp = head;
        T val = temp->data; // extract data from front element
        head = head->next;  // move head pntr to next element
        if (head == nullptr) tail = nullptr;
        delete temp;        // delete the removed node to free memory
        queue_size--;
        return val;
    }

    bool isEmpty() const { return head == nullptr; }
    int size() const { return queue_size; }
};

// --- from person 2 stack code (replace w/ actual file when merging) ---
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
class MyStack {
private:
    Node<T>* topNode;
public:
    MyStack() { topNode = nullptr; }
    bool isEmpty() { return topNode == nullptr; }
    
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

// temporary mock hardware env. (delete during merge: already in person 2's file)
class FlagRegister {
private: bool zf = false;
public: void setZF(bool v) { zf = v; }
};

class Memory {
private: signed char storage[64] = {0};
public:
    signed char read(int addr) { return (addr >= 0 && addr < 64) ? storage[addr] : 0; }
    void write(int addr, signed char val) { if (addr >= 0 && addr < 64) storage[addr] = val; }
};

class CPU {
private:
    signed char registers[8] = {0};
    int pc = 0;
    int si = 0;
    bool halted = false;
    Memory mem;
    FlagRegister flags;
    MyStack<int> stack;
public:
    signed char getRegisterValue(int idx) const { return registers[idx]; }
    void setRegisterValue(int idx, signed char val) { registers[idx] = val; }
    int getPC() const { return pc; }
    void incrementPC() { pc++; }
    int& getSI() { return si; }
    bool isHalted() const { return halted; }
    Memory& getMemory() { return mem; }
    FlagRegister& getFlags() { return flags; }
    MyStack<int>& getStack() { return stack; }
    
    void haltSystem(const string& msg) { cout << "[SYSTEM ALERT] " << msg << endl; halted = true; }
};

// ============================================================================
// INSTRUCTION SET (THADCHAIYINI)
// ============================================================================

class LoadInstruction : public Instruction {
private: int destReg, srcReg, directAddress;
public:
    LoadInstruction(int dest, int address) : destReg(dest), directAddress(address), srcReg(-1) {}
    LoadInstruction(int dest, int src, bool) : destReg(dest), srcReg(src), directAddress(-1) {}
    void execute(CPU& cpu) override {
        // use register tracking or direct memory address as source target
        int target = (srcReg != -1) ? cpu.getRegisterValue(srcReg) : directAddress;
        // fetch data from RAM and load into destination register
        cpu.setRegisterValue(destReg, cpu.getMemory().read(target));
    }
};

class StoreInstruction : public Instruction {
private: int srcReg, directAddress, destReg;
public:
    StoreInstruction(int address, int src) : directAddress(address), srcReg(src), destReg(-1) {}
    StoreInstruction(int dest, int src, bool) : destReg(dest), srcReg(src), directAddress(-1) {}
    void execute(CPU& cpu) override {
        // determine traget RAM address from register or direct value
        int target = (destReg != -1) ? cpu.getRegisterValue(destReg) : directAddress;
        // writes data from source register into RAM
        cpu.getMemory().write(target, cpu.getRegisterValue(srcReg));
    }
};

class PushInstruction : public Instruction {
private: int regIndex;
public:
    PushInstruction(int reg) : regIndex(reg) {}
    // save current register value onto Hafiy's stack storage
    void execute(CPU& cpu) override { cpu.getStack().push(cpu.getRegisterValue(regIndex)); }
};

class PopInstruction : public Instruction {
private: int regIndex;
public:
    PopInstruction(int reg) : regIndex(reg) {}
    void execute(CPU& cpu) override {
        // verify stack safety using person 2's isEmpty before pulling data
        if (cpu.getStack().isEmpty()) {
            cpu.haltSystem("CRASH: Stack Underflow!");
            return;
        }
        // retrieve top element and update destination register
        signed char val = static_cast<signed char>(cpu.getStack().pop());
        cpu.setRegisterValue(regIndex, val);
    }
};

class RolInstruction : public Instruction {
private: int regIndex, count;
public:
    RolInstruction(int reg, int cnt) : regIndex(reg), count(cnt % 8) {}
    void execute(CPU& cpu) override {
        unsigned char val = static_cast<unsigned char>(cpu.getRegisterValue(regIndex));
        // shift bits LEFT and wrap overflowing bits to RIGHT SIDE
        unsigned char result = (val << count) | (val >> (8 - count));
        cpu.setRegisterValue(regIndex, static_cast<signed char>(result));
        cpu.getFlags().setZF(result == 0); // update ZERO flag if result is 0
    }
};

class RorInstruction : public Instruction {
private: int regIndex, count;
public:
    RorInstruction(int reg, int cnt) : regIndex(reg), count(cnt % 8) {}
    void execute(CPU& cpu) override {
        unsigned char val = static_cast<unsigned char>(cpu.getRegisterValue(regIndex));
        // shift bits RIGHT and wrap bits to LEFT SIDE
        unsigned char result = (val >> count) | (val << (8 - count));
        cpu.setRegisterValue(regIndex, static_cast<signed char>(result));
        cpu.getFlags().setZF(result == 0);
    }
};

class ShlInstruction : public Instruction {
private: int regIndex, count;
public:
    ShlInstruction(int reg, int cnt) : regIndex(reg), count(cnt) {}
    void execute(CPU& cpu) override {
        unsigned char val = static_cast<unsigned char>(cpu.getRegisterValue(regIndex));
        // shift bits LEFT, safely clear byte to 0 if shift matches/exceeds 8 bits
        unsigned char result = (count >= 8) ? 0 : (val << count);
        cpu.setRegisterValue(regIndex, static_cast<signed char>(result));
        cpu.getFlags().setZF(result == 0);
    }
};

class ShrInstruction : public Instruction {
private: int regIndex, count;
public:
    ShrInstruction(int reg, int cnt) : regIndex(reg), count(cnt) {}
    void execute(CPU& cpu) override {
        unsigned char val = static_cast<unsigned char>(cpu.getRegisterValue(regIndex));
        // shift bits RIGHT, safely clear byte to 0 if shift matches/exceeds 8 bits
        unsigned char result = (count >= 8) ? 0 : (val >> count);
        cpu.setRegisterValue(regIndex, static_cast<signed char>(result));
        cpu.getFlags().setZF(result == 0);
    }
};

// ============================================================================
// PARSER & DECODING ENGINE (THADCHAIYINI)
// ============================================================================

class Parser {
private:
    int parseRegister(const string& regStr) {
        // convert register string (like R2) to an integer index (2) using ASCII subtraction
        if (regStr.length() >= 2 && regStr[0] == 'R') {
            return regStr[1] - '0';
        }
        return 0;
    }

    int parseValueOrAddress(const string& str) {
        string clean = "";
        // strip out syntax brackets & spaces from string
        for (size_t i = 0; i < str.length(); i++) {
            if (str[i] != '[' && str[i] != ']' && str[i] != ' ') {
                clean += str[i];
            }
        }
        stringstream ss(clean);
        int val = 0;
        ss >> val;
        return val;
    }
    
    // decodes memory operations, extracting destination registers and checking for indirect addressing (Rx)
        Instruction* parseMemoryOps(const string& opcode, const string& arg1, const string& arg2) {
            if (opcode == "LOAD") {
                int dest = parseRegister(arg1);
                if (arg2.find('[') != string::npos && arg2.find('R') != string::npos) {
                    string inside = arg2.substr(arg2.find('R'), 2);
                    return new LoadInstruction(dest, parseRegister(inside), true);
                }
                return new LoadInstruction(dest, parseValueOrAddress(arg2));
            }
            if (opcode == "STORE") {
                int src = parseRegister(arg2);
                if (arg1.find('[') != string::npos && arg1.find('R') != string::npos) {
                    string inside = arg1.substr(arg1.find('R'), 2);
                    return new StoreInstruction(parseRegister(inside), src, true);
                }
                return new StoreInstruction(parseValueOrAddress(arg1), src);
            }
            return nullptr;
        }

    // decodes bitwise manipulations, converting parameters into target registers and shift/rotation counts
        Instruction* parseBitwiseOps(const string& opcode, const string& arg1, const string& arg2) {
            int reg = parseRegister(arg1);
            int val = parseValueOrAddress(arg2);
            if (opcode == "ROL") return new RolInstruction(reg, val);
            if (opcode == "ROR") return new RorInstruction(reg, val);
            if (opcode == "SHL") return new ShlInstruction(reg, val);
            if (opcode == "SHR") return new ShrInstruction(reg, val);
            return nullptr;
        }

public:
    Instruction* parseLine(const string& rawLine) {
        // skip empty assembly lines/ inline comments starting with ;
        if (rawLine.empty() || rawLine[0] == ';') return nullptr;

        stringstream ss(rawLine);
        string opcode, arg1, arg2;
        ss >> opcode; // isolate main command keyword (exp: LOAD, PUSH)
        
        if (opcode.empty()) return nullptr;

        // clean trailing commas off first argument if second argument exists
        if (ss >> arg1) {
            if (arg1.back() == ',') arg1.pop_back();
            ss >> arg2;
        }
        
        if (opcode == "LOAD" || opcode == "STORE") {
            return parseMemoryOps(opcode, arg1, arg2);
        }
        // create simple stack istructions
        if (opcode == "PUSH") return new PushInstruction(parseRegister(arg1));
        if (opcode == "POP")  return new PopInstruction(parseRegister(arg1));
        // handle shift and rotate separately
        if (opcode == "ROL" || opcode == "ROR" || opcode == "SHL" || opcode == "SHR") {
            return parseBitwiseOps(opcode, arg1, arg2);
        }
        return nullptr; // Returns null for Person 3 basic/arithmetic items to handle gracefully
    }
};

// ============================================================================
// RUNNER PIPELINE ENGINE (THADCHAIYINI)
// ============================================================================

class Runner {
private:
    Vector<Instruction*> programBuffer; // uses custom vector implementation

public:
    ~Runner() {
        // free dynamically alocated instruction memory to avoid memory leaks
        for (int i = 0; i < programBuffer.size(); i++) {
            delete programBuffer.get(i);
        }
    }

    void addInstruction(Instruction* inst) {
        if (inst != nullptr) {
            programBuffer.push_back(inst);
        }
    }

    void run(CPU& cpu) {
        Queue<Instruction*> executionPipeline; // uses custom queue implementation
        
        // stage entire program from Vector into the execution Queue
        for (int i = 0; i < programBuffer.size(); i++) {
            executionPipeline.enqueue(programBuffer.get(i));
        }

        cout << "--- Executing Staged System Pipeline Instructions ---" << endl;
        // keep executing  until queue is empty or CRASH occurs
        while (!executionPipeline.isEmpty() && !cpu.isHalted()) {
            Instruction* current = executionPipeline.dequeue();   // pull next task
            current->execute(cpu);                                // run instruction logic
            cpu.incrementPC();
        }
    }
};


// LOCAL SIMULATION VALIDATION ENVIRONMENT (testing, can remove later)
int main() {
    CPU myCpu;
    Parser myParser;
    Runner myRunner;

    // A comprehensive pipeline testing all 8 of  assigned operations
        string assemblyLines[] = {
            "STORE [20], R1",  // save R1 to memory address 20
            "LOAD R2, [20]",   // bring it back into R2
            "SHL R2, 4",       // shift left by 4 (Multiply by 16)
            "SHR R2, 1",       // shift right by 1 (Divide by 2)
            "ROL R2, 2",       // rotate left by 2 bit
            "ROR R2, 2",       // rotate right by 2 bit
            "PUSH R2",         // push the final manipulated value to stack
            "POP R3"           // pop it into R3 for final verification
    };

    cout << "--- Tokenizing and Parsing Code Statements ---" << endl;
    for (const string& line : assemblyLines) {
        cout << "[Parser] processing: " << line << endl;
        Instruction* parsedInst = myParser.parseLine(line);
        myRunner.addInstruction(parsedInst);
    }

    // sample testing core state variables
    myCpu.setRegisterValue(1, 12); // R1 = 12

    // execute via our Custom Queue Execution Pipeline
    myRunner.run(myCpu);

    // print result check
    cout << "\nExecution Verification:" << endl;
    cout << "R3 Final Value: " << (int)myCpu.getRegisterValue(3) << " (Expected: 96)" << endl;
    cout << "PC Final Count: " << myCpu.getPC() << " (Expected: 8)" << endl;

    return 0;
}