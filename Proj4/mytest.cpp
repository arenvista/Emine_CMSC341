// CMSC 341 - Fall 2026 - Project 4
#include "dealer.h"
#include <random>
#include <vector>
enum RANDOM {UNIFORMINT, UNIFORMREAL, NORMAL};
class Random {
public:
    Random(int min, int max, RANDOM type=UNIFORMINT, int mean=50, int stdev=20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL){
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = std::mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor 
            m_normdist = std::normal_distribution<>(mean,stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_unidist = std::uniform_int_distribution<>(min,max);
        }
        else{ //the case of UNIFORMREAL to generate real numbers
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_uniReal = std::uniform_real_distribution<double>((double)min,(double)max);
        }
    }
    void setSeed(int seedNum){
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = std::mt19937(seedNum);
    }

    int getRandNum(){
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if(m_type == NORMAL){
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while(result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT){
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum(){
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = std::floor(result*100.0)/100.0;
        return result;
    }
    
    private:
    int m_min;
    int m_max;
    RANDOM m_type;
    std::random_device m_device;
    std::mt19937 m_generator;
    std::normal_distribution<> m_normdist;//normal distribution
    std::uniform_int_distribution<> m_unidist;//integer uniform distribution
    std::uniform_real_distribution<double> m_uniReal;//real uniform distribution

};
class Tester{
    public:
        bool testInsert(); //done
        bool testInsertCollision(); //done
        bool testGetCarError(); //done
        bool testGetCarEdgeOne(); //done
        bool testGetCarEdgeTwo(); //done
        bool testRemoveCollisionOne(); //do
        bool testRemoveCollisionTwo(); //do
        bool testRehashAfterInserts(); //do
        bool testRehashAfterInsertsCompletion(); //do
        bool testRehashAfterRemovals(); //do
        bool testRehashAfterRemovalsCompletion(); //do

    private:
        void insertNonColliding(int size, int tableCap, Car carArr[]);
        bool indexExists(int index,int used, int usedArr[]);
        bool insertCars(Car carArr[], CarDB &cardb, int size);
        void insertColliding(int size, int tableCap, Car carArr[]);
        bool findAllCars(int size, CarDB &cardb, Car carArr[]);
};

unsigned int hashCode(const string str);

string carModels[5] = {"challenger", "stratos", "gt500", "miura", "x101"};
string dealers[5] = {"super car", "mega car", "car world", "car joint", "shack of cars"};


int main(){
    
    Tester test;

    cout << endl;

    cout << "Testing normal case for non-colliding insertion: ";

    test.testInsert() ? cout << "Passed" : cout << "Failed";

    cout << endl;

    
    cout << "Testing edge case for insertion with half of the keys colliding: ";

    test.testInsertCollision() ? cout << "Passed" : cout << "Failed";

    cout << endl;

    cout << "Testing getCar() with a Car that does not exist in the database: ";

    test.testGetCarError() ? cout << "Passed" : cout << "Failed";

    cout << endl;

    cout << "Testing getCar()  with several non-colliding keys: ";

    test.testGetCarEdgeOne() ? cout << "Passed" : cout << "Failed";

    cout << endl;

    cout << "Testing getCar()  with several colliding keys: ";

    test.testGetCarEdgeTwo() ? cout << "Passed" : cout << "Failed";

    cout << endl;

    cout << endl;
   
    return 0;
}

unsigned int hashCode(const string str) {
   unsigned int val = 0 ;
   const unsigned int thirtyThree = 33 ;  // magic number from textbook
   for ( int i = 0 ; i < str.length(); i++)
      val = val * thirtyThree + str[i] ;
   return val ;
}

void Tester::insertNonColliding(int size, int tableCap, Car carArr[]){

    int takenIndex[101];
    int used = 0;
    string model = "CarA";
    Random RndID(MINID,MAXID);
    Random RndQuant(MINQUANTITY, MAXQUANTITY);

    while (used < size){

        int index = hashCode(model) % tableCap;

        if (!indexExists(index, used, takenIndex)){

            carArr[used] = Car(model, RndQuant.getRandNum(), RndID.getRandNum(), true);
            takenIndex[used] = index;
            used ++;

        }
        model += "A";

    }

}

bool Tester::indexExists(int index,int used, int usedArr[]){

    for (int i = 0; i < used; i++){
        if (usedArr[i] == index){

            return true; 

        }
    }
    return false;
}

bool Tester::insertCars(Car carArr[], CarDB &cardb, int size){
    
    for (int i = 0; i < size; i++){

        if (cardb.insert(carArr[i]) != true){

            return false; 

        }
    }

    return true; 
}

void Tester::insertColliding(int size, int tableCap, Car carArr[]){

    Random RndQuant(MINQUANTITY, MAXQUANTITY);
    string model = "Car";

    for (int i = 0; i < size; i++){

        carArr[i] = Car(model, RndQuant.getRandNum(), MINID + i, true);

    }

}

bool Tester::findAllCars(int size, CarDB &cardb, Car carArr[]){

    for (int i = 0; i < (size); i++){

        Car foundCar = cardb.getCar(carArr[i].m_model, carArr[i].m_dealer);

        if (!(foundCar == carArr[i])){
            return false; 
        }
    }

    return true; 

}

/*
Test the insertion operation in the hash table
with a descent number of data points, e.g. 50 nodes.
*/
bool Tester::testInsert(){

    CarDB cardb(MINPRIME, hashCode, LINEAR);
    Car carArr[50];
    insertNonColliding(50, MINPRIME, carArr);

    if (insertCars(carArr, cardb, 50) != true){

        return false; 

    }

    if (cardb.m_currentSize != 50 || cardb.m_oldTable != nullptr || cardb.m_currNumDeleted != 0){

        return false; 

    }

    for (int i = 0; i < 50; i++){

        int index = (hashCode(carArr[i].m_model) % cardb.m_currentCap);

        if (cardb.m_currentTable[index] == nullptr){

            return false; 

        }

        if (!(*cardb.m_currentTable[index] == carArr[i]) || cardb.m_currentTable[index]->m_used == false){

            return false; 
        }
    }

    return true; 

}

/*
Test the insertion operation in the hash table with a descent number of data points
with half of them using colliding keys, e.g. 50 nodes.
*/

bool Tester::testInsertCollision(){
    int size = 50;
    CarDB cardb(MINPRIME, hashCode, LINEAR);
    Car carArrNonCollide[25];
    Car carArr[50];
    insertColliding(25, MINPRIME, carArr);
    insertNonColliding(25, MINPRIME, carArrNonCollide);

    for (int i = 25; i < size; i++){
        carArr[i] = carArrNonCollide[i-25];
    }

    if (insertCars(carArr, cardb, 50) != true){

        return false;

    }


    if (cardb.m_currentSize != 50 || cardb.m_oldTable != nullptr){

        return false; 

    }

    if (findAllCars(size, cardb, carArr) != true){

        return false; 

    }

    return true; 

}

/*
Test the find operation (getCar(...) function) for an error case,
the Car object does not exist in the database.
*/

bool Tester::testGetCarError(){

    int size = 50; 
    CarDB cardb(MINPRIME, hashCode, LINEAR);
    Car carArr[50];
    insertNonColliding(50, MINPRIME, carArr);

    if (insertCars(carArr, cardb, size) != true){

        return false; 

    }

    string dummyModel = "fakeCar";
    int dummyDealer = MAXID; 

    if (!(cardb.getCar(dummyModel, dummyDealer) == EMPTY)){
        return false; 
    }

    if (cardb.m_currentSize != 50){
        return false; 
    }

    return true;
}

/*
Test the find operation (getCar(...) function) with several non-colliding keys
*/

bool Tester::testGetCarEdgeOne(){

    int size = 50; 
    CarDB cardb(MINPRIME, hashCode, LINEAR);
    Car carArr[50];
    insertNonColliding(50, MINPRIME, carArr);

    if (insertCars(carArr, cardb, size) != true){

        return false; 

    }

    for (int i = 0; i < 10; i++){

        if (!(cardb.getCar(carArr[i].m_model, carArr[i].m_dealer) == carArr[i])){
            return false; 
        }

    }

    if (findAllCars(size, cardb, carArr) != true){

        return false; 

    }

    if (cardb.m_currentSize != 50){

        return false; 

    }

    return true;
}

/*

Test the find operation (getCar(...) function) with several colliding keys
without triggering a rehash. This also tests whether the insertion works correctly
with colliding data

*/

bool Tester::testGetCarEdgeTwo(){
    int size = 50;
    CarDB cardb(MINPRIME, hashCode, LINEAR);
    Car carArrNonCollide[25];
    Car carArr[50];
    insertColliding(25, MINPRIME, carArr);
    insertNonColliding(25, MINPRIME, carArrNonCollide);

    for (int i = 25; i < size; i++){
        carArr[i] = carArrNonCollide[i-25];
    }

    if (insertCars(carArr, cardb, 50) != true){

        return false;

    }


    if (cardb.m_currentSize != 50){

        return false; 

    }

    if (cardb.m_oldTable != nullptr){
        return false; 
    }

    for (int i = 0; i < 10; i++){

        if (!(cardb.getCar(carArr[i].m_model, carArr[i].m_dealer) == carArr[i])){

            return false; 

        }
    }

    if (findAllCars(size, cardb, carArr) != true){

        return false; 

    }

    if (cardb.m_oldTable != nullptr){
        return false; 
    }

    return true;
}
    
/*
Test the remove operation with a few non-colliding keys.
*/

bool Tester::testRemoveCollisionOne(){
    return true;
}

bool Tester::testRemoveCollisionTwo(){
    return true;
}

bool Tester::testRehashAfterInserts(){
    return true;
}

bool Tester::testRehashAfterInsertsCompletion(){
    return true;
}

bool Tester::testRehashAfterRemovals(){
    return true;
}

bool Tester::testRehashAfterRemovalsCompletion(){
    return true;
}
