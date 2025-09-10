#include "cs162_list.h"


int main()
{
    list my_values;
    
    my_values.build();
          

    //PUT YOUR FUNCTION CALL HERE!
    
    my_values.display_all();

    my_values.insert(9);
    my_values.display_all();
    my_values.append(10);     
    my_values.display_all();
    cout<<my_values.count_and_insert()<<endl;
    my_values.display_all();
    my_values.remove_last();
    my_values.display_all();
    return 0;

}
