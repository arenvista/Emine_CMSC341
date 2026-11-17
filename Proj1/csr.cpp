// CMSC 341 - Fall 2026 - Project 1
#include "csr.h"
///////////////CSR Class Implementation///////////////
CSR::CSR(){
    m_values = nullptr; //array to store non-zero values
    m_col_index = nullptr; //array to store column indices
    m_row_index = nullptr; //array to store row indices 
    m_nonzeros = 0; //number of non-zero values
    m_m = 0; //number of rows
    m_n = 0; //number of columns
    m_next = nullptr; //pointer to the next CSR object in linked list
    
}
CSR::~CSR(){
    //calling the clear function because it does everything destructor needs
    clear();
    
}
CSR::CSR(const CSR & rhs){
    //setting member variables to what the rhs stores 
    m_nonzeros = rhs.m_nonzeros;
    m_m = rhs.m_m;
    m_n = rhs.m_n;
    m_next = nullptr;

    //checks if rhs is empty, if so sets this object to be empty
    if (rhs.empty()){
        m_values = nullptr;
        m_col_index = nullptr;
        m_row_index = nullptr;
        return;
    }

    //check if object is only filled with zeros
    if (rhs.m_nonzeros == 0){
        m_values = nullptr;
        m_col_index = nullptr;
        m_row_index = new int[m_m + 1];
        //iterating based on number of rows to make sure rows array has same values as rhs
        for (int i = 0; i <= m_m; i++){
        m_row_index[i] = rhs.m_row_index[i];
        }
        return;

    }

    //allocating memory for arrays
    m_values = new int[m_nonzeros];
    m_col_index = new int[m_nonzeros];
    m_row_index = new int[m_m + 1];
    //iterating based on number of nonzero numbers to set arrays equal to rhs arrays
    for (int i = 0; i < m_nonzeros; i++){
        m_values[i] = rhs.m_values[i];
        m_col_index[i] = rhs.m_col_index[i];
    }
    //iterating based on number of rows to make sure rows array has same values as rhs
    for (int i = 0; i <= m_m; i++){
        m_row_index[i] = rhs.m_row_index[i];
    }

    return;
}
void CSR::clear(){
    //calling delete on dynamically allocated arrays to avoid leaks
    delete[] m_values;
    delete[] m_col_index;
    delete[] m_row_index;
    //setting those array to null for an empty object
    m_values = nullptr;
    m_col_index = nullptr;
    m_row_index = nullptr;
    //setting other member variables to 0 since object is empty
    m_nonzeros = 0;
    m_m = 0;
    m_n = 0;

}
bool CSR::empty() const{
    //if object's variables are all default then object is considered empty
    if (m_row_index == nullptr && m_col_index == nullptr && m_values == nullptr 
    && m_m == 0 && m_n == 0 && m_nonzeros == 0){
        return true;
    }
    //otherwise it is not empty
    return false;
}
void CSR::compress(int m, int n, int array[], int arraySize){
    /*Since the function can be re-called on the same object 
    the function needs to re-create new memory for the new sparse matrix
    that is passed to the function*/

    clear();

    //If a 0X0 matrix then create an empty object
    if (m == 0 || n == 0){
        return;
    }

    //if not data is passed set the dimensions and leave the rest as 0/null
    if (arraySize == 0){
        m_m = m;
        m_n = n;
        m_row_index = new int[m + 1];
        for (int i = 0; i <= m_m; i++){
            m_row_index[i] = 0;
        }
        return;
    }

    //find total amount of values matrix can store
    int total = (m*n);

    /*find the minimum amount to itterate
    if arraySize is smaller then only iterate up to the end of that array
    but if there is too much data then iterate up to the matix size*/
    int min = (arraySize < total) ? arraySize : total;

    //iterate through array up to the min determined above
    for (int i = 0; i < min; i++){
        if (array[i] != 0){
            //if a value is nonzero increase the counter
            m_nonzeros += 1;
        }
    }
    /*after detmining the amount of non zero values use that number to allocate
    memory for both m_values and m_col_index
    as for m_row_index you need to allocate it with the number of rows + 1*/
    m_values = new int[m_nonzeros];
    m_col_index = new int[m_nonzeros];
    m_row_index = new int[m + 1];
    m_m = m;
    m_n = n;

    
    int nonZeroCount = 0; //another nonzero count for updating m_row_index
    int currRow = 0; //counter for the current row to update m_row_index
    //first index of m_row_index should always be set = to 0
    m_row_index[0] = 0;
    //increment currRow since we intialized the first index
    currRow ++ ;

    //iterate using the min determined before
    for (int i = 0; i < min; i++){
        /*determine what column we are in by using the index mod number of columns
        this is helpful because it gives us the remainder which is current column*/
        int columnIndex = i % n;
        //checks for non zero values
        if (array[i] != 0){
            //updates member variables corespondingly
            m_values[nonZeroCount] = array[i];
            m_col_index[nonZeroCount] = columnIndex;
            //increases the nonzero count to update m_row_index
            nonZeroCount ++;
        }
        //check to see if end of the row has been reached
        if (columnIndex == n - 1 ){
            //if so then update the m_row_index with the nonzero count
                m_row_index[currRow] = nonZeroCount;
                currRow ++;
        }
    }
    //ensure that m_row_index reaches end of last row
    while (currRow < m_m + 1){

        m_row_index[currRow] = nonZeroCount;
        currRow ++;
    }
}


int CSR::getAt(int row, int  col) const{
    //if object is empty throw error
    if (this->empty()){
        throw std::runtime_error("Matrix not iniatlized correctly");
    }
    //if the row index is not valid throw an error
    if( row >= m_m || row < 0){
        throw std::runtime_error("Row index is not in range");
    }
    //if the col index is not valid throw an error
    if( col >= m_n || col < 0){
        throw std::runtime_error("Col index is not in range");
    }
    //find the # of nonzeroes in the begining of the row and at the end
    int row_start = m_row_index[row];
    int row_end   = m_row_index[row + 1];
    /*use that number to iterate through column array and check whcih is 
    equal to passed in column number*/
    for (int i = row_start; i < row_end; i++){
        if(m_col_index[i] == col){
            return m_values[i];
        }
    }
    /*if the column index is not stored in the array that means its a zero
    so return 0 instead of continueting to look since it's not nonzero value */
    return 0;
    
} 

bool CSR::operator==(const CSR & rhs) const{
    /* checks if any of int variables are not equal first 
     this is an easy check since there is not iterating 
    so i did it seperatly first */
    //checks if objects are both empty and returns true
    if (this->empty() && rhs.empty()){
        return true;
    }

    if (m_n != rhs.m_n || m_m != rhs.m_m || m_nonzeros != rhs.m_nonzeros){
        return false; 
    }

    /*useing number of nonzeroes, since both are equal if they passed first check
    itterate through both col array and values array and check for equalty of
    stored values
    */
    for (int i = 0; i < m_nonzeros; i++){
        if (m_col_index[i] != rhs.m_col_index[i]){
            return false;
        }

        if (m_values[i] != rhs.m_values[i]){
            return false;
        }
    }
    /*iterating through the row array like the previous two arrays
    to check for equality*/
    for (int i = 0; i <= m_m; i++){
        if (m_row_index[i] != rhs.m_row_index[i]){
            return false; 
        }
    }
    return true;
}
int CSR::sparseRatio(){
    //check if object is empty before preforming calculations 
    if (this->empty()){
        //no nonzero values so return 100
        return 0;
    }

    //checks if the matrix has no nonzero values if so ratio is 100 %
    if (m_nonzeros == 0){
        return 100;
    }

    //find total of values matrix can store
    int numTotal = (m_m * m_n);
    //cout << numTotal << endl; 
    //find number of zeros in matrix
    int numZeros = (numTotal - m_nonzeros);
    //cout << numZeros << endl;
    //dvide number of zeroes by total of numbers to find ratio and convert to double
    double sparseRatio = ((double)numZeros/numTotal);
    //cout << sparseRatio << endl;
    //then multiple by 100 to get percent and store as an int
    int finalRatio = (int)(sparseRatio * 100);
    //cout << finalRatio << endl;
    return finalRatio;
}
void CSR::dump(){
    cout << endl;
    if (!empty()){
        for (int i=0;i<m_nonzeros;i++)
            cout << m_values[i] << " ";
        cout << endl;
        for (int i=0;i<m_nonzeros;i++)
            cout << m_col_index[i] << " ";
        cout << endl;
        for (int i=0;i<m_m+1;i++)
            cout << m_row_index[i] << " ";
    }
    else
        cout << "The object is empty!";
    cout << endl;
}

//////////////CSRList Class Implementation///////////////
CSRList::CSRList(){
    //creates empty object
    m_head = nullptr;
    m_size = 0;
}
CSRList::CSRList(const CSRList & rhs){
    //checks if the rhs is empty, then also sets this as empty
    if (rhs.m_head == nullptr){
        m_head = nullptr;
        m_size = 0;
        return;
    }
    //if not empty then set both member variables
    m_head = new CSR(*rhs.m_head);
    m_size = rhs.m_size;
    //use dummy nodes to iterate through and create list
    CSR* curNew = m_head;
    CSR* curRhs = rhs.m_head->m_next;
    //iterate untill the you reach end of the rhs list 
    while (curRhs != nullptr){
        //make deep copy of each rhs node
        curNew->m_next = new CSR(*curRhs);
        //move on to the next node of both lists
        curNew = curNew->m_next;
        curRhs = curRhs->m_next;
    }

}
CSRList::~CSRList(){
    //caling clear since it handle everything destructor needs to do
    clear();
}
bool CSRList::empty() const{
    //if the head doesn't store anything list is empty
    if (m_head == nullptr){
        return true;
    }
    return false; 
}
void CSRList::insertAtHead(const CSR & matrix){
    //create a new node to store matrix that is passed in
    CSR* newCSR = new CSR(matrix);
    //check if tlist is already empty, then add the node
    if (m_head == nullptr){
        m_head = newCSR;
        //increase the size 
        m_size++;
        return; 
    }
    //if list is not empty store the m_head as value of it's m_next
    newCSR->m_next = m_head;
    //no set m_head equal to new node
    m_head = newCSR;
    //increase the size of the list
    m_size ++;
}
void CSRList::clear(){
    //dummy nodes to help with iterating through the list
    CSR* temp = m_head;
    CSR* next;
    //continue to iterate untill you reach the end of the list
    while( temp != nullptr){
            next = temp->m_next;
            delete temp;
            temp = next;
    }
    //set member variables back to default values
    m_head = nullptr;
    m_size = 0;
    
}

int CSRList::getAt(int CSRIndex, int row, int col) const{
    //node to iterate through the list
    CSR* current = m_head;
    //variable to store the number found in the matrix 
    int numResult;
   //checks if list is empty, then throws error since you can't get a value
    if(m_head == nullptr){
        //cout << CSRIndex << endl;
        //cout << m_size << endl;
        throw std::runtime_error("List is empty");
    }

    //IS CSRLIST 0 INDEXED?!?!
    //checks if the index of the CSR is in range of the size of the list
    if(CSRIndex >= m_size || CSRIndex < 0){
        //cout << CSRIndex << endl;
        //cout << m_size << endl;
        throw std::runtime_error("Object is not in the list!");
    }
    //iterates through the list up to the passed in index number
    for (int i = 0; i < CSRIndex; i++){
        current = current->m_next;
        //the current object is empty throw an error
        if (current == nullptr){
            throw std::runtime_error("object is empty");
        }
    }
    //once you get to correct object in list based on the CSRIndex find the value
    numResult = current->getAt(row, col);
    return numResult;
}

bool CSRList::operator== (const CSRList & rhs) const{

    //checks if they are the same size 
    if (m_size != rhs.m_size){
        return false;
    }
    //create dummy nodes to help with iterating through both lists
    CSR* curRhs = rhs.m_head;
    CSR* curNew = m_head;
    //keep iterating untill list is empty
    while ( curNew != nullptr && curRhs != nullptr){
        //if one of the objects is not = to other then return false
        if (!(*curNew == *curRhs)){
            return false;
        }
        //keep iterating through both lists
        curNew = curNew->m_next;
        curRhs = curRhs->m_next;
    }

    if( curNew != nullptr || curRhs != nullptr){
        return false;
    }

    return true;
}
const CSRList& CSRList::operator=(const CSRList & rhs){
    //checks for self asignment
    if (this == &rhs){
        return *this;
    }
    //only clears list if it's not empty to not have seg fault
    if ( this->m_head != nullptr){
        clear();
    }
    //set size of this list to size of passed in list
    m_size = rhs.m_size;
    //if rhs list is empty then make this list also empty
    if (rhs.m_head == nullptr){
        m_head = nullptr;
        return *this;
    }
    //set this's m_head to rhs m_head
    m_head = new CSR(*rhs.m_head);
    //dummy nodes to help with iterating through list
    CSR* curRhs = rhs.m_head->m_next;
    CSR* curNew = m_head;
    //iterate untill you reach end of the rhs list
    while (curRhs != nullptr){
        curNew->m_next = new CSR(*curRhs);
        curRhs = curRhs->m_next;
        curNew = curNew->m_next;
    }

    return *this;
}

int CSRList::averageSparseRatio(){
    //dummy node to help with iterating through the list
    CSR* curCsr = m_head;
    //checks if the list is empty, if so returns 0 since not ratio
    if (curCsr == nullptr){
        return 0;
    }
    //ints to store numbers to help computations
    int totalRatio = 0;
    int count = 0;
    //iterate through the list untill you reach the end
    while( curCsr != nullptr){
        //add up all the ratios
        totalRatio += curCsr->sparseRatio();
        //count how many objects in list
        count ++;
        //go to next object in list
        curCsr = curCsr->m_next;
    }
    //divde by total added up ratios of all objects by how many objects there are
    double avgRatio = ((double)totalRatio / count);
    //conver to int since its a percentage
    int finalRatio = (int)(avgRatio);
    return finalRatio; 

}
void CSRList::dump(){
    if (!empty()){
        CSR* temp = m_head;
        while (temp != nullptr){
            temp->dump();
            temp = temp->m_next;
        }
    }
    else
        cout << "Error: List is empty!" << endl;
}