#include "csr.h"

class Tester{

    public:
    bool testDefaultConstructorOne();
    bool testDefaultConstructorTwo();
    bool testCompresOne();
    bool testCompresTwo();
    bool testCompresThree();
    bool testCompressFour();
    bool testOverloadedEqualityOne();
    bool testOverloadedEqualityTwo();
    bool testOverloadedEqualityThree();
    bool testGetAtOne();
    bool testOverloadedAsignmentOne();
    bool testOverloadedAsignmentTwo();
    bool testGetAtTwo();
    bool testGetAtThree();
    bool testSparseRatioOne();
    bool testSparseRatioTwo();
    bool testSparseRatioThree();
    bool testAvgSparseRatioOne();
    bool testAvgSparseRatioTwo();
    bool testAvgSparseRatioThree();
    private:

};

int main (){
    Tester tester;
    
    cout << "Test if default constructor works (CSR)" << endl;

    tester.testDefaultConstructorOne() ? cout << "Passed " << endl
                                    : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if default constructor works (CSRList)" << endl;

    tester.testDefaultConstructorTwo() ? cout << "Passed " << endl
                                   : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if ocmpress works for a normal case" << endl;

    tester.testCompresOne() ? cout << "Passed " << endl
                                    : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if compress works for a error case" << endl;

    tester.testCompresTwo() ? cout << "Passed " << endl
                                    : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if compress works for another error case" << endl;

    tester.testCompresThree() ? cout << "Passed " << endl
                                    : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if compress works for edge case" << endl;

    tester.testCompressFour() ? cout << "Passed " << endl
                                    : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if Overloaded Equality Operator works for a normal case" << endl;

    tester.testOverloadedEqualityOne() ? cout << "Passed " << endl
                                    : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if Overloaded Equality Operator works for an edge case" << endl;

    tester.testOverloadedEqualityTwo() ? cout << "Passed " << endl
                                    : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if Overloaded Equality Operator works for an edge case" << endl;

    tester.testOverloadedEqualityThree() ? cout << "Passed " << endl
                                    : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if GetAt works for a error case" << endl;

    tester.testGetAtOne() ? cout << "Passed " << endl
                                    : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if Overloaded Asignment works for normal case" << endl;

    tester.testOverloadedAsignmentOne() ? cout << "Passed" << endl
                                                : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if Overloaded Asignment works for edge case" << endl;

    tester.testOverloadedAsignmentTwo() ? cout << "Passed" << endl
                                               : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if getAt (CSRList) works for error case" << endl;

    tester.testGetAtTwo() ? cout << "Passed" << endl
                                               : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if getAt (CSRList) works for a normal case" << endl;

    tester.testGetAtThree() ? cout << "Passed" << endl
                                               : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if sparseRatio (CSR) works for a normal case" << endl;

    tester.testSparseRatioOne() ? cout << "Passed" << endl
                                               : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if sparseRatio (CSR) works for a edge case" << endl;

    tester.testSparseRatioTwo() ? cout << "Passed" << endl
                                               : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if sparseRatio (CSR) works for a edge case" << endl;

    tester.testSparseRatioThree() ? cout << "Passed" << endl
                                               : cout << "Fail" << endl;

    cout << endl;

    cout << "Test if sparseRatio (CSRList) works for a edge case" << endl;

    tester.testAvgSparseRatioOne() ? cout << "Passed" << endl
                                               : cout << "Fail" << endl;

    cout << endl;

    return 0;
}
   
//Tests default constructor for CSR object
bool Tester::testDefaultConstructorOne(){
        CSR object;
    //tests that object is set to empty/default correctly
    bool  result = true;
    result       = result && (object.m_nonzeros == 0);
    result       = result && (object.m_m == 0);
    result       = result && (object.m_n == 0);
    result       = result && (object.m_values == nullptr);
    result       = result && (object.m_col_index == nullptr);
    result       = result && (object.m_row_index == nullptr);
    result       = result && (object.m_next == nullptr);
    return result;
}
//Test default constructor for CSRList object
bool Tester::testDefaultConstructorTwo(){
    CSRList object;
    //checks that CSRList is set to empty/default values correctly
    bool  result = true;
    result       = result && (object.m_size == 0);
    result       = result && (object.m_head == nullptr);
    return result;
}


//tests the compress function for normal case
bool Tester::testCompresOne(){
    //create object with normal numbers/sizes
    CSR object;
    bool result = true;
    int array[] = {10,20,0,0,0,0,0,30,0,40,0,0,0,0,50,60,70,0,0,0,0,0,0,80};
    object.compress(4,6,array,24);
    //variables to store expected values that should be returned from compress
    int nonZeroes = 8;
    int rows = 4;
    int cols = 6;
    int values[] = {10,20,30,40,50,60,70,80};
    int col_index[] = {0,1,1,3,2,3,4,5};
    int row_index[] ={0,2,4,7,8};
    //check that each member variable of object is equal to expected variables
    result = result && (object.m_nonzeros == nonZeroes);
    result = result && (object.m_m == rows);
    result = result && (object.m_n == cols);
    
    for (int i = 0; i < nonZeroes; i ++){
        if (object.m_values[i] != values[i]){
            result = false; 
        }
    }

    for (int i = 0; i < nonZeroes; i ++){
        if (object.m_col_index[i] != col_index[i]){
            result = false; 
        }
    }

    for (int i = 0; i <= rows; i ++){
        if (object.m_row_index[i] != row_index[i]){
            result = false; 
        }
    }

    return result;
}
//test compress for an edge case, having less data then the actuall size of matrix
bool Tester::testCompresTwo(){
    //create csr object but pass in a smaller array then the actual full size of matrix
    CSR object;
    bool result = true;
    int array[] = {10, 0, 5, 0, 0, 7, 0, 0, 9, 0};
    object.compress(4,6,array,10);
    //variables to store expected values that compress should return
    int nonZeroes = 4;
    int rows = 4;
    int cols = 6;
    int values[] = {10,5,7,9};
    int col_index[] = {0,2,5,2};
    int row_index[] ={0,3,4,4,4};
    //check  that the member variables of the csr object is equal to the expected
    result = result && (object.m_nonzeros == nonZeroes);
    result = result && (object.m_m == rows);
    result = result && (object.m_n == cols);
    
    for (int i = 0; i < nonZeroes; i ++){
        if (object.m_values[i] != values[i]){
            result = false; 
        }
    }

    for (int i = 0; i < nonZeroes; i ++){
        if (object.m_col_index[i] != col_index[i]){
            result = false; 
        }
    }

    for (int i = 0; i <= rows; i ++){
        if (object.m_row_index[i] != row_index[i]){
            result = false; 
        }
    }

    return result;

}
//tests compress for error case
bool Tester::testCompresThree(){
    //creates 0x0 matrix which should trigger the compress function to leave the object empty 
    CSR object;
    bool result = true;
    int array[] = {10, 0, 5, 0, 0, 7, 0, 0, 9, 0};
    object.compress(0,0,array,10);
    //expected variables used for testing
    int nonZeroes = 0;
    int rows = 0;
    int cols = 0;

    result = result && (object.m_nonzeros == nonZeroes);
    result = result && (object.m_m == rows);
    result = result && (object.m_n == cols);
    result = result && (object.m_values == nullptr);
    result = result && (object.m_col_index == nullptr);
    result = result && (object.m_row_index == nullptr);
    
    return result;

}
//tests the compress function for edge case
bool Tester::testCompressFour(){
    //creates object where amount of data is greater then the matrix size
    CSR object;
    bool result = true;
    int array[] = {10, 0, 5, 0, 0, 7, 0, 0, 9, 0};
    object.compress(2,2,array,10);
    //variables that store epxpect results for checking 
    int nonZeroes = 2;
    int rows = 2;
    int cols = 2;
    int values[] = {10,5};
    int col_index[] = {0,0};
    int row_index[] ={0,1,2};
    //checks that member variables are equalt to the expceted values
    result = result && (object.m_nonzeros == nonZeroes);
    result = result && (object.m_m == rows);
    result = result && (object.m_n == cols);
    
    for (int i = 0; i < nonZeroes; i ++){
        if (object.m_values[i] != values[i]){
            result = false; 
        }
    }

    for (int i = 0; i < nonZeroes; i ++){
        if (object.m_col_index[i] != col_index[i]){
            result = false; 
        }
    }

    for (int i = 0; i <= rows; i ++){
        if (object.m_row_index[i] != row_index[i]){
            result = false; 
        }
    }

    return result;

}
//tester that check if Overloaded Equality operator works for a normal case 
bool Tester::testOverloadedEqualityOne(){
    //creates two CSR objects that contain same varibales
    CSR object1;
    CSR object2;
    int array1[] = {10,20,0,0,0,0,0,30,0,40,0,0,0,0,50,60,70,0,0,0,0,0,0,80};
    object1.compress(4,6,array1,24);
    object2.compress(4,6,array1,24);


    bool result = true; 
    //objects should have same member variable ssince they were compressed with same data
    result = result && (object1.m_nonzeros == object2.m_nonzeros);
    result = result && (object1.m_m == object2.m_m);
    result = result && (object1.m_n == object2.m_n);

    for(int i = 0; i < object1.m_nonzeros; i++){
        if (object1.m_values[i] != object2.m_values[i]){
            result = false;
        }
    }

    for(int i = 0; i < object1.m_nonzeros; i++){
        if (object1.m_col_index[i] != object2.m_col_index[i]){
            result = false;
        }
    }

    for(int i = 0; i <= object1.m_m; i++){
        if (object1.m_row_index[i] != object2.m_row_index[i]){
            result = false;
        }
    }
    //also verify that eqaulity operator returns same results
    result = result && (object1 == object2);

    return result;
}
//tests overloaded Equality operator for edge case
bool Tester::testOverloadedEqualityTwo(){
    //create two empty csr objects and check if they are equal
    CSR object1;
    CSR object2;

    bool result = true;
    
    result = result && (object1.m_nonzeros == object2.m_nonzeros);
    result = result && (object1.m_m == object2.m_m);
    result = result && (object1.m_n == object2.m_n);
    result = result && (object1.m_values == object2.m_values);
    result = result && (object1.m_col_index == object2.m_col_index);
    result = result && (object1.m_row_index == object2.m_row_index);
    
    result = result && (object1 == object2);

    return result;
    
}
//tests overloadedEquality with edge case, both matrixes filled with zeros only
bool Tester::testOverloadedEqualityThree(){

    int arraySize = 0;
    int array1[1] = {};   // no data
    CSR object1;
    object1.compress(4, 3, array1, arraySize); 
    CSR object2;
    object2.compress(4, 3, array1, arraySize);

    bool result = true;
    
    result = result && (object1.m_nonzeros == object2.m_nonzeros);
    result = result && (object1.m_m == object2.m_m);
    result = result && (object1.m_n == object2.m_n);
    result = result && (object1.m_values == object2.m_values);
    result = result && (object1.m_col_index == object2.m_col_index);

    for(int i = 0; i <= object1.m_m; i++){
        if (object1.m_row_index[i] != object2.m_row_index[i]){
            result = false;
        }
    }
    
    result = result && (object1 == object2);

    return result;
    
}

//tests getAt function for a edge case 
bool Tester::testGetAtOne(){
    //creates object and compresses it with normal values
    CSR test;
    bool result = true;
    int array1[] = {10,20,0,0,0,0,0,30,0,40,0,0,0,0,50,60,70,0,0,0,0,0,0,80};
    test.compress(4,6,array1,24);
    //trys to acces a value uses a column that is not in range
    try {
        test.getAt(3,6);
        //if it doesn't throw the error then the result should become false
        result = false;
    }
    catch (exception &e){};
    //trys to access a value using a row that is not in range
    try {
        test.getAt(4,2);
        //if it doesn't throw the error then the result should become false
        result = false;
    }
    catch (exception &e){};

    return result;

}
//tests the overloaded asignment operator for a normal case
bool Tester::testOverloadedAsignmentOne(){
    bool result = true;
    //create to lists each with different amount of objects stored inside
    CSRList list1;
    int array1[] = {2,0,6,0};
    CSR object1;
    object1.compress(2,2,array1,4);
    list1.insertAtHead(object1);
    int array2[] = {4,2,0,0};
    CSR object2;
    object2.compress(2,2,array2,4);
    list1.insertAtHead(object2);

    CSRList list2;
    int array3[] = {3,0,5,0};
    CSR object3;
    object3.compress(2,2,array3,4);
    list2.insertAtHead(object3);

    //list 2 equal to what list1 is
    list2 = list1;
    
    //check that they both have same size now
    result = result && (list2.m_size == list1.m_size);
    //check that deep copy was made of the head, adress should not be the same
    result = result && (list2.m_head != list1.m_head);
    //creates dummy nodes to help with iteration
    CSR * csr1 = list1.m_head;
    CSR * csr2 = list2.m_head;
    //iterating through the lists to check for equality manually
    while (csr1 != nullptr && csr2 != nullptr){
        result = result && (csr1->m_nonzeros == csr2->m_nonzeros);
        result = result && (csr1->m_m == csr2->m_m);
        result = result && (csr1->m_n == csr2->m_n);

        for (int i = 0; i < csr1->m_nonzeros; i ++){
            result = result && (csr1->m_values[i] == csr2->m_values[i]);
            result = result && (csr1->m_col_index[i] == csr2->m_col_index[i]);
        }

        for (int i = 0; i <= csr1->m_m; i ++){
            result = result && (csr1->m_row_index[i] == csr2->m_row_index[i]);
        }

        csr1 = csr1->m_next;
        csr2 = csr2->m_next;
    }
    //check that lists end at same node/object
    result = result && (csr1 == nullptr && csr2 == nullptr);

    return result; 
}
//tests overloaded Asignment operator for edge case, set a empty list equal to filled list
bool Tester::testOverloadedAsignmentTwo(){
    bool result = true;
    //create filled list
    CSRList list1;
    int array1[] = {2,0,6,0};
    CSR object1;
    object1.compress(2,2,array1,4);
    list1.insertAtHead(object1);
    int array2[] = {4,2,0,0};
    CSR object2;
    object2.compress(2,2,array2,4);
    list1.insertAtHead(object2);
    int array3[] = {7,9,3,0};
    CSR object3;
    object3.compress(2,2,array3,4);
    list1.insertAtHead(object3);

    //create empty list
    CSRList list2;
  

    list2 = list1;
    //check that empty list is now equal to what filled list has
    result = result && (list2.m_size == list1.m_size);
    //make sure deep copy and not shallow copy
    result = result && (list2.m_head != list1.m_head);
    
    CSR * csr1 = list1.m_head;
    CSR * csr2 = list2.m_head;

    while (csr1 != nullptr && csr2 != nullptr){
        result = result && (csr1->m_nonzeros == csr2->m_nonzeros);
        result = result && (csr1->m_m == csr2->m_m);
        result = result && (csr1->m_n == csr2->m_n);

        for (int i = 0; i < csr1->m_nonzeros; i ++){
            result = result && (csr1->m_values[i] == csr2->m_values[i]);
            result = result && (csr1->m_col_index[i] == csr2->m_col_index[i]);
        }

        for (int i = 0; i <= csr1->m_m; i ++){
            result = result && (csr1->m_row_index[i] == csr2->m_row_index[i]);
        }

        csr1 = csr1->m_next;
        csr2 = csr2->m_next;
    }
    //check both lists end at the same place
    result = result && (csr1 == nullptr && csr2 == nullptr);

    return result; 
    
}
//tests for the csrlist getAt() works for an error case correctly, list is empty
bool Tester::testGetAtTwo(){
    bool result = true;
    //create empty list

    CSRList list1;

    try{
        //should throw an error, since there is no objects in the list so can't use getAt
        list1.getAt(0,1,1);
        result = false;
    }
    catch (exception &e){};

    
    return result; 
}
//test for the csrList getAt() works for a normal case
bool Tester::testGetAtThree(){
    bool result = true;
    //create filled list
    CSRList list1;
    int array1[] = {2,0,6,0};
    CSR object1;
    object1.compress(2,2,array1,4);
    list1.insertAtHead(object1);
    int array2[] = {4,2,0,0};
    CSR object2;
    object2.compress(2,2,array2,4);
    list1.insertAtHead(object2);
    int array3[] = {7,9,3,0};
    CSR object3;
    object3.compress(2,2,array3,4);
    list1.insertAtHead(object3);
    //get value in object1 at row 1, column 0
    int value = list1.getAt(2,1,0);
    //expected value is 6
    int actualValue = 6;
    //both values should be equal otherwise getAt is not working right
    result = result && (value == actualValue);

    return result; 
    
}
//tester to check if Sparse Ratio for CSR object works for normal case
bool Tester::testSparseRatioOne(){
    bool result = true;

    int arrSize = 3;
    int row = 4;
    int col = 4;
    int nonzeroes = 3;
    int total = 16;
    int arr[3] = {1, 2, 3};
    CSR object;
    object.compress(row, col, arr, arrSize);

    int zeros = (total - nonzeroes);
    double ratio = ((double)zeros/total);
    int answer = (int)(ratio * 100);

    result = result && (answer == object.sparseRatio());

    return result;
}
//tester to check if sparse ratio for CSRList object works for edge case, empty object
bool Tester::testSparseRatioTwo(){

    bool result = true;

    CSR object;
    //ratio should be 0 since object is empty
    result = result && (object.sparseRatio() == 0);

    return result;
}
//tester to check if sparse ratio for CSRList object works for edge case, matrix with all 0's
bool Tester::testSparseRatioThree(){

    bool result = true;
    int row = 4;
    int col = 4;
    int array1[1] = {};
    int arraySize = 0;
    CSR object;
    object.compress(row, col, array1, arraySize);
    //should be 100 because object only has 0's, no nonzero values
    result = result && (object.sparseRatio() == 100);

    return result;
}

bool Tester::testAvgSparseRatioOne(){

    bool result = true;

    // Zero matrix
    int array1Size = 0;
    int array1[1] = {};
    CSR object1;
    object1.compress(3, 3, array1, array1Size);   // sparseRatio = 100

    // Partial matrix
    int array2Size = 4;
    int array2[] = {1, 2, 3, 4};
    CSR object2;
    object2.compress(3, 3, array2, array2Size);   // sparseRatio = 55

    // Dense matrix
    int array3Size= 4;
    int array3[] = {5, 6, 7, 8};
    CSR object3;
    object3.compress(2, 2, array3, array3Size);   // sparseRatio = 0

    CSRList list;
  
    list.insertAtHead(object1);
    list.insertAtHead(object2);
    list.insertAtHead(object3);

    int expected = 51;
    //should be 51
    result = result && (expected == list.averageSparseRatio());
    return result;
}


