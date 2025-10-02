#ifndef _TREE_H
#define _TREE_H


#include <string>
#include <cstdlib>

template<typename T>
// tree of a data type, can be used to implement a trie
class Tree {
  friend class TTreeTest;

  T data;     // the value stored in the tree node
  
  Tree<T> * kids;  // children - pointer to first child of list, maintain order & uniqueness

  Tree<T> * sibs;  // siblings - pointer to rest of children list, maintain order & uniqueness
                 // this should always be null if the object is the root of a tree
  
  Tree<T> * prev;  // pointer to parent if this is a first child, or left sibling otherwise
                 // this should always be null if the object is the root of a tree

public:
  template<typename U>
  friend std::ostream& operator<<(std::ostream& os, Tree<U>& rt);
  
  Tree(T ch);

  ~Tree();  // clear siblings and children

  //^ operator to do the same thing as addChild
  Tree& operator^(Tree<T>& root);
  
  bool operator==(const Tree<T> &root); // return true if two CTrees match node by node        
  // siblings and children must be unique, return true if added, false otherwise
  bool addChild(T ch);

  // add tree root for better building, root should have null prev and sibs
  // returns false on any type of failure, including invalid root
  bool addChild(Tree<T> *root);

  std::string toString(); // all characters, separated by newlines, including at the end

 private:
  // these should only be called from addChild, and have the same restrictions
  // the root of a tree should never have any siblings
  // returns false on any type of failure, including invalid root
  bool addSibling(T ch);
  bool addSibling(Tree<T> *root);

} ;
#include "Tree.inc"
#endif
