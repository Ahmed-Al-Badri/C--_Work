//Put your header comments here with your name, class
//and purpose of the program
#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

// ***************************************** 
//Place your prototypes here:

void enter(char ent[], int size);
void together(char one[], char two[],char there[],char four[]);
void cap_first(char cap[]);
int cap_after_space(char cap[]);

bool y_or();
bool again(char ent[], char check);

int main()
{
    char name[50], last_name[50], class_name[50], crn_name[50], empty [2];
    cout<<"Enter your name ; ";
    enter(name, 49);
    cout<<"Enter your last name ; ";
    enter(last_name, 49);
    together(name, last_name, empty, empty);
    cout<<"Enter your class name ; ";
    enter(class_name, 49);
    cout<<"Enter your crn ; ";
    enter(crn_name, 49);
    together(crn_name, class_name, empty, empty); 




//Now implement the functions here:

     //Make sure to call the function(s) that you write from main!


     return 0;
}

void enter(char ent[], int size){
    cout<<"Enter ; ";
    cin.get(ent, size, '\n');
    char b = cin.peek();
    cin.ignore(100, '\n');
    if (!again(ent, b))
        enter(ent, size);
}

bool again( char ent[], char a){
    cout<<"Did you mean to enter "<<ent<< " ; ";
    return (a != '\0' && y_or());
}


bool y_or(){

    bool re = 0;
    cout<<"Yes_or _No ; ";
    char en;
    cin>>en;
    cin.ignore(100, '\n');
    if (tolower(en) == 'y' || tolower(en) == 'n'){
            if (tolower(en)=='y')
                re=1;
                }
    else
        y_or();

    return re;
    }


void cap_first(char ent[]){
    ent[0] = toupper(ent[0]);
    if ( ent[1] != '\0')
        cap_first(ent+cap_after_space(ent));
}

int cap_after_space(char ent[]){
    int found = 0;
    if (ent[0] != ' ')
        found = 1+cap_after_space(ent+1);

    return found;
}


void together( char one[], char two[], char three[], char four[]){
    cout<<one<<' '<<two<<' '<<three<<' '<<four<<'\n';
}
