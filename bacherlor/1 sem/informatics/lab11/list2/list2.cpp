#include<iostream>

using namespace std;

struct Node
{
    int data;
    Node* next;
    Node* prev;
    
    Node(int value){
        data = value;
        next = nullptr;
        prev = nullptr;
    }
};

struct list
{
    int size = 0;
    Node* head;
    Node* tail;

    list(){
        head = nullptr;
        tail = nullptr;
    }
    void pop_front();
    void pop_back();
    void push_back(int val);
    void push_front(int val);
    Node* getAdr(int k);
    void post_push(int k, int val);
    void pred_push(int k, int val);
    void sort();
    void insert(int cnt, int k, int val);
    void print();
    void del();
    void erase(int cnt, int k);
};

void list::push_front(int val){
    Node* new_node = new Node(val);
    new_node->next = head;
    if (head != nullptr) {
        head->prev = new_node;
    } else {
        tail = new_node;
    }
    head = new_node;
    size++;
}

void list::push_back(int val){
    Node* new_node = new Node(val);
    if (head == nullptr) {
        head = new_node;
        tail = new_node;
    } else {
        tail->next = new_node;
        new_node->prev = tail;
        tail = new_node;
    }
    size++; 
}

void list::pop_front(){
    if(head == nullptr) return;
    Node* tmp = head;
    head = head->next;
    if (head != nullptr) {
        head->prev = nullptr;
    } else {
        tail = nullptr;
    }
    delete tmp;
    size--;
}

void list::pop_back(){
    if(head == nullptr) return;
    
    Node* tmp = tail;
    tail = tail->prev;
    
    if (tail != nullptr) {
        tail->next = nullptr;
    } else {
        head = nullptr;
    }
    delete tmp;
    size--;
}

Node* list::getAdr(int k){
    if(k < 0) return nullptr;
    int i = 0;
    Node* tmp = head;
    while(tmp != nullptr && i != k){
        tmp = tmp->next;
        ++i;
    }
    if(i != k) return nullptr;
    return tmp;
}

void list::post_push(int k, int val){
    Node* left = getAdr(k); 
    if (left == nullptr) return;
    
    Node* tmp = new Node(val);
    tmp->next = left->next;
    tmp->prev = left;
    
    if (left->next != nullptr) {
        left->next->prev = tmp;
    } else {
        tail = tmp;
    }
    left->next = tmp;
    size++;
}

void list::pred_push(int k, int val){
    Node* left = getAdr(k - 1); 
    if (left == nullptr) return;
    
    Node* tmp = new Node(val);
    tmp->next = left->next;
    tmp->prev = left;
    
    if (left->next != nullptr) {
        left->next->prev = tmp;
    } else {
        tail = tmp;
    }
    left->next = tmp;
    size++;
}

void list::insert(int cnt, int k, int val){
    if(k < 0 || cnt <= 0) return;
    
    if(k == 0){
        for(int i = 0; i < cnt; ++i) push_front(val);
        return;
    }
    
    Node* tmp = getAdr(k - 1);
    if(tmp == nullptr) return;
    
    for(int i = 0; i < cnt; ++i){
        Node* newNode = new Node(val);
        newNode->next = tmp->next;
        newNode->prev = tmp;
        
        if (tmp->next != nullptr) {
            tmp->next->prev = newNode;
        } else {
            tail = newNode;
        }
        tmp->next = newNode;
        tmp = newNode;
        size++;
    }
}

void list::erase(int cnt, int k){
    if(k < 0 || cnt <= 0) return;     
    if (k >= size) return; 
    if (k + cnt > size) cnt = size - k; 

    if(k == 0){
        for(int i = 0 ; i < cnt; ++i) pop_front();
        return;
    }
    
    Node* left = getAdr(k - 1); 
    if(left == nullptr) return;
    
    for(int i = 0; i < cnt; ++i){
        Node* curr = left->next;
        if (curr == nullptr) break; 
        
        left->next = curr->next;
        
        if (curr->next != nullptr) {
            curr->next->prev = left;
        } else {
            tail = left;
        }
        
        delete curr;
        size--;
    }
}

void list::del(){
    while(head != nullptr) {
        pop_front();
    }
}

void list::print(){
    Node* pr = head;
    while (pr != nullptr) {
        cout << pr->data << ' ';
        pr = pr->next;
    }
    cout << endl;
}

void list::sort(){
    if (head == nullptr || head->next == nullptr) return;
    
    Node* curr = head->next;
    while (curr != nullptr) {
        Node* nextNode = curr->next;
        Node* search = curr->prev;
        
        while (search != nullptr && search->data > curr->data) {
            search = search->prev;
        }
        
        if (curr->prev) curr->prev->next = curr->next;
        if (curr->next) curr->next->prev = curr->prev;
        else tail = curr->prev;
        
        if (search == nullptr) {
            curr->prev = nullptr;
            curr->next = head;
            head->prev = curr;
            head = curr;
        } else {
            curr->next = search->next;
            curr->prev = search;
            if (search->next) search->next->prev = curr;
            else tail = curr;
            search->next = curr;
        }
        
        curr = nextNode;
    }
}

int main(){
    setlocale(LC_ALL, ".65001");
    list lst;
    int n;
    cout << "Введите размер списка: ";
    cin >> n;
    for(int i = 0; i < n; ++i){
        int a;
        cin >> a;
        lst.push_back(a); 
    }

    cout << "\nДобавление в начало и в конец списка:" << endl;
    lst.push_back(4);
    lst.push_front(1);
    lst.print();

    cout << "Добавление элементов перед и после заданного индекса:" << endl;
    lst.pred_push(3, 6);
    lst.post_push(1, 4);
    lst.print();

    cout << "Удаление 3 элементов, начиная с 3 элемента:" << endl;
    lst.erase(3, 2);
    lst.print();

    int cnt;
    cout << "\nВведите количество добавляемых элементов: ";
    cin >> cnt;
    for(int i = 0 ; i < cnt; ++i){
        int a;
        cout << "Введите добавляемый элемент: ";
        cin >> a;
        lst.insert(1, 2 + i, a);
    }
    lst.print();
    
    lst.del();
    return 0;
}