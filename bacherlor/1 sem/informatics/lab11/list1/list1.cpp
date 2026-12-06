#include<iostream>

using namespace std;

struct Node
{
    int data;
    Node* next;
    Node(int value){
        data = value;
        next = nullptr;
    }
};



struct list
{
    int size = 0;
    Node* head;

    list(){
        head = nullptr;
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

void list::pop_front(){
    if(head == nullptr) return;
    Node* tmp = head;
    head = head->next;
    delete tmp;
    size--;
}

void list::pop_back(){
    if(head == nullptr) return;
    if(head->next == nullptr){
        pop_front();
        return;
    }
    Node* tmp = head;
    while(tmp->next->next != nullptr) tmp = tmp->next;
    Node* last_node = tmp->next;
    tmp->next = nullptr;
    delete last_node;
    size--;

}

void list::push_back(int val){
    Node* new_node = new Node(val);
    if(head == nullptr){
        head = new_node;
        return;
    }
    Node* curr = head;
    while(curr->next != nullptr){
        curr = curr->next;
    }
    curr->next = new_node;
    size++;
}

void list::push_front(int val){
    Node* new_node = new Node(val);
    new_node->next = head;
    head = new_node;
    size++;
}

Node* list::getAdr(int k){
    if(k < 0) return nullptr;
    int i =0;
    Node* tmp = head;
    while(tmp != nullptr && i != k){
        tmp = tmp->next;
        ++i;
    }
    if(i != k) return nullptr;
    return tmp;
}

void list::post_push(int k, int val){
    if(left == nullptr) return;
    Node* left = getAdr(k);
    Node* tmp = new Node(val);
    tmp->next = left->next;
    left->next = tmp;
    size++;
}

void list::pred_push(int k, int val){
    if(left == nullptr) return;
    Node* left = getAdr(k-1);
    Node* tmp = new Node(val);
    tmp->next = left->next;
    left->next = tmp;
    size++;
}

void list::sort(){
    if(head == nullptr) return;
    Node* sorted = head;
    Node* curr = head->next;
    while(curr != nullptr){
    Node* nextNode = curr->next;
    if(sorted == nullptr || sorted->data >= curr->data){
        curr->next = sorted;
        sorted = curr;
    }

    else{
        Node* tmp = sorted;
        while(tmp->next != nullptr && tmp->next->data < curr->data){
            tmp = tmp->next;

        }
        curr->next = tmp->next;
        tmp->next = curr;
    }
    curr = nextNode;
    }
    head = sorted;
}

void list::print(){
    Node* pr = head;
    while (pr != nullptr)
    {
        cout << pr->data << ' ';
        pr = pr->next;
    }
    cout << endl;
}

void list::insert(int cnt, int k, int val){
    if(k < 0 || cnt == 0) return;
    if(k == 0){
        for(int i = 0; i < cnt; ++i) push_front(val);
         return;
    }
    
    Node* tmp = getAdr(k-1);
    if(tmp == nullptr) return;
    for(int i = 0; i < cnt; ++i){
    Node* newNode = new Node(val);
    newNode->next = tmp->next;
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
   
    Node* tmp = getAdr(k - 1); 
    if(tmp == nullptr) return;
    
    for(int i = 0; i < cnt; ++i){
        Node* curr = tmp->next; 
        
        if (curr == nullptr) break; 
        
        tmp->next = curr->next;
        delete curr;
        size--;
    }
}

void list::del(){
    while(head != nullptr) pop_back();
    pop_front();
    size = 0;
    return;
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
    cout << "добавление элемента в начало и в конец списка" << endl;
    lst.push_back(4);
    lst.push_front(1);
    lst.print();
    cout << "добавление элемента в перед и после заданного индекса" << endl;
    lst.pred_push(3, 6);
    lst.post_push(1, 4);

    lst.print();
    cout << "удаление 3 элементов, начиная с 3 элемента" << endl;
    lst.erase(3, 2);
    lst.print();

    int cnt;
    cout << "введите количество добавляемых элементов ";
    cin >> cnt;
    for(int i = 0 ; i < cnt; ++i){
        int a;
        cout << "\nвведите добавляемый элемент ";
        cin >> a;
        lst.insert(1, 2 + i, a);
    }
    lst.print();
    lst.del();
    return 0;
}