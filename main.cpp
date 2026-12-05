#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

class BillingSystem {
private:
    vector<queue<string>> counters;

public:
    BillingSystem(int num_counters) {
        counters.resize(num_counters);
    }

    void customerArrives(string name) {
        // Find the counter with the minimum queue size
        int shortestIdx = 0;
        for (int i = 1; i < counters.size(); i++) {
            if (counters[i].size() < counters[shortestIdx].size()) {
                shortestIdx = i;
            }
        }
        counters[shortestIdx].push(name);
        cout << "[+] " << name << " joined Counter " << (shortestIdx + 1) << endl;
    }

    void serveCustomer(int counterNum) {
        int idx = counterNum - 1;
        if (idx >= 0 && idx < counters.size() && !counters[idx].empty()) {
            string served = counters[idx].front();
            counters[idx].pop(); // Remove from front
            cout << "[-] Counter " << counterNum << " finished billing " << served << endl;
        } else {
            cout << "[!] Counter " << counterNum << " is already empty." << endl;
        }
    }

    void showStatus() {
        cout << "\n--- Current Counter Status ---" << endl;
        for (int i = 0; i < counters.size(); i++) {
            cout << "Counter " << (i + 1) << " (" << counters[i].size() << " waiting): ";
            
            // Copy queue to print elements without destroying the original
            queue<string> temp = counters[i];
            while (!temp.empty()) {
                cout << temp.front() << " ";
                temp.pop();
            }
            cout << endl;
        }
        cout << "------------------------------\n" << endl;
    }
};

int main() {
    BillingSystem store(3);

    store.customerArrives("Dikshant");
    store.customerArrives("Aaryan");
    store.customerArrives("Ayush");
    store.customerArrives("Charanjeet");

    store.showStatus();

    store.serveCustomer(1);
    store.customerArrives("Manish");

    store.showStatus();

    return 0;
}