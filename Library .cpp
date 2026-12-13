#include "Library.h"
#include <sstream>
#include <cctype>

using namespace std;

string toLowerCase(string s)
{
    for(int i=0;i<(int)s.length();i++)
    {
        s[i] = tolower(s[i]);
    }
    return s;
}

int Library::findBookByTitle(string title, string action)
{
    string searchTitle = toLowerCase(title);
    int matchCount = 0;
    int matchIndex = -1;

    for(int i=0;i<count;i++)
    {
        if(toLowerCase(books[i]->getTitle())==searchTitle)
        {
            matchCount++;
            matchIndex = i;
        }
    }

    if(matchCount==0)
    {
        return -1;
    }

    if(matchCount==1)
    {
        return matchIndex;
    }

    cout<<"Multiple Books Found With This Title:\n";
    for(int i=0;i<count;i++)
    {
        if(toLowerCase(books[i]->getTitle())==searchTitle)
        {
            cout<<"ID : "<<books[i]->getId()<<" | Author : "<<books[i]->getAuthor()
                <<" | Type : "<<books[i]->getType()
                <<" | Available : "<<books[i]->getQuantity()
                <<" | Issued : "<<books[i]->getIssuedCount()<<endl;
        }
    }

    int id = readInt("Enter The Exact Book ID You Want To "+action+": ");

    for(int i=0;i<count;i++)
    {
        if(books[i]->getId()==id)
        {
            return i;
        }
    }

    return -1;
}

int Library::readInt(string prompt)
{
    int value;
    cout<<prompt;

    while(!(cin>>value))
    {
        cin.clear();
        cin.ignore(10000,'\n');
        cout<<"Invalid Input. Please Enter A Number: ";
    }

    return value;
}

Library::Library()
{
    count = 0;
    loadFromFile();
}

Library::~Library()
{
    for(int i=0;i<count;i++)
    {
        delete books[i];
    }
}

void Library::addBook()
{
    int id, qty, type;
    string title, author;

    if(count>=100)
    {
        cout<<"Library Is Full. Cannot Add More Books.\n";
        return;
    }

    id = readInt("Enter Book ID: ");

    for(int i=0;i<count;i++)
    {
        if(books[i]->getId()==id)
        {
            cout<<"A Book With This ID Already Exists.\n";
            return;
        }
    }

    cin.ignore();

    cout<<"Enter Title: ";
    getline(cin,title);

    cout<<"Enter Author: ";
    getline(cin,author);

    if(title=="" || author=="")
    {
        cout<<"Title And Author Cannot Be Empty.\n";
        return;
    }

    type = readInt("Enter Book Type (1 = Regular, 2 = Reference Only): ");

    qty = readInt("Enter How Many Books You Want To Add: ");

    if(qty<=0)
    {
        cout<<"Quantity Must Be Greater Than 0.\n";
        return;
    }

    if(type==2)
    {
        books[count] = new ReferenceBook();
    }
    else
    {
        books[count] = new Book();
    }

    books[count]->setBook(id,title,author,qty);
    count++;

    saveToFile();

    cout<<qty<<" Copies Of Book Added Successfully.\n";
}

void Library::viewBooks()
{
    if(count==0)
    {
        cout<<"No Books Available.\n";
        return;
    }

    for(int i=0;i<count;i++)
    {
        cout<<"\n-------------\n";
        books[i]->display();
    }
}

void Library::issueBook()
{
    string title;
    int qty;

    cin.ignore();
    cout<<"Enter Book Title: ";
    getline(cin,title);

    int i = findBookByTitle(title,"Issue");

    if(i==-1)
    {
        cout<<"Book Not Found.\n";
        return;
    }

    if(!books[i]->canIssue())
    {
        cout<<"This Is A Reference Book And Cannot Be Issued.\n";
        return;
    }

    cout<<"Available Copies : "<<books[i]->getQuantity()<<endl;
    qty = readInt("Enter How Many Books You Want To Issue: ");

    if(qty<=0)
    {
        cout<<"Quantity Must Be Greater Than 0.\n";
        return;
    }

    if(qty>books[i]->getQuantity())
    {
        cout<<"Not Enough Copies Available.\n";
        return;
    }

    books[i]->issue(qty);
    saveToFile();

    cout<<qty<<" Copies Issued Successfully.\n";
}

void Library::returnBook()
{
    string title;
    int qty;

    cin.ignore();
    cout<<"Enter Book Title: ";
    getline(cin,title);

    int i = findBookByTitle(title,"Return");

    if(i==-1)
    {
        cout<<"Book Not Found.\n";
        return;
    }

    cout<<"Currently Issued Copies : "<<books[i]->getIssuedCount()<<endl;
    qty = readInt("Enter How Many Books You Want To Return: ");

    if(qty<=0)
    {
        cout<<"Quantity Must Be Greater Than 0.\n";
        return;
    }

    if(qty>books[i]->getIssuedCount())
    {
        cout<<"You Cannot Return More Than Issued.\n";
        return;
    }

    books[i]->returnBooks(qty);
    saveToFile();

    cout<<qty<<" Copies Returned Successfully.\n";
}

void Library::deleteBook()
{
    int id = readInt("Enter Book ID: ");

    for(int i=0;i<count;i++)
    {
        if(books[i]->getId()==id)
        {
            delete books[i];

            for(int j=i;j<count-1;j++)
            {
                books[j]=books[j+1];
            }

            count--;
            saveToFile();

            cout<<"Book Deleted.\n";
            return;
        }
    }

    cout<<"Book Not Found.\n";
}

void Library::saveToFile()
{
    ofstream file("books.txt");

    for(int i=0;i<count;i++)
    {
        string typeCode = (books[i]->getType()=="Reference Only") ? "R" : "B";

        file<<books[i]->getId()<<"|"
            <<books[i]->getTitle()<<"|"
            <<books[i]->getAuthor()<<"|"
            <<books[i]->getQuantity()<<"|"
            <<books[i]->getIssuedCount()<<"|"
            <<typeCode<<endl;
    }

    file.close();
}

void Library::loadFromFile()
{
    ifstream file("books.txt");

    if(!file)
    {
        return;
    }

    string line;
    count = 0;

    while(getline(file,line))
    {
        if(line=="" || count>=100)
        {
            continue;
        }

        stringstream ss(line);
        string idStr, title, author, qtyStr, issuedStr, typeStr;

        getline(ss,idStr,'|');
        getline(ss,title,'|');
        getline(ss,author,'|');
        getline(ss,qtyStr,'|');
        getline(ss,issuedStr,'|');
        getline(ss,typeStr,'|');

        int id = stoi(idStr);
        int qty = stoi(qtyStr);
        int issuedC = stoi(issuedStr);

        if(typeStr=="R")
        {
            books[count] = new ReferenceBook();
        }
        else
        {
            books[count] = new Book();
        }

        books[count]->setBook(id,title,author,qty);
        books[count]->setIssuedCount(issuedC);
        count++;
    }

    file.close();
}