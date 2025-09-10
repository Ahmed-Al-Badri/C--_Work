#include "cs162_list.h"

using namespace std;


//These are the functions to implement for this lab
//Notice that they are not in a class this time!
//This means we need to pass in head as an argument
//since there is no "data member" shared


//Check to see if the desired item is in the list
//Return true if it is found
bool find(node * head, int match) 
{
    if (!head)
        return 0;
    else {
        if ((*head).data == match)
            return 1;
        else 
            find((*head).next, match);
    }
    return 0;
       //Step 3 - Place your code here
}

//Remove all nodes in the list
int remove_all(node * & head) 
{
      //Step 4 - Place your code here
      if (!head)
          return 0;
      remove_all((*head).next);
      delete head;
      head = nullptr;
      return 1;

}
    


//Remove all nodes in the list after the recursive call
int remove_all_2nd(node *& head)
{
     //Step 5 - Place your code here
     node * temp;
     if (!head)
         return 0;
     else {
             temp = ((*head).next);
             if (temp){
             (*head).next = (*temp).next;
             remove_all_2nd((*head).next);
             delete temp;
             }
     }
    return 1; 
}

//Display every other item starting with the first
int display_every_other(node * head) 
{
      //Step 6 - Place your code here
      int number;
      if (!head)
          return 0;
      else {
          cout<<(*head).data<<"__";
          number = display_every_other((*head).next) + (*head).data;
      }
      return number;
      
}

