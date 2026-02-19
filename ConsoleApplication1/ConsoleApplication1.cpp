#include <iostream>
#include <string>

using namespace std;

class Document {
public:
    string filename;
    int priority;

    Document(string name = "", int pr = 0) {
        filename = name;
        priority = pr;
    }
};

template <typename T>
class PriorityQueue {
private:
    struct Node {
        T data;
        Node* next;
        Node(T value) : data(value), next(nullptr) {}
    };

    Node* head;

public:
    PriorityQueue() {
        head = nullptr;
    }

    ~PriorityQueue() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool isEmpty() {
        return head == nullptr;
    }

    void enqueue(T value) {
        Node* newNode = new Node(value);

        if (head == nullptr || value.priority > head->data.priority) {
            newNode->next = head;
            head = newNode;
        }
        else {
            Node* current = head;
            while (current->next != nullptr &&
                current->next->data.priority >= value.priority) {
                current = current->next;
            }
            newNode->next = current->next;
            current->next = newNode;
        }
    }

    T dequeue() {
        if (isEmpty()) {
            throw runtime_error("Черга порожня!");
        }

        Node* temp = head;
        T value = head->data;
        head = head->next;
        delete temp;

        return value;
    }
};

int getPriority(string position) {
    if (position == "гість") return 1;
    if (position == "адміністратор") return 2;
    if (position == "менеджер") return 3;
    if (position == "директор") return 4;
    return 0;
}

int main() {
    PriorityQueue<Document> printQueue;
    int choice;

    do {
        cout << "\n1. Додати документ\n";
        cout << "2. Друкувати документ\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        if (choice == 1) {
            string filename, position;
            cout << "Введіть ім'я файлу: ";
            cin >> filename;
            cout << "Введіть посаду (гість/адміністратор/менеджер/директор): ";
            cin >> position;

            int priority = getPriority(position);

            if (priority == 0) {
                cout << "Невідома посада!\n";
            }
            else {
                printQueue.enqueue(Document(filename, priority));
                cout << "Документ додано до черги.\n";
            }
        }
        else if (choice == 2) {
            if (!printQueue.isEmpty()) {
                Document doc = printQueue.dequeue();
                cout << "Друкується документ: " << doc.filename
                    << " (Пріоритет: " << doc.priority << ")\n";
            }
            else {
                cout << "Черга порожня!\n";
            }
        }

    } while (choice != 0);

    return 0;
}