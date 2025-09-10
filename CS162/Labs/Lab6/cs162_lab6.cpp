//Put your header comments here with your name, class
//and purpose of the program

#include "cs162_course.h"





int main(){

    course one;
    one.read_course();
    char name[100];
    char last[100];
    cout<<"look for a name ;"<<'\t';
    cin.get(name, 100, '\n');
    cin.ignore(100, '\n');
    cout<<"look for a last ;"<<'\t';
    cin.get(last, 100, '\n');
    cin.ignore(100, '\n');
    if (one.is_match(name, last))
        cout<<"It is found."<<endl;
    else
        cout<<"It was not found."<<endl;
    int delet_crn = 0;
    cout<<"ENter CRN to delete and rewrite, if found."<<endl;
    cout<<"Enter CRN:"<<'\t';
    cin>>delet_crn;
    if (one.drop(delet_crn)){
        cout<<"Want to rewrite course; y for yes:" <<'\t';
        char ben;
        cin>>ben;
        cin.ignore(111, '\n');
        if (tolower(ben) == 'y')
            one.read_course();
    }
    one.display();

    //Step #4 - Create an object of the class here:




    //Steps #5-10 - Call the member functions here:

     

    return 0;
}
