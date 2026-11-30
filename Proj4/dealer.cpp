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

    m_currentTable = new Car * [m_currentCap];

    for (int i = 0; i < m_currentCap; i++){

        m_currentTable[i] = nullptr;

    }

    m_currentSize = 0;
    m_hash = hash;
    m_currProbing = probing;
    m_currNumDeleted = 0; 
    m_oldSize = 0;
    m_oldProbing = probing;
    m_currNumDeleted = 0; 
    m_oldTable = nullptr;
    m_oldCap = 0;
    m_oldSize = 0;
    m_oldNumDeleted = 0;
    m_transferIndex = 0;

}

//Destructor deallocates the memory.

CarDB::~CarDB(){

    if (m_currentTable != nullptr){

        for (int i = 0; i < m_currentCap; i++){
            if (m_currentTable[i] != nullptr){
                delete m_currentTable[i];
                m_currentTable[i] = nullptr;
            }

        }
    }
    delete [] m_currentTable;
    m_currentTable = nullptr;
    

    if (m_oldTable != nullptr){

        for (int i = 0; i < m_oldCap; i++){
            if (m_oldTable[i] != nullptr){
                delete m_oldTable[i];
                m_oldTable[i] = nullptr;
            }

        }
    }

    delete [] m_oldTable;
    m_oldTable = nullptr;

} 

/*
The user can change the collision handling policy of the hash table at the runtime.
If a change request has been submitted by a user,
the new policy will be stored in the variable m_newPolicy.
Once the next rehash operation is initiated the new policy will be used for the newly
created hash table.
*/

void CarDB::changeProbPolicy(prob_t policy){
    m_newPolicy = policy;
}

/*
This function inserts an object into the current hash table.
The insertion index is determined by applying the hash function
m_hash that is set in the CarDB constructor and then reducing
the output of the hash function modulo the table size.
A sample hash function is provided in the driver.cpp file.
Hash collisions should be resolved using the probing policy
specified in the m_currProbing variable.
We insert into the table indicated by m_currentTable.
After every insertion we need to check for the proper criteria,
and if it is required, we need to rehash the entire table incrementally into a new table.
The incremental rehashing proceeds with scanning 25% of the table at a time and transfer
any live data found to the new table.
Once we transferred the live nodes in the first 25% of the table,
the second 25% live data will be transferred at the next operation (insertion or removal).
Once all data is transferred to the new table, the old table will be removed,
and its memory will be deallocated.
If the Car object is inserted, the function returns true, otherwise it returns false.
A Car object can only be inserted once. The hash table does not contain duplicate objects.
Moreover, the ID value should be a valid one falling in the range [MINID-MAXID].
Every Car object is a unique object carrying the Car's key and the ID. 
he Car's key is used for hashing.

- if the load factor becomes greater than 0.5, we need to rehash to a new hash table.

- The capacity of the new table would be the smallest prime number greater than
    4 times the current number of data points.
*/

bool CarDB::insert(Car car){

    if (car.m_dealer > MAXID || car.m_dealer < MINID){
        return false; 
    }

    Car foundCar = getCar(car.m_model, car.m_dealer);

    if(foundCar.getModel() == car.getModel() && foundCar.getDealer() == car.getDealer() && foundCar.getUsed() == true){
        cout << "found double" << endl;
        return false; 
    }

    int indexInsert = -1;

    for (int i = 0; i < m_currentCap; i++){

        int indexTable = getTableIndex(car.m_model, m_currentCap, m_currProbing, i);
        Car * currBucket = m_currentTable[indexTable];

        if  (currBucket == nullptr || currBucket->getModel() == ""){

            if (indexInsert == -1){

                indexInsert = indexTable;

            }

            break;

        }

        else if (!currBucket->getUsed()){

            if (indexInsert == -1){

                indexInsert = indexTable;

            }

        }
    }

    if (indexInsert == -1){
        
        cout << "ERROR: No available bucket found" << endl;
        return false; 
    }

    Car * insertCar = m_currentTable[indexInsert];

    if (insertCar == nullptr || insertCar->getModel() == ""){

        m_currentTable[indexInsert] = new Car(car.m_model, car.m_quantity, car.m_dealer, true);
        m_currentSize ++;

    }

    else{

        *insertCar = Car(car.m_model, car.m_quantity, car.m_dealer);
        m_currNumDeleted --;

    }

    if (m_oldTable == nullptr && lambda() > 0.5){

        /*
    m_currentSize = 0;
    m_hash = hash;
    m_currProbing = probing;
    m_currNumDeleted = 0; 
    m_oldSize = 0;
    m_currProbing = probing;
    m_currNumDeleted = 0; 
        */
        int tempSize = m_currentSize;
        prob_t tempProb = m_currProbing;
        int tempNumDeleted = m_currNumDeleted;
        Car** tempTable = m_currentTable;
        int tempCap = m_currentCap;
        int numActualData = m_currentSize - m_currNumDeleted;
        int newCap = findNextPrime(numActualData * 4);
        m_currentTable = new Car*[newCap];
        m_currentCap = newCap;
        m_currentSize = 0;
        m_currNumDeleted = 0;
        m_currProbing = m_newPolicy;

        for (int i = 0; i < m_currentCap; i++){

            m_currentTable[i] = nullptr;

        }

        m_oldTable = tempTable;
        m_oldSize = tempSize;
        m_oldCap = tempCap;
        m_oldProbing = tempProb;
        m_oldNumDeleted = tempNumDeleted;
        m_transferIndex = 0;
        transferDataTable();

    }

    else if( m_oldTable != nullptr){

        transferDataTable();

    }

    return true; 
}

/*
This function removes a data point from either the current hash table or the old hash table
where the object is stored. In a hash table we do not empty the bucket, we only tag it as deleted.
To tag a removed bucket we can use the member variable m_used in the Car class.
To find the bucket of the object we should use the proper probing policy for the table.
After every deletion we need to check for the proper criteria, and if it is required,
we need to rehash the entire table incrementally into the current table.
The incremental rehashing proceeds with scanning 25% of the table at a time and
transfer any live data found to the new table.
Once we transferred the live nodes in the first 25% of the table,
the second 25% live data will be transferred at the next operation (insertion or removal).
Once all data is transferred to the new table, the old table will be removed,
and its memory will be deallocated.
If the Car object is found and is deleted, the function returns true, otherwise it returns false.
*/

bool CarDB::remove(Car car){

    int index = findCarIndex(car.getModel(), car.getDealer(), m_currentTable,
    m_currentCap, m_currProbing);

    if (index != -1){

        m_currentTable[index]->setUsed(false);
        m_currNumDeleted ++;

        if (m_oldTable == nullptr && deletedRatio() > .8){
        
            int tempSize = m_currentSize;
            prob_t tempProb = m_currProbing;
            int tempNumDeleted = m_currNumDeleted;
            Car** tempTable = m_currentTable;
            int tempCap = m_currentCap;
            int numActualData = m_currentSize - m_currNumDeleted;
            int newCap = findNextPrime(numActualData * 4);
            m_currentTable = new Car*[newCap];
            m_currentCap = newCap;
            m_currentSize = 0;
            m_currNumDeleted = 0;
            m_currProbing = m_newPolicy;

            for (int i = 0; i < m_currentCap; i++){

                m_currentTable[i] = nullptr;

            }

            m_oldTable = tempTable;
            m_oldSize = tempSize;
            m_oldCap = tempCap;
            m_oldProbing = tempProb;
            m_oldNumDeleted = tempNumDeleted;
            m_transferIndex = 0;
            transferDataTable();

        }

        if (m_oldTable != nullptr){

            transferDataTable();

        }
    
        return true;

    }

    index = findCarIndex(car.getModel(), car.getDealer(), m_oldTable,
    m_currentCap, m_currProbing);

    if (index != -1){
        m_oldTable[index]->setUsed(false);
        m_oldNumDeleted ++;

        if(m_oldTable != nullptr){

            transferDataTable();

        }

        return true; 

    }

    if(m_oldTable != nullptr){

        transferDataTable();

    }

    return false; 
}

/*
This function looks for the Car object with the model and the dealer in the database,
if the object is found the function returns it, otherwise the function returns empty object.
*/
const Car CarDB::getCar(string model, int id) const{

    int searchIndex = findCarIndex(model, id, m_currentTable, m_currentCap, m_currProbing);

    if (searchIndex != -1){
        return *m_currentTable[searchIndex];
    }

    searchIndex = findCarIndex(model, id, m_oldTable, m_oldCap, m_oldProbing);

    if (searchIndex != -1){

        return *m_oldTable[searchIndex];

    }

    return EMPTY;
    
}

/*
This function looks for the Car object in the database,
if the object is found the function updates its dealer and returns true,
otherwise the function returns false.
*/

bool CarDB::updateDealer(Car car, int id){

    if  (id < MINID || id > MAXID){

        return false; 

    }

    int searchIndex = findCarIndex(car.getModel(), car.getDealer(), m_currentTable, m_currentCap, m_currProbing);

    if (searchIndex != -1){

        m_currentTable[searchIndex]->setDealer(id);
        return true;

    }

    searchIndex = findCarIndex(car.getModel(), car.getDealer(), m_oldTable, m_oldCap, m_oldProbing);

    if (searchIndex != -1){

        m_oldTable[searchIndex]->setDealer(id);
        return true;

    }

    return false; 
    
}

/*
This function returns the load factor of the current hash table.
The load factor is the ratio of occupied buckets to the table capacity.
An occupied bucket is a bucket which can contain either a live data node
(available to be used) or a deleted node.
*/

float CarDB::lambda() const {

    if (m_currentCap == 0){
        return 0.0;
    }

    return (float)m_currentSize/(float)m_currentCap;
    
}

/*
This function returns the ratio of the deleted buckets to the total number of occupied buckets .
*/

float CarDB::deletedRatio() const {
    
    if (m_currentCap == 0){
        return 0.0;
    }

    return (float)m_currNumDeleted/(float)m_currentSize;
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

int CarDB::getTableIndex(string model, int tableCap, prob_t probeFunct, int iteration) const{

    unsigned int hashNum = m_hash(model);
    long long tableIndex = hashNum % tableCap;

    if (probeFunct == LINEAR){
        tableIndex = tableIndex + iteration;
    }

    if (probeFunct == QUADRATIC){
        tableIndex = tableIndex + ((long long)iteration * iteration);
    }

    if (probeFunct == DOUBLEHASH){
        tableIndex = tableIndex + ((long long)iteration *(11 - (hashNum % 11)));
    }

    return (int)(tableIndex % tableCap);
}

int CarDB::findCarIndex(string model, int dealer, Car ** table, int tableCap, prob_t probeFunct) const{
    
    if (table == nullptr){

        return -1;

    }

    if (tableCap == 0){

        return -1; 

    }

    for (int i = 0; i < tableCap; i++){

        int searchIndex = getTableIndex(model, tableCap, probeFunct, i);
        
        if(table[searchIndex] == nullptr || table[searchIndex]->getModel() == ""){

            return -1;
        }

        else if(table[searchIndex]->getModel() == model && table[searchIndex]->getDealer() == dealer){
            
            if (table[searchIndex]->getUsed()){
                return searchIndex;
            }
    
        }

    }

    return -1;
}

void CarDB::transferDataTable(){

    if (m_oldTable == nullptr){

        return; 
    }

    int transferSize = (m_oldCap / 4);

    if (transferSize < 1){

        transferSize = 1;
    }

    int stopIndex = (m_transferIndex + transferSize);

    if (stopIndex > m_oldCap){

        stopIndex = m_oldCap;
    }

    for (int i = m_transferIndex; i < stopIndex; i++){

        if (m_oldTable[i] != nullptr){

            if (m_oldTable[i]->getModel() != "" && m_oldTable[i]->getUsed()){

                int indexInsert = -1;

                for (int j = 0; j < m_currentCap; j++){

                    int tableIndex = getTableIndex(m_oldTable[i]->getModel(), m_currentCap, m_currProbing, j);
                
                    if (m_currentTable[tableIndex] == nullptr || m_currentTable[tableIndex]->getModel() == "" ){
                      
                        if (indexInsert == -1){

                        indexInsert = tableIndex;

                      }
                      break;
                    }

                    else if(!m_currentTable[tableIndex]->getUsed()){

                        if (indexInsert == -1){

                        indexInsert = tableIndex;

                      }

                    }
                }

                if (indexInsert != -1){
                    
                    if (m_currentTable[indexInsert] == nullptr || m_currentTable[indexInsert]->getModel() == ""){

                        m_currentTable[indexInsert] = new Car(m_oldTable[i]->getModel(),
                        m_oldTable[i]->getQuantity(), m_oldTable[i]->getDealer(), true);

                        m_currentSize ++;

                    }

                    else if(!m_currentTable[indexInsert]->getUsed()){

                        *m_currentTable[indexInsert] = Car(m_oldTable[i]->getModel(),
                        m_oldTable[i]->getQuantity(), m_oldTable[i]->getDealer(), true);

                        m_currNumDeleted --;
                    }
                }
            }

        }

    }

    m_transferIndex = stopIndex;

    if (stopIndex >= m_oldCap){

        for (int i = 0; i < m_oldCap; i++){

            if (m_oldTable[i] != nullptr){

                delete m_oldTable[i];
                m_oldTable[i] = nullptr;
            }

        }

        delete [] m_oldTable;
        m_oldTable = nullptr;
        m_oldCap = 0;
        m_oldSize = 0;
        m_oldNumDeleted = 0;
        m_oldProbing = m_currProbing;
        m_transferIndex = 0;

    }
}
