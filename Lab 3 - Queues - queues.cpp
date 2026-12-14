#include <iostream>
#include <vector>
#include <queue>
#include <deque>
#include <iomanip>
#include <stdexcept>

using namespace std;

class CircularQueue {
private:
    vector<int> data;
    int frontIndex;
    int rearIndex;
    int count;

public:
    explicit CircularQueue(int capacity)
        : data(capacity), frontIndex(0), rearIndex(-1), count(0) {}

    bool isEmpty() const {
        return count == 0;
    }

    bool isFull() const {
        return count == static_cast<int>(data.size());
    }

    void enqueue(int value) {
        if (isFull()) throw runtime_error("Queue is full");
        rearIndex = (rearIndex + 1) % static_cast<int>(data.size());
        data[rearIndex] = value;
        ++count;
    }

    int dequeue() {
        if (isEmpty()) throw runtime_error("Queue is empty");
        int value = data[frontIndex];
        frontIndex = (frontIndex + 1) % static_cast<int>(data.size());
        --count;
        return value;
    }

    void display() const {
        for (int i = 0; i < count; ++i) {
            cout << data[(frontIndex + i) % static_cast<int>(data.size())] << ' ';
        }
        cout << '\n';
    }
};

struct Truck {
    int id;
    int arrival;
    int priority;
};

struct PriorityCompare {
    bool operator()(const Truck& first, const Truck& second) const {
        if (first.priority == second.priority) return first.arrival > second.arrival;
        return first.priority < second.priority;
    }
};

double simulateSilo(int bays, bool usePriority) {
    const int truckCount = 12;
    const int serviceTime = 5;
    const int arrivals[truckCount] = {0, 1, 2, 3, 5, 6, 8, 9, 11, 13, 14, 16};
    const int priorities[truckCount] = {1, 2, 1, 3, 2, 1, 3, 2, 1, 3, 2, 1};

    priority_queue<Truck, vector<Truck>, PriorityCompare> priorityLine;
    queue<Truck> normalLine;
    vector<int> bayAvailable(bays, 0);
    int totalWaiting = 0;

    for (int i = 0; i < truckCount; ++i) {
        Truck truck;
        truck.id = i + 1;
        truck.arrival = arrivals[i];
        truck.priority = priorities[i];

        int selectedBay = 0;
        for (int b = 1; b < bays; ++b) {
            if (bayAvailable[b] < bayAvailable[selectedBay]) selectedBay = b;
        }

        if (usePriority) priorityLine.push(truck);
        else normalLine.push(truck);

        while ((usePriority ? !priorityLine.empty() : !normalLine.empty())) {
            Truck nextTruck;
            if (usePriority) {
                nextTruck = priorityLine.top();
                priorityLine.pop();
            } else {
                nextTruck = normalLine.front();
                normalLine.pop();
            }

            int startTime = bayAvailable[selectedBay] > nextTruck.arrival
                ? bayAvailable[selectedBay] : nextTruck.arrival;
            totalWaiting += startTime - nextTruck.arrival;
            bayAvailable[selectedBay] = startTime + serviceTime;

            selectedBay = 0;
            for (int b = 1; b < bays; ++b) {
                if (bayAvailable[b] < bayAvailable[selectedBay]) selectedBay = b;
            }
        }
    }

    return static_cast<double>(totalWaiting) / truckCount;
}

int main() {
    cout << "CIRCULAR QUEUE\n";
    CircularQueue circularQueue(5);
    circularQueue.enqueue(10);
    circularQueue.enqueue(20);
    circularQueue.enqueue(30);
    circularQueue.enqueue(40);
    cout << "Queue contents: ";
    circularQueue.display();
    cout << "Removed: " << circularQueue.dequeue() << '\n';
    circularQueue.enqueue(50);
    circularQueue.enqueue(60);
    cout << "After wrap-around: ";
    circularQueue.display();
    cout << "Full: " << (circularQueue.isFull() ? "Yes" : "No") << "\n\n";

    cout << "STANDARD QUEUE AND DEQUE\n";
    queue<string> serviceQueue;
    serviceQueue.push("Customer 1");
    serviceQueue.push("Customer 2");
    serviceQueue.push("Customer 3");
    cout << "Next customer: " << serviceQueue.front() << '\n';
    serviceQueue.pop();
    cout << "Next after service: " << serviceQueue.front() << '\n';

    deque<int> doubleEnded;
    doubleEnded.push_back(20);
    doubleEnded.push_front(10);
    doubleEnded.push_back(30);
    cout << "Deque: ";
    for (deque<int>::const_iterator it = doubleEnded.begin(); it != doubleEnded.end(); ++it) {
        cout << *it << ' ';
    }
    cout << "\n\n";

    cout << "GRAIN SILO SIMULATION\n";
    cout << left << setw(12) << "Bays" << setw(20) << "FIFO waiting"
         << "Priority waiting\n";
    for (int bays = 1; bays <= 3; ++bays) {
        cout << left << setw(12) << bays << setw(20) << fixed << setprecision(2)
             << simulateSilo(bays, false) << simulateSilo(bays, true) << '\n';
    }

    cout << "\nPRIORITY QUEUE SCHEDULER\n";
    priority_queue<Truck, vector<Truck>, PriorityCompare> scheduler;
    scheduler.push(Truck{1, 2, 1});
    scheduler.push(Truck{2, 3, 3});
    scheduler.push(Truck{3, 4, 2});
    while (!scheduler.empty()) {
        Truck item = scheduler.top();
        scheduler.pop();
        cout << "Truck " << item.id << " with priority " << item.priority << '\n';
    }

    return 0;
}
