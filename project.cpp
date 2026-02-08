#include<iostream>
#include<fstream>
#include<string>
#include<unistd.h>
using namespace std;

class Hostel{
private:
    string name,dept,phone;
    int room;

public:
    void addStudent(){
        system("cls");
        string sentinal="yes";
        while(sentinal!="no"){
            ofstream file("C:\\Users\\Admin\\OneDrive\\Desktop\\25SW053\\studentrecord.txt",ios::app);
            cout<<"Enter Student Name : ";
            cin.ignore();
            getline(cin,name);
            cout<<"Enter Department   : ";
            getline(cin,dept);
            cout<<"Enter Phone No.    : ";
            getline(cin,phone);
            cout<<"Enter Room Number  : ";
            cin>>room;
            system("cls");

            file<<name<<"|"<<dept<<"|"<<phone<<"|"<<room<<"\n";
            file.close();
            cout<<"adding";
            for(int i=1; i<=5; i++){
                cout<<".";
                sleep(1);
            }
            system("cls");
            cout<<"\nStudent Added Successfully!\n";

            cout<<"Do you want add another student (yes/no) : ";
            cin>>sentinal;
            system("cls");
        }
        
    }

    void showAll(){
        system("cls");
        ifstream file("C:\\Users\\Admin\\OneDrive\\Desktop\\25SW053\\studentrecord.txt");
        string n,d,p;
        int r;
        cout<<"\n--- All Hostel Students ---\n\n";

        while(getline(file,n,'|')){
            getline(file,d,'|');
            getline(file,p,'|');
            file>>r;
            file.ignore();

            cout << "Name       : "<<n<<endl;
            cout << "Department : "<<d<<endl;
            cout << "Phone No   : "<<p<<endl;
            cout << "Room No    : "<<r<<endl;
            cout << "-----------------------------\n";
        }
        file.close();
    }
    void searchStudent(){
        system("cls");
        ifstream file("C:\\Users\\Admin\\OneDrive\\Desktop\\25SW053\\studentrecord.txt");
        int searchRoom,found=0;
        cout<<"Enter Room Number to Search : ";
        cin>>searchRoom;
        string n,d,p;
        int r;
        while (getline(file,n,'|')){
            getline(file,d,'|');
            getline(file,p,'|');
            file>>r;
            file.ignore();

            if (r == searchRoom){
                cout << "\nStudent Found!\n";
                cout << "Name       : " <<n<<endl;
                cout << "Department : " <<d<<endl;
                cout << "Phone No   : " <<p<<endl;
                cout << "Room No    : " <<r<<endl;
                found=1;
            }
        }

        if(!found) cout << "\nNo student found in this room.\n";
        file.close();
    }

    void deleteStudent(){
        system("cls");
        ifstream file("C:\\Users\\Admin\\OneDrive\\Desktop\\25SW053\\studentrecord.txt");
        ofstream temp("temp.txt");

        int deleteRoom;
        string n,d,p;
        int r;
        bool deleted=false;

        cout<<"Enter Room Number to Delete : ";
        cin>>deleteRoom;
        
        while (getline(file,n,'|')){
            getline(file,d,'|');
            getline(file,p,'|');
            file >> r;
            file.ignore();

            if(r != deleteRoom){
                temp<<n<<"|"<<d<<"|"<<p<<"|"<<r<<"\n";
            }else{
                deleted=true;
            }
        }
        file.close();
        temp.close();
        remove("C:\\Users\\Admin\\OneDrive\\Desktop\\25SW053\\studentrecord.txt");
        rename("temp.txt","C:\\Users\\Admin\\OneDrive\\Desktop\\25SW053\\studentrecord.txt");
        if(deleted){
            cout<<"\nRecord Deleted Successfully!\n";
        }
        else{
            cout<<"\nNo record found for this room.\n";
        }     
    }
};
int main(){
    Hostel h;
    int ch;
    while(ch){
        cout<<"\n====== Hostel Management System ======\n";
        cout<<"1) Add Student"<<endl;
        cout<<"2) Show All Students"<<endl;
        cout<<"3) Search Student"<<endl;
        cout<<"4) Delete Student"<<endl;
        cout<<"5) Exit"<<endl;
        cout << "Enter choice: ";
        cin >> ch;
        switch (ch) {
        case 1: 
            h.addStudent();
            break;
        case 2: 
            h.showAll();
            break;
        case 3: 
            h.searchStudent();
            break;
        case 4: 
            h.deleteStudent(); 
            break;
        case 5: 
            system("cls");  
            return 0;
        default: 
            cout << "Invalid Option!\n";
        }
    }
}