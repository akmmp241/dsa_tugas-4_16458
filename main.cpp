/*
 * Akmal Muhammad Pridianto - A11.2025.16458
 * A11.4210
 * Tugas 4
 */

#include <iostream>

using namespace std;

class Nodestack {
public:
    string judul, penulis;
    Nodestack *next;

    Nodestack() {
        judul = "";
        penulis = "";
        next = nullptr;
    }

    Nodestack(string judul, string penulis) {
        this->judul = judul;
        this->penulis = penulis;
        next = nullptr;
    }
};

class Stack {
    Nodestack *head;

public:
    Stack() {
        head = nullptr;
    }

    bool isEmpty();
    void push(string judul, string penulis);
    void pop();
    void cetak();
};

class NodeQueue {
public:
    string  nama;
    NodeQueue *next;

    NodeQueue() {
        nama = "";
        next = nullptr;
    }

    NodeQueue(string nama) {
        this->nama = nama;
        next = nullptr;
    }
};

class Queue {
    NodeQueue *head, *tail;
    int kapasitas;

public:
    Queue() {
        head = nullptr;
        tail = nullptr;
    }

    bool isEmpty();
    void enqueue(string nama);
    void dequeue();
    void enqueuePriority(string nama);
    string peek();
    int panjangQ();
    bool isFull();
    void cetak();
    void DequeueBelakang();
};

int main() {
    cout << "\n========== STACK ==========\n";
    Stack s;

    s.push("Harry POtter", "jk. Rowlings");
    s.push("Laskar Pelangi", "Andrea Hirata");
    s.push("sporsi mie ayam sebelum mati", "brian");
    s.cetak();

    cout << endl;

    s.pop();
    cout << "s.pop()" << endl;
    s.cetak();

    cout << endl;

    cout << "\n========== QUEUE ==========\n";
    Queue q;

    q.enqueue("akmal");
    q.enqueue("kemal");
    q.enqueue("kamal");
    q.cetak();

    cout << endl;

    q.dequeue();
    cout << "q.dequeue()" << endl;
    q.cetak();

    cout << endl;

    q.enqueuePriority("Akmal vip");
    cout << "q.queuePriority()" << endl;
    q.cetak();

    cout << "\npeek: " << q.peek() << endl;

    cout << endl;

    q.DequeueBelakang();
    cout << "q.dequeueBelakang()" << endl;
    q.cetak();

    return 0;
}

bool Stack::isEmpty() {
    return head == nullptr;
}

void Stack::push(string judul, string penulis) {
    Nodestack *temp = new Nodestack(judul, penulis);

    if (isEmpty()) {
        head = temp;
        return;
    }

    temp->next = head;
    head = temp;
}

void Stack::pop() {
    if (isEmpty()) return;

    Nodestack *temp = head;
    head = head->next;
    delete temp;
}

void Stack::cetak() {
    Nodestack *temp = head;
    while (temp != nullptr) {
        cout << "[" << temp->judul << "|" << temp->penulis << "|" << temp->next << "]";

        if (temp == head && temp->next != nullptr) {
            cout << "\t top\n\t  |\n\t \\/\n";
        } else if (temp == head) {
            cout << "\n\t top\n\t  |\n\t \\/\n";
        } else if (temp->next != nullptr) {
            cout << "\n\t | \n\t \\/\n";
        }

        temp = temp->next;
    }

    cout << endl;
}

bool Queue::isEmpty() {
    return head == nullptr;
}

void Queue::enqueue(string nama) {
    if (isFull()) return;

    NodeQueue *temp = new NodeQueue(nama);

    if (isEmpty()) {
        head = tail = temp;
        return;
    }

    tail->next = temp;
    tail = temp;
}

void Queue::dequeue() {
    if (isEmpty()) {
        head = tail = nullptr;
        return;
    }

    NodeQueue *temp = head;
    head = head->next;

    if (head == nullptr) tail = nullptr;

    delete temp;
}

int Queue::panjangQ() {
    NodeQueue *temp = head;
    int count = 0;

    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }

    return count;
}

bool Queue::isFull() {
    return panjangQ() == kapasitas;
}

void Queue::cetak() {
    if (isEmpty()) {
        cout << "Queue kosong!\n";
        return;
    }

    NodeQueue *temp = head;

    while (temp != nullptr) {
        cout << "[" << temp->nama << "]";
        if (temp->next != nullptr) cout << " --> ";
        temp = temp->next;
    }

    cout << endl;
}

void Queue::enqueuePriority(string nama) {
    if (isFull()) return;

    NodeQueue *temp = new NodeQueue(nama);
    
    if (isEmpty()) {
        head = tail = temp;
        return;
    }
    
    temp->next = head;
    head = temp;
}

string Queue::peek() {
    if (isEmpty()) return "";
    return head->nama;
}

void Queue::DequeueBelakang() {
    if (isEmpty()) {
        head = tail = nullptr;
        return;
    }
    
    if (head == tail) {
        delete head;
        head = tail = nullptr;
        return;
    }
    
    NodeQueue *temp = head;
    while (temp->next != tail) {
        temp = temp->next;
    }
    
    delete tail;
    tail = temp;
    tail->next = nullptr;
}

