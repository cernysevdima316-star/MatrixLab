#pragma once
#include <stdexcept>


template <typename T>
class List {
public:
    virtual ~List() = default;

    virtual void addEnd(const T& element) = 0;
    virtual void addAt(int index, const T& element) = 0;
    virtual void removeAt(int index) = 0;
    virtual int size() const = 0;
    virtual T& get(int index) = 0;
    virtual const T& get(int index) const = 0;
    virtual bool isEmpty() const = 0;
};

// Реализация LinkedList
template <typename T>
class LinkedList : public List<T> {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    // Деструктор
    virtual ~LinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    // Конструктор копирования
    LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), count(0) {
        Node* current = other.head;
        while (current != nullptr) {
            addEnd(current->data);
            current = current->next;
        }
    }

    // Оператор присваивания
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            // Очистка текущей памяти
            Node* current = head;
            while (current != nullptr) {
                Node* next = current->next;
                delete current;
                current = next;
            }
            head = tail = nullptr;
            count = 0;

            // Копирование
            current = other.head;
            while (current != nullptr) {
                addEnd(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    void addEnd(const T& element) override {
        Node* newNode = new Node(element);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    void addAt(int index, const T& element) override {
        if (index < 0 || index > count) return;
        if (index == count) { addEnd(element); return; }

        Node* newNode = new Node(element);
        if (index == 0) {
            newNode->next = head;
            head = newNode;
        }
        else {
            Node* prev = head;
            for (int i = 0; i < index - 1; ++i) prev = prev->next;
            newNode->next = prev->next;
            prev->next = newNode;
        }
        count++;
    }

    void removeAt(int index) override {
        if (index < 0 || index >= count) return;

        Node* toDelete = nullptr;
        if (index == 0) {
            toDelete = head;
            head = head->next;
            if (head == nullptr) tail = nullptr;
        }
        else {
            Node* prev = head;
            for (int i = 0; i < index - 1; ++i) prev = prev->next;
            toDelete = prev->next;
            prev->next = toDelete->next;
            if (toDelete == tail) tail = prev;
        }
        delete toDelete;
        count--;
    }

    int size() const override { return count; }
    bool isEmpty() const override { return count == 0; }

    T& get(int index) override {
        Node* current = head;
        for (int i = 0; i < index; ++i) current = current->next;
        return current->data;
    }

    const T& get(int index) const override {
        Node* current = head;
        for (int i = 0; i < index; ++i) current = current->next;
        return current->data;
    }
};

// Реализация ArrayList (динамический массив)
template <typename T>
class ArrayList : public List<T> {
private:
    T* data;
    int capacity;
    int count;

    void resize() {
        capacity = (capacity == 0) ? 2 : capacity * 2;
        T* newData = new T[capacity];
        for (int i = 0; i < count; ++i) newData[i] = data[i];
        delete[] data;
        data = newData;
    }

public:
    ArrayList() : data(nullptr), capacity(0), count(0) {}

    virtual ~ArrayList() { delete[] data; }

    ArrayList(const ArrayList& other) : data(nullptr), capacity(0), count(0) {
        for (int i = 0; i < other.count; ++i) addEnd(other.data[i]);
    }

    ArrayList& operator=(const ArrayList& other) {
        if (this != &other) {
            delete[] data;
            data = nullptr; capacity = 0; count = 0;
            for (int i = 0; i < other.count; ++i) addEnd(other.data[i]);
        }
        return *this;
    }

    void addEnd(const T& element) override {
        if (count == capacity) resize();
        data[count++] = element;
    }

    void addAt(int index, const T& element) override {
        if (index < 0 || index > count) return;
        if (count == capacity) resize();
        for (int i = count; i > index; --i) data[i] = data[i - 1];
        data[index] = element;
        count++;
    }

    void removeAt(int index) override {
        if (index < 0 || index >= count) return;
        for (int i = index; i < count - 1; ++i) data[i] = data[i + 1];
        count--;
    }

    int size() const override { return count; }
    bool isEmpty() const override { return count == 0; }
    T& get(int index) override { return data[index]; }
    const T& get(int index) const override { return data[index]; }
};