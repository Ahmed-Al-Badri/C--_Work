//Put your header comments here with your name, class
//and purpose of the program

#include <iostream>
#include <cstring>
#include <cctype>
#include <fstream>
using namespace std;

//Place your structure definition here (globally):

void enter(char enters[], int side);

struct personal{
    ofstream ofile;
    char name[21];
    char intil;
    char last_name[81];
    void enter_info();
    void display();
    void to_file(char file_name[]);

};

struct course{
    ofstream ofile;
    char crn_course[7];
    char cors_des[21];
    char section[4];
    void enter_info();
    void display();
    void to_file(char file_name[]);


};

struct student{
    personal name;
    course info;
    void enter_student_info();
    void display_student_info();
    void save_to_file(char file_name[]);

};



//Place any prototypes that use the structure here:



int main()
{

    char file_name[21];
    cout<<"File name : "<<endl;
    enter(file_name, 21);
    student thi;
    thi.enter_student_info();
    thi.display_student_info();
    thi.save_to_file(file_name);


     return 0;
}

void enter(char enters[], int side){
    cout<<"Enter : ";
    cin.get(enters, side, '\n');
    char found = cin.peek();
    cin.ignore(100, '\n');
    if (found != '\n'){
        cout<<"You enter more then size."<<endl;
        cout<<"Enter "<<(side-1)<<" chars."<<endl;
        enter(enters, side);
    }
    else{
        cout<<"You enter "<<enters<<" true"<<endl
            <<" If so press y, else press anything"
            <<"to try again, as in char. thank you."<<endl;
        cout<<"Enter : "<<endl;
        cin>>found;
        cin.ignore(100, '\n');
        if (found != 'y')
            enter(enters, side);
    }
}


     //this is personal
void personal::enter_info(){
    cout<<"Enter name"<<endl;
    enter(name, 21);
    cout<<"Enter ES"<<endl<<"Enter : ";
    cin>>intil;
    cin.ignore(100,'\n');
    cout<<"Enter last name."<<endl;
    enter(last_name, 81);
}
void personal::display(){
    cout<<'\t'<<name<<" "<<intil<<" "<<last_name<<endl;
}

void personal::to_file(char file_name[]){
    ofile.open(file_name, ios::app);
    ofile<<name<<';'<<intil<<';'<<last_name<<';';
    ofile.close();
    ofile.clear();
}





     //This is where the course starts
     //this is for the input and s
void course::enter_info(){
    cout<<"CRN"<<endl;
    enter(crn_course, 7);
    cout<<"Enter Course designator"<<endl;
    enter(cors_des, 21);
    cout<<"Enter section."<<endl;
    enter(section, 3);
}
void course::display(){
    cout<<'\t'<<crn_course<<" "<<cors_des<<" "<<section<<endl;
}


void course::to_file(char file_name[]){
    ofile.open(file_name+".txt", ios::app);
    ofile<<crn_course<<';'<<cors_des<<';'<<section<<'\n';
    ofile.close();
    ofile.clear();
}






//This is where the student info starts

void student::enter_student_info(){
    name.enter_info();
    info.enter_info();
}
void student::display_student_info(){
    name.display();
    info.display();
}

void student::save_to_file(char file_name[]){
    name.to_file(file_name);
    info.to_file(file_name);
}



//Implement the body of the functions here:
