#ifndef LINKEDLIST_H
#define LINKEDLIST_H
template <class T>

class LinkedList {
    private:
    struct Node ;{
        T data ;
        Node* next ;}
Node* head ;
Node* tail;
int size;

public:
LinkedList(){
    head = nullptr;
    tail = nullptr;
    size=0;}

~LinkedList() { clear();}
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

bool DeleteById(string id) {
Node* current = head;
Node* previous = nullptr;
while (current !=nullptr) {
    if (current->data.getID()==id) {
    if (previous == nullptr) { head=current->next;}
    else {previous->next = current->next;}
    if (current==tail) {tail==previous;}
    delete currect;
    size--;
    return true;
    }
    previous = current;
    current=current->next;}
return false;}

void DisplayAll(){
Node* current = head;
while (current!= nullptr){
    current->data.display();
    current = current->next;
}  }

void ClearAll(){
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
};