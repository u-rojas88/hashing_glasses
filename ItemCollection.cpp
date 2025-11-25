#include <string>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include "ItemCollection.hpp"

using std::string;
using std::ifstream;
using std::cout;
using std::endl;



/// function to return the hash value based on the first digit
unsigned int hashfct1(unsigned int barcode) {
  // TO BE COMPLETED
    barcode = barcode/1000000;
    unsigned int d = barcode%10;
    return d;
}

// function to return the hash value based on the second digit
unsigned int hashfct2(unsigned int barcode) {
  // TO BE COMPLETED
    barcode = barcode/100000;
    unsigned int d = barcode%10;
    return d;
}

// function to return the hash value based on the third digit
unsigned int hashfct3(unsigned int barcode) {
  // TO BE COMPLETED
    barcode = barcode/10000;
    unsigned int d = barcode%10;
    return d;
}

// function to return the hash value based on the fourth digit
unsigned int hashfct4(unsigned int barcode) {
    barcode = barcode/1000;
    unsigned int d = barcode%10;
    return d;
}

// function to return the hash value based on the fifth digit
unsigned int hashfct5(unsigned int barcode) {
    barcode = barcode/100;
    unsigned int d = barcode%10;
    return d;
}

// function to return the hash value based on the fourth digit
unsigned int hashfct6(unsigned int barcode) {
    barcode = barcode/10;
    unsigned int d = barcode%10;
    return d;
}

// function to return the hash value based on the fifth digit
unsigned int hashfct7(unsigned int barcode) {
    unsigned int d = barcode%10;
    return d;
}


// Constructor for struct Item
Item::Item(string itemColor, string itemShape, string itemBrand,
		 unsigned int barcode):itemColor_(itemColor),itemShape_(itemShape), itemBrand_(itemBrand),
				       barcode_(barcode)
{};

// Load information from a text file with the given filename
// THIS FUNCTION IS COMPLETE
void ItemCollection::readTextfile(string filename) {
  ifstream myfile(filename);

  if (myfile.is_open()) {
    cout << "Successfully opened file " << filename << endl;
    string itemColor;
    string itemShape;
    string itemBrand;
    unsigned int barcode;
    while (myfile >> itemColor >> itemShape >> itemBrand >> barcode) {
			if (itemColor.size() > 0)
      	addItem(itemColor, itemShape, itemBrand, barcode);
    }
    myfile.close();
  }
  else
    throw std::invalid_argument("Could not open file " + filename);
}

void ItemCollection::addItem(string itemColor, string itemShape, string itemBrand, unsigned int barcode) {

  // function that adds the specified pair of glasses to main display (i.e., to all hash tables)
  Item item = Item(itemColor,itemShape,itemBrand,barcode); //item object

  for(auto &p : arr){  //Array arr initialized in ItemCollection.hpp; contains the 7 hashtables
    p->insert({barcode,item});  //insert item into hashtable

  }
}

bool ItemCollection::removeItem(unsigned int barcode) {
  // function that removes the pair of glasses specified by the barcode from the display
  // if pair is found, then it is removed and the function returns true
  // else returns false

 if(hT1.find(barcode) == hT1.end()) //checks whether item doesn't exist
  return false;

  //erase item object from hashtables
    hT1.erase(barcode);
    hT2.erase(barcode);
    hT3.erase(barcode);
    hT4.erase(barcode);
    hT5.erase(barcode);
    hT6.erase(barcode);
    hT7.erase(barcode);

    return true;

}

unsigned int ItemCollection::bestHashing() {
  // function that decides the best hash function, i.e. the ones among
  // fct1-fct7 that creates the most balanced hash table for the current
  // ItemCollection data member allItems

    unsigned int balance[8]; //container to store balances
    balance[0] = 0;
    unsigned int min_loc, max_loc; //variables to keep track of min and max
    unsigned int i=0; //balance counter

  for(auto &p : arr){ //iterate through hashtable container arr (initialized in itemCollection.hpp)

    min_loc = 0; //start min_loc with first bucket location
    max_loc = 0; //start max_loc with first bucket location

    for(unsigned int j=0; j<10;++j) {
     if(p->bucket_size(j) > p->bucket_size(max_loc)) //compare current max and current bucket size
       max_loc = j;  //new max location

     if(p->bucket_size(j) < p->bucket_size(min_loc)) //compare current min with current bucket size
       min_loc = j; //new min location

     }//endfor
    balance[i+1]= p->bucket_size(max_loc)-p->bucket_size(min_loc); //balance for current hashtable
    i++; //increment balance counter
   }//endfor

  //calculate lowest balance
  min_loc=1; //set min to index of first balance
  for(unsigned int i=1; i<8;i++){
      if(balance[i] < balance[min_loc]) //compare balances
        min_loc = i; //new min index/location
  }
    return min_loc; //return min
}

// ALREADY COMPLETED
size_t ItemCollection::size() {
    if ((hT1.size() != hT2.size()) || (hT1.size() != hT3.size()) || (hT1.size() != hT4.size()) || (hT1.size() != hT5.size())|| (hT1.size() != hT6.size()) || (hT1.size() != hT7.size()))
  	throw std::length_error("Hash table sizes are not the same");
    
	return hT1.size();
}
