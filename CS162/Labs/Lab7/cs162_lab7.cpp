#include "cs162_list.h"

//Start in Step 3 by uncommenting out the code to create 
//a list object and build it!

int main()
{
    //Create an object of class list
    list my_list;
    my_list.build();
    my_list.display_all();
    cout<<my_list.count_first()<<'\n';

    cout<<my_list.display_last()<<endl;
    if(!my_list.find_last()){
        cout<<"Found"<<endl;
    }
    //Call the build function to create a Linear Linked List
    //(The build member function has already been written)
    //my_list.build();


    ////lace your code here to call the functions for Lab #7


    return 0;
}
