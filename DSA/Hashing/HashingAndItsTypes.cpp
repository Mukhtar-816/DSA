#include <iostream>
#include <vector>
#include <list>
#include <iomanip>
using namespace std;

/*
    ============================
       HASHING (Full Concepts)
    ============================

    Hashing = Technique to map keys -> index in a hash table.
    Functions:
       - Insert
       - Search
       - Delete

    Collision = When two keys map to the same index.

    Collision Handling Techniques:
    ------------------------------
    1. SEPARATE CHAINING (Linked Lists in each bucket)
    2. OPEN ADDRESSING:
         a. Linear Probing
         b. Quadratic Probing
         c. Double Hashing
*/


/* ============================================================
   1. HASH TABLE USING SEPARATE CHAINING (Linked Lists)
   ============================================================ */

class HashChaining {
private:
    vector<list<int>> table;
    int size;

    int hashFunc(int key) const {
        return key % size;
    }

public:
    HashChaining(int s = 10) : size(s) {
        table.resize(size);
    }

    void insert(int key) {
        int idx = hashFunc(key);
        table[idx].push_back(key);
    }

    bool search(int key) {
        int idx = hashFunc(key);
        for (int x : table[idx]) {
            if (x == key) return true;
        }
        return false;
    }

    void remove(int key) {
        int idx = hashFunc(key);
        table[idx].remove(key);
    }

    void print() const {
        cout << "\n--- Hash Table (Chaining) ---\n";
        for (int i = 0; i < size; i++) {
            cout << i << " -> ";
            for (int x : table[i]) cout << x << " ";
            cout << "\n";
        }
    }
};


/* ============================================================
   2. HASH TABLE WITH LINEAR PROBING
   ============================================================ */

class HashLinear {
private:
    vector<int> table;
    int size;
    const int EMPTY = -1;
    const int DELETED = -2;

    int hashFunc(int key) const {
        return key % size;
    }

public:
    HashLinear(int s = 10) : size(s) {
        table.assign(size, EMPTY);
    }

    void insert(int key) {
        int idx = hashFunc(key);

        for (int i = 0; i < size; i++) {
            int probe = (idx + i) % size;
            if (table[probe] == EMPTY || table[probe] == DELETED) {
                table[probe] = key;
                return;
            }
        }
        cout << "Table Full, Cannot Insert!\n";
    }

    bool search(int key) {
        int idx = hashFunc(key);

        for (int i = 0; i < size; i++) {
            int probe = (idx + i) % size;
            if (table[probe] == EMPTY) return false;
            if (table[probe] == key) return true;
        }
        return false;
    }

    void remove(int key) {
        int idx = hashFunc(key);

        for (int i = 0; i < size; i++) {
            int probe = (idx + i) % size;
            if (table[probe] == key) {
                table[probe] = DELETED;
                return;
            }
        }
    }

    void print() const {
        cout << "\n--- Hash Table (Linear Probing) ---\n";
        for (int i = 0; i < size; i++)
            cout << i << " : " << table[i] << "\n";
    }
};


/* ============================================================
   3. HASH TABLE WITH QUADRATIC PROBING
   ============================================================ */

class HashQuadratic {
private:
    vector<int> table;
    int size;
    const int EMPTY = -1;
    const int DELETED = -2;

    int hashFunc(int key) const {
        return key % size;
    }

public:
    HashQuadratic(int s = 10) : size(s) {
        table.assign(size, EMPTY);
    }

    void insert(int key) {
        int idx = hashFunc(key);

        for (int i = 0; i < size; i++) {
            int probe = (idx + i*i) % size;
            if (table[probe] == EMPTY || table[probe] == DELETED) {
                table[probe] = key;
                return;
            }
        }
        cout << "Table Full, Cannot Insert!\n";
    }

    bool search(int key) {
        int idx = hashFunc(key);

        for (int i = 0; i < size; i++) {
            int probe = (idx + i*i) % size;
            if (table[probe] == EMPTY) return false;
            if (table[probe] == key) return true;
        }
        return false;
    }

    void remove(int key) {
        int idx = hashFunc(key);
        for (int i = 0; i < size; i++) {
            int probe = (idx + i*i) % size;
            if (table[probe] == key) {
                table[probe] = DELETED;
                return;
            }
        }
    }

    void print() const {
        cout << "\n--- Hash Table (Quadratic Probing) ---\n";
        for (int i = 0; i < size; i++)
            cout << i << " : " << table[i] << "\n";
    }
};


/* ============================================================
   4. HASH TABLE WITH DOUBLE HASHING
   ============================================================ */

class HashDouble {
private:
    vector<int> table;
    int size;
    const int EMPTY = -1;
    const int DELETED = -2;

    int hash1(int key) const { return key % size; }
    int hash2(int key) const { return 7 - (key % 7); } // Must be non-zero

public:
    HashDouble(int s = 10) : size(s) {
        table.assign(size, EMPTY);
    }

    void insert(int key) {
        int idx1 = hash1(key);
        int idx2 = hash2(key);

        for (int i = 0; i < size; i++) {
            int probe = (idx1 + i*idx2) % size;
            if (table[probe] == EMPTY || table[probe] == DELETED) {
                table[probe] = key;
                return;
            }
        }
        cout << "Table Full, Cannot Insert!\n";
    }

    bool search(int key) {
        int idx1 = hash1(key);
        int idx2 = hash2(key);

        for (int i = 0; i < size; i++) {
            int probe = (idx1 + i*idx2) % size;
            if (table[probe] == EMPTY) return false;
            if (table[probe] == key) return true;
        }
        return false;
    }

    void remove(int key) {
        int idx1 = hash1(key);
        int idx2 = hash2(key);

        for (int i = 0; i < size; i++) {
            int probe = (idx1 + i*idx2) % size;
            if (table[probe] == key) {
                table[probe] = DELETED;
                return;
            }
        }
    }

    void print() const {
        cout << "\n--- Hash Table (Double Hashing) ---\n";
        for (int i = 0; i < size; i++)
            cout << i << " : " << table[i] << "\n";
    }
};


/* ============================================================
   MAIN: DEMO FOR ALL HASHING METHODS
   ============================================================ */

int main() {
    vector<int> keys = {10, 20, 30, 42, 13, 25, 17, 29};

    // 1. Chaining
    HashChaining chain(7);
    for (int k : keys) chain.insert(k);
    chain.print();

    // 2. Linear Probing
    HashLinear linear(10);
    for (int k : keys) linear.insert(k);
    linear.print();

    // 3. Quadratic Probing
    HashQuadratic quad(10);
    for (int k : keys) quad.insert(k);
    quad.print();

    // 4. Double Hashing
    HashDouble dh(10);
    for (int k : keys) dh.insert(k);
    dh.print();
}
