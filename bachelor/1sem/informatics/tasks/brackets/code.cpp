#include <iostream>
using namespace std;

// Node structure for storing stack elements
struct Node {
    char data;
    Node* next;
};

// Stack structure containing a pointer to the top element
struct Stack {
    Node* top;
};

// Initialize an empty stack
void init(Stack& s) {
    s.top = nullptr;
}

// Check if the stack is empty
bool isEmpty(Stack& s) {
    return s.top == nullptr;
}

// Add a new element to the top of the stack
void push(Stack& s, char value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = s.top;
    s.top = newNode;
}

// Remove the top element and return its value
char pop(Stack& s) {
    if (isEmpty(s)) {
        return '\0';
    }

    Node* temp = s.top;
    char value = temp->data;
    s.top = s.top->next;

    delete temp;
    return value;
}

// Check if the opening and closing brackets match
bool isCorrectPair(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

// Check if all brackets in the string are correctly placed
bool checkBrackets(const char str[]) {
    Stack s;
    init(s);

    // Traverse the string character by character
    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];

        // Push opening brackets onto the stack
        if (c == '(' || c == '{' || c == '[') {
            push(s, c);
        }
        // Check closing brackets
        else if (c == ')' || c == '}' || c == ']') {

            // A closing bracket cannot exist without an opening one
            if (isEmpty(s)) {
                return false;
            }

            // Get the last opening bracket
            char open = pop(s);

            // Check if the brackets match
            if (!isCorrectPair(open, c)) {
                return false;
            }
        }
    }

    // All brackets are correct if the stack is empty
    return isEmpty(s);
}

int main() {
    char str[256];

    // Read a string from the user
    cout << "Enter a string: ";
    cin.getline(str, 256);

    // Display the result
    if (checkBrackets(str)) {
        cout << "Brackets are correct";
    }
    else {
        cout << "Brackets are incorrect";
    }

    return 0;
}