#ifndef BAKERY_H
#define BAKERY_H
#include <iostream>
#include <string>
using namespace std;
template <class T>

class LinkedList {
    private:
    struct Node {
        T data ;
        Node* next ;};
Node* head ;
Node* tail;
int size;

public:
//preventing copying one list to another, creates new nodes every time no double pointing
//preventing assigning one list to another,existing one also to prevent dangling pointers 
LinkedList(const LinkedList&) = delete;
LinkedList& operator=(const LinkedList&) = delete;
LinkedList(){
    head = nullptr;
    tail = nullptr;
    size=0;}

~LinkedList() { clearAll();}
bool isEmpty(){return head==nullptr;}

int getSize()
{ return size;}

void insertAtEnd(T value) {
Node* newNode = new Node;
newNode->data = value;
newNode->next = nullptr;
if(head == nullptr) {
head = newNode;
tail = newNode; }
else {
    tail->next = newNode;
    tail = newNode;
}
size++;
}

T* searchById (string id){
    Node* current = head ;
    while (current!=nullptr) {
        if (current->data.getID()==id)
        {return &(current->data);}
        current= current->next;}
        return nullptr;}

bool deleteById(string id) {
Node* current = head;
Node* previous = nullptr;
while (current !=nullptr) {
    if (current->data.getID()==id) {
    if (previous == nullptr) { head=current->next;}
    else {previous->next = current->next;}
    if (current==tail) {tail=previous;}
    delete current;
    size--;
    return true;
    }
    previous = current;
    current=current->next;}
return false;}

void displayAll(){
Node* current = head;
while (current!= nullptr){
    current->data.display();
    current = current->next;
}  }

void clearAll(){
    Node* current = head;
    while (current!=nullptr) {
        Node* nextNode=current->next;
        delete current;
        current=nextNode;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}
//returns data at a specific Position 3lshan node and data are private so we need to access data outside the class
 T* getAt(int index) {

    if (index < 0 || index >= size) {
        return nullptr;
    }

    Node* current = head;

    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    return &(current->data);
 }

};
#endif
