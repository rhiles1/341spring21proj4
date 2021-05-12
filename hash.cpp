// CMSC 341 - Spring 2021 - Project 4
// hash.cpp
// The impleme ntation of the class HashTable
#include "hash.h"
#include "math.h"

HashTable::HashTable(unsigned size, hash_fn hash) {
    if (size <= MINPRIME) {
        m_capacity = MINPRIME;
    } else if (size >= MAXPRIME) {
        m_capacity = MAXPRIME;
    } else if (isPrime(size)) {
        m_capacity = size;
    } else {
        m_capacity = findNextPrime(size);
    }

    m_size = 0;
    m_numDeleted = 0;
    m_hash = hash;
    m_table = new Person[m_capacity];
    m_currentProb = LINEAR;
}

HashTable::~HashTable() {
    delete[] m_table;
}

bool HashTable::insert(Person person) {
    int l = 0;
    int index = 0;
    if (m_currentProb == LINEAR) { // linear case
        while (m_table[(m_hash(person.key()) + l) % m_capacity].key() != "") {
            if (m_table[(m_hash(person.key()) + l) % m_capacity].serial() == person.serial())
                throw overflow_error("Can't insert duplicates! ");
            l++;
        }
        index = (m_hash(person.key()) + l) % m_capacity;
    } else { // quadratic case
        while (m_table[((m_hash(person.key()) % tableSize()) + l * l) % m_capacity].key() != "") {
            l++;
        }
        index = ((m_hash(person.key()) % tableSize()) + l * l) % m_capacity;
    }
    m_table[index] = person;
    m_size++;

    if (lambda() > 0.5) { // check for criteria to change probing policy
        if (m_currentProb == LINEAR) {
            setProbingPolicy(QUADRATIC);
        } else {
            setProbingPolicy(LINEAR);
        }
    }
    // if so we rehash, change size, change probing policy, and re initialize variables to appropriate values
    // fns returns true if successfully inserted
    // check for duplicate objects
    return true;
}

bool HashTable::remove(Person person) {
    for (unsigned i = 0; i < m_capacity; ++i) {
        if (m_table[i].key() == person.key() && m_table[i].serial() == person.serial()) {
            m_table[i] = DELETED;
            m_table[i].setKey(DELETEDKEY);

            m_numDeleted++;
        }
    }

    if (deletedRatio() > 0.25) { // check to rehash
        if (m_currentProb == LINEAR) {
            setProbingPolicy(QUADRATIC);
        } else {
            setProbingPolicy(LINEAR);
        }
    }
    return true;
}

void HashTable::setProbingPolicy(probing prob) {
    int newCapacity = findNextPrime(4 * (int) (m_size - m_numDeleted));
    Person *newTable = new Person[newCapacity];
    m_currentProb = prob;

    for (unsigned i = 0; i < m_capacity; ++i) {
        if (m_table[i].key() != DELETEDKEY) {
            Person person = m_table[i]; // implement an insert helper

            int l = 0;
            int index = 0;
            if (m_currentProb == LINEAR) { // linear case
                while (newTable[(m_hash(person.key()) + l) % newCapacity].key() != "") {
                    l++;
                }
                index = (m_hash(person.key()) + l) % newCapacity;
            } else { // quadratic case
                while (newTable[((m_hash(person.key()) % newCapacity) + l * l) % newCapacity].key() != "") {
                    l++;
                }
                index = ((m_hash(person.key()) % newCapacity) + l * l) % newCapacity;
            }
            newTable[index] = person;
        } else {
            m_size--;
        }
    }
    delete[] m_table;
    m_capacity = newCapacity;
    m_numDeleted = 0;
    m_table = newTable;
}

float HashTable::lambda() const {
    return (float) m_size / (float) m_capacity;
}

float HashTable::deletedRatio() const {
    return (float) m_numDeleted / (float) m_size;
}

void HashTable::dump() const {
    for (unsigned i = 0; i < m_capacity; i++) {
        cout << "[" << i << "] : " << m_table[i] << endl;
    }
}

bool HashTable::isPrime(int number) {
    // If number is prime this function returns true
    // otherwise it returns false
    bool result = true;
    for (int i = 2; i <= number / 2; ++i) {
        if (number % i == 0) {
            result = false;
            break;
        }
    }
    return result;
}

int HashTable::findNextPrime(int current) {
    //we won't go beyond MAXPRIME
    //the smallest prime would be next after MINPRIME
    if (current < MINPRIME) current = MINPRIME;
    for (int i = current; i < MAXPRIME; i++) {
        for (int j = 2; j * j <= i; j++) {
            if (i % j == 0)
                break;
            else if (j + 1 > sqrt(i) && i != current) {
                return i;
            }
        }
    }
    //if a user tries to go over MAXPRIME
    return MAXPRIME;
}
