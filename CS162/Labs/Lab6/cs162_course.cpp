//Include your name, course, and information about the code
//implemented in this file.

#include "cs162_course.h"

//Implement the body of these functions for Lab #6

//Constructor - initialize all data members to their zero equivalent value
course::course()
{
	cout<<"Enter name ";
    cin.get(first_name, SIZE, '\n');
    cin.ignore(100, '\n');
    cout<<"Enter last name ; ";
    cin.get(last_name, SIZE, '\n');
    cin.ignore(100, '\n');

}


//Read in the CRN, Course Description and Section
//Store these into the private data members of the class
//Display the name and course information



void course::read_course()
{

   display_name();
   cout<<"Enter the CRN ;";
   cin>>crn;
   cin.ignore(100,'\n');
   cout<<"Enter the course desctrion ;";
   cin.get(co_des, SIZE, '\n');
   cin.ignore(100, '\n');
   cout<<"Enter the sec ;";
   cin>>sec;
   cin.ignore(100,'\n');
        //Implement this function

}

//Take the argument and compare it to the student's name
//If it is the same, return a true - otherwise return false
//

void course::display(){
    cout<<first_name<<" "<<last_name<<endl;
    if (crn != 0){ 
    cout<<"CRN :"<<'\t'<<crn<<endl;
    cout<<"course desctrion :"<<'\t'<<co_des<<endl;
    cout<<"section :"<<'\t'<<sec<<endl;
    }
    else
        cout<<"there are no courses"<<endl;
}


bool thre(char that[], char thats[]){
    bool three = 0;
    if (that[0] == thats[0]){
        if (that[1] != '\0' && thats[1] != '\0')
            three = thre(that+1, thats+1);
    }
    else
        three = 1;
    return three;
}




bool course::is_match(char a_first_name[], char a_last_name[])
{
       //Implement this function
    bool ths = 0;
    if (thre(first_name, a_first_name) != thre(last_name, a_last_name))
            ths = 1;
    return ths;

}
//Reset the course information for a student if they
//want to drop, given the CRN. Only drop the course if the CRN
//matches. Return true if the operation was successful and false
//if the CRN doesn't match
bool course::drop(int CRN)
{
    bool thr = 0;
      //Implement this function 
    if (CRN == crn){
        thr = 1;
        cout<<CRN<<" was found.";
        crn = 0;
        }
    return thr;
}


