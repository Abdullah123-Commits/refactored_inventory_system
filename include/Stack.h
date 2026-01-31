#ifndef STACK_H
#define STACK_H

template<typename T>
class Stack {
private:
    struct StackNode {
        T data;
        StackNode* next;
        StackNode(const T& d);
    };
    
    StackNode* top;
    int count;

public:
    Stack();
    ~Stack();
    
    void push(const T& data);
    T pop();
    bool isEmpty() const;
    int getCount() const;
};

// Template implementation must be in header
template<typename T>
Stack<T>::StackNode::StackNode(const T& d) : data(d), next(nullptr) {}

template<typename T>
Stack<T>::Stack() : top(nullptr), count(0) {}

template<typename T>
Stack<T>::~Stack() {
    while (!isEmpty()) {
        pop();
    }
}

template<typename T>
void Stack<T>::push(const T& data) {
    StackNode* newNode = new StackNode(data);
    newNode->next = top;
    top = newNode;
    count++;
}

template<typename T>
T Stack<T>::pop() {
    if (isEmpty()) {
        throw "Stack is empty";
    }
    StackNode* temp = top;
    T data = top->data;
    top = top->next;
    delete temp;
    count--;
    return data;
}

template<typename T>
bool Stack<T>::isEmpty() const {
    return top == nullptr;
}

template<typename T>
int Stack<T>::getCount() const {
    return count;
}

#endif // STACK_H
