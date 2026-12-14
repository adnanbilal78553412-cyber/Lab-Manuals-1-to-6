#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <unordered_map>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

size_t hashString(const string& value, size_t tableSize) {
    size_t hashValue = 0;
    for (size_t i = 0; i < value.size(); ++i) {
        unsigned char character = static_cast<unsigned char>(value[i]);
        hashValue = (hashValue * 31 + character) % tableSize;
    }
    return hashValue;
}

class ChainingHashTable {
private:
    vector<list<pair<string, string> > > table;
    int collisions;

public:
    explicit ChainingHashTable(size_t size) : table(size), collisions(0) {}

    void insert(const string& key, const string& value) {
        size_t index = hashString(key, table.size());
        if (!table[index].empty()) ++collisions;

        for (list<pair<string, string> >::iterator it = table[index].begin();
             it != table[index].end(); ++it) {
            if (it->first == key) {
                it->second = value;
                return;
            }
        }
        table[index].push_back(make_pair(key, value));
    }

    bool search(const string& key, string& value) const {
        size_t index = hashString(key, table.size());
        for (list<pair<string, string> >::const_iterator it = table[index].begin();
             it != table[index].end(); ++it) {
            if (it->first == key) {
                value = it->second;
                return true;
            }
        }
        return false;
    }

    int getCollisions() const {
        return collisions;
    }
};

class LinearProbingHashTable {
private:
    struct Entry {
        string key;
        string value;
        int state;
        Entry() : state(0) {}
    };

    vector<Entry> table;
    int collisions;
    int probes;

public:
    explicit LinearProbingHashTable(size_t size)
        : table(size), collisions(0), probes(0) {}

    bool insert(const string& key, const string& value) {
        size_t start = hashString(key, table.size());

        for (size_t step = 0; step < table.size(); ++step) {
            size_t index = (start + step) % table.size();
            ++probes;

            if (table[index].state == 1 && table[index].key == key) {
                table[index].value = value;
                return true;
            }

            if (table[index].state != 1) {
                table[index].key = key;
                table[index].value = value;
                table[index].state = 1;
                return true;
            }

            ++collisions;
        }
        return false;
    }

    bool search(const string& key, string& value) {
        size_t start = hashString(key, table.size());

        for (size_t step = 0; step < table.size(); ++step) {
            size_t index = (start + step) % table.size();
            ++probes;

            if (table[index].state == 0) return false;
            if (table[index].state == 1 && table[index].key == key) {
                value = table[index].value;
                return true;
            }
        }
        return false;
    }

    bool remove(const string& key) {
        size_t start = hashString(key, table.size());

        for (size_t step = 0; step < table.size(); ++step) {
            size_t index = (start + step) % table.size();
            ++probes;

            if (table[index].state == 0) return false;
            if (table[index].state == 1 && table[index].key == key) {
                table[index].state = 2;
                return true;
            }
        }
        return false;
    }

    int getCollisions() const {
        return collisions;
    }

    int getProbes() const {
        return probes;
    }
};

int main() {
    cout << "STUDENT RECORDS USING SEPARATE CHAINING\n";
    ChainingHashTable studentTable(17);
    studentTable.insert("FA24-001", "Ali");
    studentTable.insert("FA24-002", "Sara");
    studentTable.insert("FA24-003", "Ahmed");
    studentTable.insert("FA24-004", "Ayesha");

    string studentName;
    const string searchId = "FA24-003";
    if (studentTable.search(searchId, studentName)) {
        cout << searchId << " belongs to " << studentName << '\n';
    } else {
        cout << "Student record not found\n";
    }
    cout << "Chaining collisions: " << studentTable.getCollisions() << "\n\n";

    cout << "LINEAR PROBING WITH TOMBSTONE DELETION\n";
    LinearProbingHashTable records(17);
    records.insert("101", "Hamza");
    records.insert("118", "Noor");
    records.insert("135", "Usman");
    records.insert("152", "Mariam");

    string name;
    if (records.search("135", name)) cout << "Found ID 135: " << name << '\n';
    records.remove("118");
    cout << "ID 118 deleted\n";
    records.insert("169", "Hira");
    cout << "ID 169 inserted after deletion\n";
    cout << "Linear probing collisions: " << records.getCollisions() << '\n';
    cout << "Linear probing operations: " << records.getProbes() << "\n\n";

    cout << "COLLISIONS AND PROBES AT DIFFERENT LOAD FACTORS\n";
    const double loadFactors[] = {0.5, 0.7, 0.9};
    const int tableSize = 101;

    cout << left << setw(16) << "Load factor" << setw(18) << "Chaining collisions"
         << "Linear collisions\n";

    for (int test = 0; test < 3; ++test) {
        int itemCount = static_cast<int>(tableSize * loadFactors[test]);
        ChainingHashTable chainTable(tableSize);
        LinearProbingHashTable probeTable(tableSize);

        for (int i = 0; i < itemCount; ++i) {
            string key = "STUDENT-" + to_string(i * 37 + 11);
            chainTable.insert(key, "Name" + to_string(i));
            probeTable.insert(key, "Name" + to_string(i));
        }

        cout << left << setw(16) << loadFactors[test]
             << setw(18) << chainTable.getCollisions()
             << probeTable.getCollisions() << '\n';
    }

    cout << "\nWORD FREQUENCY USING unordered_map\n";
    string paragraph =
        "data structures help organize data data structures support efficient searching "
        "and sorting hashing supports fast searching data is stored using hash tables "
        "and hash tables use hash functions";

    unordered_map<string, int> frequency;
    istringstream words(paragraph);
    string word;

    while (words >> word) {
        for (size_t i = 0; i < word.size(); ++i) {
            if (word[i] >= 'A' && word[i] <= 'Z') word[i] = static_cast<char>(word[i] - 'A' + 'a');
        }
        ++frequency[word];
    }

    vector<pair<string, int> > ranking(frequency.begin(), frequency.end());
    sort(ranking.begin(), ranking.end(),
         [](const pair<string, int>& first, const pair<string, int>& second) {
             if (first.second == second.second) return first.first < second.first;
             return first.second > second.second;
         });

    int limit = ranking.size() < 10 ? static_cast<int>(ranking.size()) : 10;
    for (int i = 0; i < limit; ++i) {
        cout << left << setw(16) << ranking[i].first << ranking[i].second << '\n';
    }

    cout << "\nA good hash function distributes keys uniformly and minimizes collisions.\n";
    cout << "Load factor is the number of stored entries divided by the table capacity.\n";
    cout << "Tombstones preserve the probe sequence after a key is deleted.\n";
    cout << "Average hashing operations are O(1); worst case is O(n).\n";
    cout << "Prime table sizes help reduce repeated patterns in modular hashing.\n";

    return 0;
}
