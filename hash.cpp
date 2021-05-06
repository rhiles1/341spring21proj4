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
    delete [] m_table;
}

bool HashTable::insert(Person person) {
    insertHelper(person);

    // check for criteria to change probing policy
    if (lambda() > 0.5) {
        if (m_currentProb == LINEAR) {
            setProbingPolicy(QUADRATIC);
        } else {
            setProbingPolicy(LINEAR);
        }
    }
    // if so we rehash, chang esize, change probing pocly, and reitinalzied variables to appripriate values
    // fns returns true if scucessfuly inserted
    // check for duplicate objects

}

void HashTable::insertHelper(Person person) {
    int i = 0;
    int index = 0;
    if (m_currentProb == LINEAR) { // linear case

        while (m_table[(m_hash(person.key()) + i) % m_capacity].key() != "") {
            i++;
        }
        index = (m_hash(person.key()) + i) % m_capacity;
    } else { // quadratic case
        while (m_table[((m_hash(person.key()) % tableSize()) + i * i) % m_capacity].key() != "") {
            i++;
        }
        index = ((m_hash(person.key()) % tableSize()) + i * i) % m_capacity;
    }
    m_table[index] = person;
    m_size++;
}

bool HashTable::remove(Person person) {
    for (int i = 0; i < m_capacity; ++i) {
        if (m_table[i].key() == person.key() && m_table[i].serial() == person.serial()) {
            m_table[i] = DELETED;
            m_table[i].setKey(DELETEDKEY);

            m_numDeleted++;
        }
    }

    // check to rehash
    if (deletedRatio() > 0.25) {
        if (m_currentProb == LINEAR) {
            setProbingPolicy(QUADRATIC);
            m_numDeleted = 0;
        } else {
            setProbingPolicy(LINEAR);
            m_numDeleted = 0;
        }
    }
}

void HashTable::setProbingPolicy(probing prob) {
    HashTable newTable(findNextPrime(4 * (int)(m_size - m_numDeleted)), m_hash);
    newTable.m_currentProb = prob;

    for (int i = 0; i < m_capacity; ++i) {
        if (m_table[i].key() != DELETEDKEY && m_table[i].key() != "")
            newTable.insertHelper(m_table[i]); // implement an insert helper
    }

    delete [] m_table;

    // deallocated old memory
    m_capacity = newTable.m_capacity;
    m_size = newTable.m_size;
    // address deleted m_numdeleted...
    m_hash = newTable.m_hash;
    m_table = newTable.m_table;
    m_currentProb = prob;

}

float HashTable::lambda() const {
    return (float) m_size / (float) m_capacity;
}

float HashTable::deletedRatio() const {
    return (float) m_numDeleted / (float) m_size;
}

void HashTable::dump() const {
    for (int i = 0; i < m_capacity; i++) {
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



// probably need to refefactor bc im getting stuck in a loop bc of lmabda