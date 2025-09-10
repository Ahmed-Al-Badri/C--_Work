#include "cs162_list.h"

//These are the functions you will be writing
//Everything else has already been written for you!

//Constructor
list::list()
{
    head= NULL;
}


//Display all items in a linear linked list
void list::display_all()
{
     //Step 5 - Implement the display_all function here
     node * display = head;
     while (display){
         cout<<(*display).data<<'\t';
         display = (*display).next;
     }


}


//Count the number of times the first node's data appears
//in the list, and return that count.
int list::count_first()
{
     //Step 6 - Implement the count_first here
     //(remember to return the count!
     node *display=head;
     int numbera= (*head).data;
     int numberb= 0;
     while (display){
         if (numbera == (*display).data)
             numberb++;
         display = (*display).next;
     }
     return numberb;

}

//Display the LAST node's data
int list::display_last()
{
    //Step 7 - Place your code here
    int numberb=0;
    node *use= head;
    while(use){
        if (!(*use).next)
            numberb=(*use).data;
        use = (*use).next;
    }
    return numberb;
}

//Return true if the last node's data appears
//in the list more than once.
bool list::find_last()
{
    //Step 8 - Place your code here
    node *use= head;
    int numberb=0;
    bool numbera=1;
    numberb=display_last(); 
    use= head;
    while (use){
         if (numberb == (*use).data)
             if ((*use).next)
                numbera=0;    
         use = (*use).next;
     }
    return (numbera);
}
