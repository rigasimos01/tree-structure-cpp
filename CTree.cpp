//Rigas Simos
//rsimos1
#include <sstream>
#include <string>
#include <iostream>
#include <cstdlib>
#include "CTree.h"

using std::string;
using std::ostream;

CTree::CTree(char ch): data(ch), kids (nullptr), sibs (nullptr), prev(nullptr) {}
//constructor for ctree


CTree::~CTree() {//deconstructor function 
    if(kids != nullptr){
      kids-> ~CTree(); //call until no kids
    }
    
    if(sibs != nullptr) {
        
      sibs->~CTree(); //call until no siblings
    }
    delete sibs;
    
    delete kids;
    kids = nullptr;
    sibs = nullptr;
  
}

bool CTree::addChild(char ch){
CTree *child = new CTree(ch); //create new child
    if(!(kids== nullptr)){ //if it already has kids
        return kids->addSibling(child);//possibly add it as a sibling to the kid
    }else if(kids == nullptr){
        kids =child;
        (*child).prev = this;
        return true;
    }
    return false;
}

// Overloaded function with same setup as previous
bool CTree::addChild(CTree *root){
    if (((*root).prev == nullptr) && ((*root).sibs == nullptr) && (root)) { //check if root can be added
        if (kids){ //if kids exist, check if it can be a kid sibling
           return kids-> addSibling(root);
        }else { //if not, first kid
           kids =root;
          (*root).prev = this;
         return true;
      }
    }
    return false;

}


string CTree::toString(){
    std::stringstream all;//initiallizes a stringstream so works with all data types
    all<< data; // add characters into stream
    
    all << "\n";
    
    if (!(kids == nullptr)) { //add data of kids until no kids exist
        all<< kids->toString();
    }
    if(!(sibs == nullptr)){ //check if there are siblings and go through same process
        all<<sibs->toString();
    }
    return all.str() ; // return stringstream as a string
}


ostream& operator<< (ostream& out, CTree& tree){
  out<< tree.toString(); //getstring from toString function created
    
    return out;
}


CTree&  CTree::operator^(CTree& kid){ //operator used to add a child
    addChild(&kid); //calls addchild
    return *this;
}

bool CTree::addSibling(CTree *root){// adds a sibling if it is possible
      if(root->prev != nullptr || root == nullptr || root->sibs != nullptr){    //check if root added is actually root
        
    delete root;
      return false;
   }
    
      if(!(this->prev != nullptr || this->sibs != nullptr)) { //check if this is a root
        delete root;
        return false;
       }
    
    CTree *temp = this;
    
    if (temp-> data > root->data) { //in case char is smaller than first sibling
        root->sibs = temp;
        
        root-> prev = temp->prev;
        root->prev->kids = root;
        temp->prev = root;
        return true;
    }
    else if (temp->data == root->data){ //in case they are equal in data rturn false
        
        return false;
    }
    else if(temp->data < root->data) { // if data is larger than first sibling data
        while(temp->sibs != nullptr){//loop until there are siblings
            if (temp->sibs->data == root-> data) {//if equal data to next sibling return false
                
                return false;
            }
            else if(temp->sibs->data > root->data) {//if smaller data than next sibling store
                root->sibs = temp->sibs;
                root->prev = temp;
                temp->sibs = root;
                root->sibs->prev = root;
                return true;
            }else{
                temp = temp->sibs;//go through the siblings
            }
        }
        if ((temp) && (temp->data < root->data)){ //store itas last sibling
            temp->sibs = root;
            root->prev = temp;
            return true;
        }else{ //if equal then return false
	  delete root;
            return false;
        }
        
    }
    
    return true;
}


//overloading previous addSibling function to take char parameter
bool CTree::addSibling(char ch){
    CTree *temp = new CTree(ch); //create node with char ch to pass to other
   
    return addSibling(temp);
    
}


bool CTree::operator== (const CTree& root) {
  if (data == root.data){
        if (kids){
            return *kids == *(root.kids);
        }
        if (sibs){
            return *sibs == *(root.sibs);
        }
	return true;
	}
	return false;
}
