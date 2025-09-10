#include "cs162_list.h"
using namespace std;

int main()
{
    node * head = nullptr;
    build(head);
    display_all(head);
    
    if (find(head, 1))
        std::cout<<"Found"<<endl;

    std::cout<<display_every_other(head)<<endl;
    std::cout<<remove_all_2nd(head)<<endl;
    std::cout<<display_every_other(head)<<endl;
    std::cout<<remove_all(head)<<endl;

    //PLEASE PUT YOUR CODE HERE to call the function assigned


    display_all(head);
    destroy(head);
    
    return 0;
}
