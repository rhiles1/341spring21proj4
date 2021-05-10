// CMSC 341 - Spring 2021 - Project 4
// driver.cpp
// Simple driver program for use with HashTable class
#include "hash.h"
#include <random>

// Using a fixed seed value generates always the same sequence
// of pseudorandom numbers, e.g. reproducing scientific experiments
// here it helps us with testing since the same sequence repeats
std::mt19937 generator(10);// 10 is the fixed seed value

// We distribute the pseudorandom numbers uniformaly within
// the range [1000,99999]
std::uniform_int_distribution<> distribution(1000, 99999);

// The hash function used by HashTable class
unsigned int hashCode(const string str);

// the function to generate random serial numbers
unsigned int vaccineSerial() { return distribution(generator); }

class Tester { // Tester class to implement test functions
public:
    Tester() {}

    ~Tester() {}

    bool TestLinearProbing() {
        HashTable aTable(101, hashCode);
        vector<Person> tempCopy;
        for (int i = 0; i < 50; i++) {
            int temp = vaccineSerial();// generates a random number
            aTable.insert(Person("Rob", temp));
            tempCopy.push_back(Person("Rob", temp));
        }

        for (int i = 0; i < 50; ++i) {
            int l = 0;
            int index = 0;
            while (aTable.m_table[(aTable.m_hash(tempCopy[i].key()) + l) % aTable.m_capacity].serial() !=
                   tempCopy[i].serial()) {
                l++;
            }
            if (aTable.m_table[(aTable.m_hash(tempCopy[i].key()) + l) % aTable.m_capacity].key() != tempCopy[i].key())
                throw underflow_error("");
        }
        return true;
    }

    bool TestQuadraticProbing() {
        HashTable aTable(101, hashCode);
        vector<Person> tempCopy;
        for (int i = 0; i < 60; i++) {
            int temp = vaccineSerial();// generates a random number
            aTable.insert(Person("Rob", temp));
            tempCopy.push_back(Person("Rob", temp));
        }

        for (int i = 0; i < 50; ++i) {
            int l = 0;
            int index = 0;
            while (aTable.m_table[((aTable.m_hash(tempCopy[i].key()) % aTable.tableSize()) + l * l) % aTable.m_capacity].serial() != tempCopy[i].serial()) {
                l++;
            }
            if (aTable.m_table[((aTable.m_hash(tempCopy[i].key()) % aTable.tableSize()) + l * l) % aTable.m_capacity].key() != tempCopy[i].key())
                throw underflow_error("");
        }
        return true;
    }

    bool TestRehashInsertion() {
        HashTable aTable(101, hashCode);
        for (int i = 0; i < 50; i++) {
            int temp = vaccineSerial();// generates a random number
            aTable.insert(Person("Rob", temp));
        }
        probing temp = aTable.m_currentProb;
        for (int i = 0; i < 50; i++) {
            int temp = vaccineSerial();// generates a random number
            aTable.insert(Person("Rob", temp));
        }
        if (aTable.m_currentProb == temp)
            throw underflow_error(""); // probing shoudld've changed
        else
            return true;
    }

    bool TestRehashRemoval() {
        HashTable aTable(101, hashCode);
        vector<Person> tempCopy;
        for (int i = 0; i < 55; i++) {
            int temp = vaccineSerial();// generates a random number
            aTable.insert(Person("Rob", temp));
            tempCopy.push_back(Person("Rob", temp));
        }

        probing temp = aTable.m_currentProb;

        for (int i = 0; i < 15; i++) {
            aTable.remove(tempCopy[i]);
        }
        if (aTable.m_currentProb == temp)
            throw underflow_error(""); // probing should've changed
        else
            return true;
    }

    bool TestProbe() {
        HashTable aTable(101, hashCode);
        for (int i = 0; i < 50; i++) {
            int temp = vaccineSerial();// generates a random number
            aTable.insert(Person("Rob", temp));
        }
        probing temp = aTable.m_currentProb;

        aTable.setProbingPolicy(QUADRATIC);

        if (aTable.m_currentProb == temp)
            throw underflow_error(""); // probing should've changed
        else
            return true;
    }
};

int main() {
    { // test remove and insertion
        // We use this temp array to store some data points for later use
        int tempSerials[50] = {0};
        int secondIndex = 0;
        // create a hash table with the size 101, and the hash function hashCode
        HashTable aTable(101, hashCode);
        int temp = 0;
        // we insert 50 Person objects with the same key, person's name is the key
        for (int i = 0; i < 50; i++) {
            temp = vaccineSerial();// generates a random number
            if (i % 3 == 0) {//this saves 17 numbers from the generated numbers for later use
                tempSerials[secondIndex] = temp;
                cout << temp << " was saved for later use." << endl;
                secondIndex++;
            }
            // print the random numbers which are inserted
            cout << "Insertion # " << i << " => " << temp << endl;
            aTable.insert(Person("John", temp));
        }
        cout << "Message: dump after 50 insertions in a table with 101 buckets:" << endl;
        aTable.dump();

        // We insert a data point to change the load factor, this should initiate a rehash
        temp = vaccineSerial();
        cout << "Insertion # 51" << " => " << temp << endl;
        aTable.insert(Person("John", temp));
        cout << "Message: dump after 51st insertion, the rehash should have happended to a table with 211 buckets:"
             << endl;
        aTable.dump();

        // Now we remove some data points which were saved in tempSerials array
        // Deleting 13 data points changes the deleteRatio, it should initiate a rehash
        for (int i = 0; i < 14; i++)
            aTable.remove(Person("John", tempSerials[i]));
        cout << "Message: dump after 14 removes, a rehash should have happened to a table with 157 buckets," << endl;
        cout
                << "Message: after 13 removals the rehash happens, then the 14th removal will be tagged as DELETED in the new table."
                << endl;
        aTable.dump();
        cout << endl;
    }
    { // test linear probing
        try {
            Tester test1;
            if (test1.TestLinearProbing()) cout << "passed" << endl;
            else cout << "failed" << endl;
        } catch (underflow_error e) {
            cout << "failed" << endl;
        }
    }
    { // test quadratic probing
        try {
            Tester test1;
            if (test1.TestQuadraticProbing()) cout << "passed" << endl;
            else cout << "failed" << endl;
        } catch (underflow_error e) {
            cout << "failed" << endl;
        }
    }
    { // test insertion and rehash
        try {
            Tester test1;
            if (test1.TestRehashInsertion()) cout << "passed" << endl;
            else cout << "failed" << endl;
        } catch (underflow_error e) {
            cout << "failed" << endl;
        }
    }
    { // test remove and rehash
        try {
            Tester test1;
            if (test1.TestRehashRemoval()) cout << "passed" << endl;
            else cout << "failed" << endl;
        } catch (underflow_error e) {
            cout << "failed" << endl;
        }
    }
    { // test changing probe triggers a rehash
        try {
            Tester test1;
            if (test1.TestProbe()) cout << "passed" << endl;
            else cout << "failed" << endl;
        } catch (underflow_error e) {
            cout << "failed" << endl;
        }
    }
    return 0;
}

// The implementation of the hash function
// you can copy this function to your mytest.cpp file
unsigned int hashCode(const string str) {
    unsigned int val = 0;
    const unsigned int thirtyThree = 33;  // magic number from textbook
    for (int i = 0; i < str.length(); i++)
        val = val * thirtyThree + str[i];
    return val;
}

/* Insertion
 * There is some non-colliding data points in the hash table.
 * Insert multiple non-colliding keys.
 * Check whether they are inserted in the correct bucket (correct index).
 * Check whether the data size changes correctly.
*/



/*
Test the remove operation in the hash table.
*/
/*
Test linear probing is working correctly after insertions and removals.
*/
/*
Test quadratic probing is working correctly after insertions and removals.
*/
/*
Test the rehashing is triggered after insertions and removals.
*/
/*
Test changing the probing method triggers a rehash.
*/



