#include <iostream>
using namespace std;

struct Node{
    int data;
    Node* next = nullptr;
};

struct Queue{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;

    void push(int data){
        Node* temp = new Node; temp->data = data;
        if(head == nullptr){
            head = temp; tail = head;
        }
        else{
            temp->next = head;
            head = temp;
        }
    }

    void del(){
        Node* temp = head;
        if(head == nullptr) return;
        else if(head->next == nullptr){
            delete head; head = nullptr; 
            return;
        }
        while(temp->next != tail && temp->next != nullptr) temp = temp->next;
        temp->next = nullptr;
        delete tail; 
        tail = temp;
    }

    void delall(){
        while(head != nullptr) del();
    }

    void show(){
        Node* temp = head;
        cout << "Start -> ";
        while(temp != nullptr){
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "end" << endl;
    }
};

int main(){
    setlocale(LC_ALL, ".65001");
    Queue s;
    
    cout << "Добавляем элементы в очередь: " << endl;
    s.push(10);
    s.push(20);
    s.push(30);
    
    s.show(); 
    
    cout << "\nУдаляем элемент из начала очереди:" << endl;
    s.del();
    
    s.show(); 
    
    cout << "\nДобавим еще пару элементов:" << endl;
    s.push(40);
    s.push(50);
    
    s.show(); 
    
    cout << "\nОчищаем очередь:" << endl;
    s.delall();
    cout << "Очередь после очистки: ";
    s.show(); 
    
    return 0;
}