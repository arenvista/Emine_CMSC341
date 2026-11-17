// CMSC 341 - Fall 26 - Project 4
#include "dealer.h"

/*

The constructor takes size to specify the length of the current hash table,
and hash is a function pointer to a hash function.
The table size must be a prime number between MINPRIME and MAXPRIME.
If the user passes a size less than MINPRIME, the capacity must be set to MINPRIME.
If the user passes a size larger than MAXPRIME, the capacity must be set to MAXPRIME.
If the user passes a non-prime number the capacity must be set to the smallest prime
number greater than user's value.
The probing parameter specifies the type of collision handling policy for the
current hash table.
Moreover, the constructor creates memory for the current table
and initializes all member variables.

*/

CarDB::CarDB(int size, hash_fn hash, prob_t probing = DEFPOLCY){

    if (isPrime(size)){

        if (size > MAXPRIME){
            m_currentCap = MAXPRIME;
        }

        if (size < MINPRIME){
            m_currentCap = MINPRIME;
        }

        else{
            m_currentCap = size; 
        } 
    }

    else{
        m_currentCap = findNextPrime(size);
    }
    m_currentSize = 0;
    m_hash = hash;
    m_currProbing = probing;
    m_currNumDeleted = 0; 
    m_currentTable = new Car * [size];
    m_oldSize = 0;
    m_currProbing = probing;
    m_currNumDeleted = 0; 

}

CarDB::~CarDB(){

    if (m_currentTable != nullptr){

        for (int i = 0; i < m_currentCap; i++){
            if (m_currentTable[i] != nullptr){
                delete m_currentTable[i];
            }

        }
    }
    delete m_currentTable;
    

    if (m_oldTable != nullptr){

        for (int i = 0; i < m_oldCap; i++){
            if (m_oldTable[i] != nullptr){
                delete m_oldTable[i];
            }

        }
        delete m_oldTable;
    }



} 


void CarDB::changeProbPolicy(prob_t policy){
    
}

bool CarDB::insert(Car car){
    
}

bool CarDB::remove(Car car){
    
}

const Car CarDB::getCar(string model, int id) const{
    
}

bool CarDB::updateDealer(Car car, int id){
    
}

float CarDB::lambda() const {
    
}

float CarDB::deletedRatio() const {
    
}

void CarDB::dump() const {
    cout << "Dump for the current table: " << endl;
    if (m_currentTable != nullptr)
        for (int i = 0; i < m_currentCap; i++) {
            cout << "[" << i << "] : " << m_currentTable[i] << endl;
        }
    cout << "Dump for the old table: " << endl;
    if (m_oldTable != nullptr)
        for (int i = 0; i < m_oldCap; i++) {
            cout << "[" << i << "] : " << m_oldTable[i] << endl;
        }
}

bool CarDB::isPrime(int number){
    bool result = true;
    for (int i = 2; i <= number / 2; ++i) {
        if (number % i == 0) {
            result = false;
            break;
        }
    }
    return result;
}

int CarDB::findNextPrime(int current){
    //we always stay within the range [MINPRIME-MAXPRIME]
    //the smallest prime starts at MINPRIME
    if (current < MINPRIME) current = MINPRIME-1;
    for (int i=current; i<MAXPRIME; i++) { 
        for (int j=2; j*j<=i; j++) {
            if (i % j == 0) 
                break;
            else if (j+1 > sqrt(i) && i != current) {
                return i;
            }
        }
    }
    //if a user tries to go over MAXPRIME
    return MAXPRIME;
}
