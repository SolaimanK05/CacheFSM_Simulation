#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

// Configuration
const int MEM_LATENCY = 2; 

enum State { IDLE, COMPARE_TAG, WRITE_BACK, ALLOCATE };

struct Request {
    string type; 
    int address;
    int value; // Data value for WRITE operations
};

struct CacheLine {
    int tag = -1;
    int data = 0;   // Actual data stored in the cache
    bool valid = false;
    bool dirty = false;
};

class CacheController {
private:
    State currentState = IDLE;
    CacheLine cache;
    int memoryWaitCounter = 0;
    bool cacheReady = false;

public:
    void update(Request* req, int cycle) {
        State nextState = currentState;
        string action = "";
        cacheReady = false; 

        switch (currentState) {
            case IDLE:
                if (req != nullptr) {
                    nextState = COMPARE_TAG;
                    action = "START: " + req->type + " Req for Addr " + to_string(req->address);
                } else {
                    action = "IDLE: Waiting for CPU instruction...";
                }
                break;

            case COMPARE_TAG:
                // CASE 1: COLD MISS
                if (!cache.valid) {
                    action = "MISS: Cache is EMPTY (Valid=0). Fetching Addr " + to_string(req->address);
                    nextState = ALLOCATE;
                    memoryWaitCounter = MEM_LATENCY;
                }
                // CASE 2: HIT
                else if (cache.tag == req->address) {
                    if (req->type == "READ") {
                        action = "HIT: Tag matches. CPU reads Value: " + to_string(cache.data);
                    } else { // WRITE
                        cache.data = req->value;
                        cache.dirty = true;
                        action = "HIT: Tag matches. Cache updated to Value: " + to_string(cache.data) + " (DIRTY)";
                    }
                    cacheReady = true;
                    nextState = IDLE; 
                }
                // CASE 3: CONFLICT MISS
                else {
                    if (cache.dirty) {
                        action = "MISS: Tag mismatch. Evicting DIRTY Addr " + to_string(cache.tag) + " (Val: " + to_string(cache.data) + ")";
                        nextState = WRITE_BACK;
                    } else {
                        action = "MISS: Tag mismatch. Addr " + to_string(cache.tag) + " is CLEAN. Overwriting...";
                        nextState = ALLOCATE;
                    }
                    memoryWaitCounter = MEM_LATENCY;
                }
                break;

            case WRITE_BACK:
                if (memoryWaitCounter > 0) {
                    action = "MEM_BUSY: Writing Addr " + to_string(cache.tag) + " [Val: " + to_string(cache.data) + "] to Memory... (" + to_string(memoryWaitCounter) + ")";
                    memoryWaitCounter--;
                } else {
                    action = "MEM_DONE: Memory updated. Block now safe to overwrite.";
                    nextState = ALLOCATE;
                    memoryWaitCounter = MEM_LATENCY; 
                }
                break;

            case ALLOCATE:
                if (memoryWaitCounter > 0) {
                    action = "MEM_BUSY: Fetching Addr " + to_string(req->address) + " from Memory... (" + to_string(memoryWaitCounter) + ")";
                    memoryWaitCounter--;
                } else {
                    // Simulate fetching data from memory (e.g., address * 10 is the "memory data")
                    int fetchedData = req->address * 10; 
                    action = "MEM_DONE: Fetched Addr " + to_string(req->address) + " [Val: " + to_string(fetchedData) + "]. Valid=1, Dirty=0.";
                    cache.tag = req->address;
                    cache.data = fetchedData;
                    cache.valid = true;
                    cache.dirty = false;
                    nextState = COMPARE_TAG; 
                }
                break;
        }

        printTrace(cycle, currentState, action, cacheReady);
        currentState = nextState;
    }

    void printTrace(int cycle, State state, string action, bool ready) {
        string stateNames[] = {"IDLE", "COMPARE_TAG", "WRITE_BACK", "ALLOCATE"};
        cout << "| " << setw(5) << cycle 
             << " | " << setw(12) << stateNames[state] 
             << " | " << setw(8) << (ready ? "READY" : "BUSY")
             << " | " << action << endl;
    }

    bool isIdle() { return currentState == IDLE; }
};

void printHeader() {
    cout << "\n" << string(110, '-') << endl;
    cout << "| " << left << setw(5) << "Cycle" 
         << " | " << setw(12) << "State" 
         << " | " << setw(8) << "Signal" 
         << " | " << "Hardware Logic Execution Trace" << endl;
    cout << string(110, '-') << endl;
}

int main() {
    CacheController controller;
    int globalCycle = 1;

    cout << "=== CACHE FSM CONTROLLER SIMULATOR ===" << endl;
    
    printHeader();
    controller.update(nullptr, globalCycle++);
    cout << string(110, '-') << endl;

    while (true) {
        string type;
        cout << "\nCommand [READ <addr>] or [WRITE <addr> <val>] or [EXIT]: ";
        if (!(cin >> type)) break;
        transform(type.begin(), type.end(), type.begin(), ::toupper);

        if (type == "EXIT") break;

        int addr, val = 0;
        cin >> addr;
        if (type == "WRITE") {
            cin >> val;
        }

        Request currentReq = {type, addr, val};
        printHeader();

        while (true) {
            controller.update(&currentReq, globalCycle++);
            if (controller.isIdle()) break;
        }
        cout << string(110, '-') << endl;
    }

    return 0;
}