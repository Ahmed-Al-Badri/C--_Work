//Put your header comments here with your name, class
//and purpose of the program

//Every program that you write needs about a paragraph
//at the beginning with this information. Replace these
//comments with ones that appropriate for this lab 

#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

int find_second(char * enter){
        int x = 0;
        if (*enter != ' ')
         x= 1+(find_second(++enter));
        return x;
    }

int main()
{
     //Place your code here

    
     int age =0;
     cout<<"enter age :";
     cin>>age;
     cin.ignore(100, '\n');
     if (age >= 16 && age <= 90)
         cout<<"You are able to drive"<<endl;
     else
        cout<<"Aren't able to drive because your "<< age <<"."<<endl;
    if (age >= 18)
        cout<<"You are 18 or order"<<endl;
    cout<<"endter name :";
    char * name;
    char enter[51];
    cin.get(enter, 51, '\n');
    cin.ignore(100, '\n');
    name = new char [strlen(enter)+1];
    strcpy(name, enter);
    if (tolower(*name) == 'k' || islower(*name) == 'f')
        cout<< "Your first is has k or f"<<endl;
    else cout<< "Your first doesn't have f or k"<<endl;
    if (*name == toupper(*name)){
    cout<< "Your first name is alread cap/ first letter"<<endl;

   if (*((find_second(name)+1)+name) == toupper(*((find_second(name)+1)+name)))
       cout<< " Both your name and last are capilazed/ first letters " << *((find_second(name)+1)+name)<<"."<<'\n';
                }
    else { 
    cout<<" Your name is not capilised/ fisrt letter "<<endl;
    if (*(find_second(name)+1+name) == toupper(*(find_second(name)+1+name)))
        cout<< "However you last name is caplised/ first letter"<<endl;
    else cout << "the last name is not uppercase"<<endl;
    }

     return 0;
}
