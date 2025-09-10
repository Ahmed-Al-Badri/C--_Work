#include "cs162_list.h"


//Implement the following functions for Lab #8

//Insert a node at the beginning of a linear linked list
void list::insert(int to_add)
{
	//Step #5 - Write the code here
    node * add = new node;
    (*add).data=to_add;
    (*add).next=head;
    head=add;

}

//Count the number of nodes in the LLL, returning the result
//Add a new node to the front of the list
//with the count as the data member
int list::count_and_insert()
{
     	//Step #6 - Write the code here
        return count(head);
}

int list::count(node * point){
    int found = 0;
    if (point)
        found = count((*point).next) +1;
    return found;
}

//Append a node to the end of a linear linked list
void list::append(int to_add)
{
        //Step #7 - Write the code here
        node * add = new node;
        (*add).data= to_add;
        (*add).next= nullptr;
        fl(head,add);
}

void list::fl(node *& there, node * add){
    if (there)
        fl((*there).next, add);
    else
        there=add;
}
//Remove the last node from the list
void list::remove_last()
{
   	//Step #7 - Write the code here
    fdl(head);

}
void list::dn(node *& delet){
    node * that = delet;
    delet= (*delet).next;
    delete that; 

}
int list::fdl(node *& ooo){
    int found = 0;
    if (ooo){
        found = fdl((*ooo).next);
       if(found==0)
            dn(ooo);
        found = 1;
    }
    return found;
}

void list::da(node *& ooo){
    if (fdl(ooo))
        da(ooo);
}

void list::last_to_first(){
    node * last= new node;
    (*last).data=last_data();
    (*last).next=head;
    head=last;
}
int list::find_last(node * find){
    int found;
    if (find){
        if (!find_last((*find).next))
            found = (*find).data;
    }
    else
        found = 0;
    return found;
}
    
//Deallocate all nodes (Destructor)
list::~list()
{
        //Step #8 - Write the code here
        da(head);
}

//Challenge - 
void list::copy_last()
{

}      

