//Rigas Simos                                                                   
//rsimos1                                                                       
#include <sstream>
#include <string>
#include <iostream>
#include <cstdlib>
#include "Tree.h"

using std::string;
using std::ostream;

template<typename T>
Tree<T>::~Tree() {//deconstructor function
    if (kids != nullptr){
        kids-> ~Tree(); //call until no kids
    }

    if(sibs != nullptr) {

        sibs->~Tree();//call until no siblings
    }
    delete sibs;
    delete kids;
    kids = nullptr;
  
    sibs = nullptr;
}

template<typename T>
Tree<T>::Tree(T ch): data(ch), kids (nullptr), sibs (nullptr), prev(nullptr)
{}
//constructor for ctree  

template<typename T>
bool Tree<T>::addChild (T ch) {
Tree<T> *child = new Tree(ch);
 if(kids !=nullptr){ //if it already has kids                                
        return kids->addSibling(child);//possibly add it as a sibling to the kid   
    }else if(kids == nullptr){
        kids =child;
        (*child).prev = this;
        return true;
    }
    return false;

}

template<typename T>
bool Tree<T>::addChild(Tree<T> *root) { //overloading addChild(char ch)

   if (((*root).prev == nullptr) && ((*root).sibs == nullptr) && (root)) {
//check if root can be added                                                             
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




template<typename T>

string Tree<T>::toString(){
std::stringstream all;//initiallizes a stringstream so works with all datatypes                                                                           
    all<< data; // take th character into steam

    all << "\n";

    if (!(kids == nullptr)) { //add data of kids until no kids exist                          
        all<< kids->toString();
    }
    if(!(sibs == nullptr)){ //check if there are siblings and go through same process         
        all<<sibs->toString();
    }
    return all.str() ; // return stringstream as a string     
}

template<typename T>
Tree<T>&  Tree<T>::operator^(Tree<T>& kid){ //operator used to add a child            
  addChild(&kid); //calls addchild                                              
  return *this;
}


template<typename U>
ostream& operator<< (ostream& out, Tree<U>& tree){
  out<< tree.toString();

  return out;
}
template<typename T>
bool Tree<T>::addSibling(Tree<T> *root){ // function to insert sibling                                                                                                                                          
if(root->prev != nullptr || root == nullptr || root->sibs != nullptr){    //check if root added is actually root                                                                                      

    delete root;
      return false;
   }

      if(!(this->prev != nullptr || this->sibs != nullptr)) { //check if this is a root                                                                                                                     
        delete root;
        return false;
       }

    Tree<T> *temp = this;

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

template<typename T>
//overloading previous addSibling function to take char parameter               
bool Tree<T>::addSibling(T ch){

  Tree<T> *temp = new Tree(ch); //create node with char ch to pass to other addsibling function                                                                 
    return addSibling(temp);

}

template<typename T>
bool Tree<T>::operator==(const Tree<T>& root){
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