#include <iostream>
using namespace std;

struct Node{
    int data;
    Node* next;
};

struct Stack{
    Node* head = nullptr;
    int size = 0;

    void push(int data){
        ++size;
        Node* temp = new Node;
        temp->data = data;
        if(head == nullptr){
            head = temp; 
            head->next = nullptr;
        }
        else{
            temp->next = head; 
            head = temp;
        }
    }

    void del(){
        if(size > 1){
            --size;
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        else if(size == 1){
            delete head;
            head = nullptr;
        }
    }

    void clear(){
        while(head != nullptr) del();
    }

    void show(){
        Node* temp = head;
        while(temp != nullptr){
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    int top(){
        if(head == nullptr) return '\0';
        return head->data;
    }
};

int main(){
    setlocale(LC_ALL, ".65001");
    Stack s;
    
    cout << "Добавляем элементы в стек:" << endl;
    s.push(10);
    s.push(20);
    s.push(30);
    s.show(); 
    
    cout << "Смотрим верхний элемент: " << s.top() << endl; 
    
    cout << "\nУдаляем верхний элемент:" << endl;
    s.del();
    s.show(); 
    
    cout << "Верхний элемент теперь: " << s.top() << endl; 
    
    cout << "\nДобавим пару элементов: " << endl;
    s.push(40);
    s.push(50);
    cout << "Стек перед очисткой: ";
    s.show(); 
    
    s.clear();
    cout << "Стек после очистки: ";
    s.show(); 
    
    return 0;
}