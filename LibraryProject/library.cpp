#include<iostream>
#include<fstream>
#include<string>
using namespace std;
class Book{
    private:
    int id;
    string title;
    string author;
    string addedBy;
    bool isBorrowed;

    public:
    void setBookDetails(int bookId,string bookTitle,string bookAuthor,bool status,string addedPerson){
        id=bookId;
        title=bookTitle;
        author=bookAuthor;
        isBorrowed=status;
        addedBy=addedPerson;
        
        
    }
    void display(){
        cout<<"ID: "<<id<<" | Title: "<<title<<" | Author: "<<author<<" | Added by: "<<addedBy<<" [";
        if(isBorrowed==true)
        cout<<"Borrowed]"<<endl;
        else
        cout<<"Available]"<<endl;
    }
    void borrowBook(){
        isBorrowed=true;
    }
    void returnBook(){
        isBorrowed=false;
    }
    bool isAvailable(){
        if(isBorrowed==true)
        return false;
        else
        return true;
    }
    int getID(){
        return id;
    }
    string getSaveFormat(){
        string status;
        if(isBorrowed==true)
        status="1";
        else
        status="0";
        return to_string(id)+","+title+","+author+","+status+","+addedBy;
    }

};

class Library{
    private:
    Book bookCatalog[50];
    int bookCount;
    string bookFileName;

    public:
    Library(string filename){
        bookFileName=filename;
        bookCount=0;
        loadBooksFromFile();
    }
    void loadBooksFromFile(){
        ifstream file(bookFileName);
        if(!file.is_open()){
            cout<<"Warning:File not found.Starting with an empty library."<<endl;
            return;
        }
        string line;
        while(getline(file,line)){
            int c1=line.find(',');
            int c2=line.find(',',c1+1);
            int c3=line.find(',',c2+1);
            int c4=line.find(',',c3+1);

            string sid=line.substr(0,c1);
            string stitle=line.substr(c1+1,c2-c1-1);
            string sauthor=line.substr(c2+1,c3-c2-1);
            string sstatus=line.substr(c3+1,c4-c3-1);
            string saddedBy=line.substr(c4+1);

            int id=stoi(sid);
            bool borrowed;
            if(sstatus=="1")
            borrowed=true;
            else
            borrowed=false;

            bookCatalog[bookCount].setBookDetails(id,stitle,sauthor,borrowed,saddedBy);
            bookCount++;
        }
        file.close();
    }
    void saveBooksToFile(){
        ofstream file(bookFileName);
        for(int i=0;i<bookCount;i++){
            file<<bookCatalog[i].getSaveFormat()<<endl;
        }
        file.close();
    }
    void listAllBooks(){
        for(int i=0;i<bookCount;i++){
            bookCatalog[i].display();
        }
    }
    void borrowBook(int bookID){
        for(int i=0;i<bookCount;i++){
            if(bookCatalog[i].getID()==bookID){
                if(bookCatalog[i].isAvailable()==true){
                    bookCatalog[i].borrowBook();
                    cout<<"Book borrowed successfully."<<endl;
                }
                else{
                    cout<<"Error:Book is already borrowed."<<endl;
                }
                return;
            }
        }
        cout<<"Error:Book not found."<<endl;
    }
    void returnBook(int bookID){
        for(int i=0;i<bookCount;i++){
            if(bookCatalog[i].getID()==bookID){
                if(bookCatalog[i].isAvailable()==false){
                    bookCatalog[i].returnBook();
                    cout<<"Book returned successfully."<<endl;
                }
                else{
                    cout<<"This book was not borrowed."<<endl;
                }
                return;
            }
    }
    cout<<"Error:Book not found."<<endl;
}
    void addNewBook(){
        if(bookCount>=50){
            cout<<"Library is full!Cannot add new book."<<endl;
            return;
        }
        int id;
        string title,author,addedBy;

        cout<<"Enter new book ID: ";
        cin>>id;
        cin.ignore();
        cout<<"Enter book title: ";
        getline(cin,title);
        cout<<"Enter author name: ";
        getline(cin,author);
        cout<<"Enter the name of the person who added this book: ";
        getline(cin,addedBy);

        bookCatalog[bookCount].setBookDetails(id,title,author,false,addedBy);
        bookCount++;
        cout<<"New book added successfully."<<endl;
    }

};

int main(){
    Library myLibrary("books.txt");
    int choice;
    do{
        cout<<"--- LIBRARY MENU ---"<<endl;
        cout<<"1. List All Books"<<endl;
        cout<<"2. Borrow a Book"<<endl;
        cout<<"3. Return a Book"<<endl;
        cout<<"4. Save and Exit"<<endl;
        cout<<"5. Add a New Book"<<endl;
        cout<<"Enter Your Choice: ";
        cin>>choice;

        if(choice==1){
            myLibrary.listAllBooks();
        }
        else if(choice==2){
            int id;
            cout<<"Enter book ID to borrow: ";
            cin>>id;
            myLibrary.borrowBook(id);
        }
        else if(choice==3){
            int id;
            cout<<"Enter book ID to return: ";
            cin>>id;
            myLibrary.returnBook(id);
        }
        else if(choice==4){
            myLibrary.saveBooksToFile();
            cout<<"Saving changes...Goodbye!"<<endl;
        }
        else if(choice==5){
            myLibrary.addNewBook();
        }
        else{
            cout<<"Invalid choice!"<<endl;
        }
    }while(choice!=4);
    return 0;
}