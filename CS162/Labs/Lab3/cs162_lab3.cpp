//Put your header comments here with your name, class
//and purpose of the program

//Every program that you write needs about a paragraph
//at the beginning with this information. Replace these
//comments with ones that appropriate for this lab 

#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;


//Here is an example of a constant; constants should
//be global so that they are accessible by all functions
//and there are no "side effects" unlike with global
//variables (which should be avoided!)
const int SIZE {21};

const int FULL_NAME {31};
const int COURSE {41};

void lowers(char * lower);
void upper_one(char *lower);
void enter(char *& lower);
void cap_first(char * lower);

int main()
{
     //Place your code here:

    char *name;
    char *couse;

    cout<<"Name ";
    enter(name);
    cout<<"Major ";
    enter(couse);
    
    cout <<name<<", Major "<<couse<<endl;

    lowers(name);
    lowers(couse);
    cout <<name<<", Major "<<couse<<endl;
    
    upper_one(name);
    upper_one(couse);
    
    cout <<name<<" , Major "<<couse<<endl;

    
    cap_first(name);
    cap_first(couse);

    cout <<name<<" , Major "<<couse<<endl;
    cout<<"Name is "<<name<<" and your course is "<<couse<<endl;

    if (name)
        delete [] name;
    if (couse)
        delete [] couse;
    name = NULL;
    couse = NULL;

     return 0;
}

void lowers(char * lower)
{
    if ((*lower) != '\0')
        {
            
            if ((*lower) != tolower((*lower))) 
                    (*lower) = tolower((*lower));
            lowers((++lower));
            
        }
}

void upper_one(char * lower){
    if ((*lower) != '\0' && (*lower) != ' ')
        (*lower) = toupper((*lower));
    else if ((*lower) == ' ')
        upper_one(++lower);
}

void enter(char *& lower){
    char ente[30];
    char a;
    cout<<"ENter ";
    cin.get(ente, 30, '\n');
    a = cin.peek();
    cin.ignore(100, '\n');
    if (a != '\n'){
        cout<<"YOu enterd too much."<<endl;
        enter(lower);
    }
    else {
    lower = new char[strlen(ente)+1];
    strcpy(lower, ente);
    }
}

void cap_first( char * lower){
    if ((*lower) != '\0'){
        if ((*lower) == ' ')
            upper_one(++lower);
        cap_first(++lower);

    }
}
