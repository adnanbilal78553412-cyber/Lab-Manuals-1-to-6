#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <sstream>
#include <stdexcept>
#include <cctype>

using namespace std;

class ArrayStack {
private:
    vector<int> data;

public:
    void push(int value) {
        data.push_back(value);
    }

    bool empty() const {
        return data.empty();
    }

    int pop() {
        if (empty()) throw runtime_error("Stack underflow");
        int value = data.back();
        data.pop_back();
        return value;
    }

    int top() const {
        if (empty()) throw runtime_error("Stack is empty");
        return data.back();
    }

    int size() const {
        return static_cast<int>(data.size());
    }
};

class LinkedStack {
private:
    struct Node {
        int value;
        Node* next;
        Node(int v, Node* n) : value(v), next(n) {}
    };

    Node* head;
    int count;

public:
    LinkedStack() : head(NULL), count(0) {}

    ~LinkedStack() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void push(int value) {
        head = new Node(value, head);
        ++count;
    }

    bool empty() const {
        return head == NULL;
    }

    int pop() {
        if (empty()) throw runtime_error("Stack underflow");
        Node* temp = head;
        int value = temp->value;
        head = head->next;
        delete temp;
        --count;
        return value;
    }

    int top() const {
        if (empty()) throw runtime_error("Stack is empty");
        return head->value;
    }

    int size() const {
        return count;
    }
};

bool isBalanced(const string& expression) {
    stack<char> brackets;

    for (size_t i = 0; i < expression.size(); ++i) {
        char ch = expression[i];

        if (ch == '(' || ch == '{' || ch == '[') {
            brackets.push(ch);
        } else if (ch == ')' || ch == '}' || ch == ']') {
            if (brackets.empty()) return false;
            char opening = brackets.top();
            brackets.pop();

            if ((ch == ')' && opening != '(') ||
                (ch == '}' && opening != '{') ||
                (ch == ']' && opening != '[')) return false;
        }
    }

    return brackets.empty();
}

int precedence(char operation) {
    if (operation == '^') return 3;
    if (operation == '*' || operation == '/') return 2;
    if (operation == '+' || operation == '-') return 1;
    return 0;
}

string infixToPostfix(const string& expression) {
    stack<char> operations;
    string output;

    for (size_t i = 0; i < expression.size(); ++i) {
        char ch = expression[i];

        if (isspace(static_cast<unsigned char>(ch))) continue;

        if (isalnum(static_cast<unsigned char>(ch))) {
            output += ch;
            output += ' ';
        } else if (ch == '(') {
            operations.push(ch);
        } else if (ch == ')') {
            while (!operations.empty() && operations.top() != '(') {
                output += operations.top();
                output += ' ';
                operations.pop();
            }
            if (operations.empty()) throw runtime_error("Invalid expression");
            operations.pop();
        } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^') {
            while (!operations.empty() && operations.top() != '(' &&
                   (precedence(operations.top()) > precedence(ch) ||
                   (precedence(operations.top()) == precedence(ch) && ch != '^'))) {
                output += operations.top();
                output += ' ';
                operations.pop();
            }
            operations.push(ch);
        } else {
            throw runtime_error("Unsupported character in expression");
        }
    }

    while (!operations.empty()) {
        if (operations.top() == '(') throw runtime_error("Invalid expression");
        output += operations.top();
        output += ' ';
        operations.pop();
    }

    if (!output.empty()) output.erase(output.size() - 1);
    return output;
}

int evaluatePostfix(const string& postfix) {
    stack<int> values;
    istringstream input(postfix);
    string token;

    while (input >> token) {
        if (token.size() == 1 && isdigit(static_cast<unsigned char>(token[0]))) {
            values.push(token[0] - '0');
        } else if (token.size() == 1 && string("+-*/^").find(token[0]) != string::npos) {
            if (values.size() < 2) throw runtime_error("Invalid postfix expression");
            int right = values.top();
            values.pop();
            int left = values.top();
            values.pop();

            if (token[0] == '+') values.push(left + right);
            else if (token[0] == '-') values.push(left - right);
            else if (token[0] == '*') values.push(left * right);
            else if (token[0] == '/') {
                if (right == 0) throw runtime_error("Division by zero");
                values.push(left / right);
            } else {
                int result = 1;
                for (int i = 0; i < right; ++i) result *= left;
                values.push(result);
            }
        } else {
            throw runtime_error("Use single-digit operands for evaluation");
        }
    }

    if (values.size() != 1) throw runtime_error("Invalid postfix expression");
    return values.top();
}

int main() {
    cout << "ARRAY STACK\n";
    ArrayStack arrayStack;
    arrayStack.push(10);
    arrayStack.push(20);
    arrayStack.push(30);
    cout << "Top element: " << arrayStack.top() << '\n';
    cout << "Removed element: " << arrayStack.pop() << '\n';
    cout << "Remaining size: " << arrayStack.size() << "\n\n";

    cout << "LINKED STACK\n";
    LinkedStack linkedStack;
    linkedStack.push(100);
    linkedStack.push(200);
    linkedStack.push(300);
    cout << "Top element: " << linkedStack.top() << '\n';
    cout << "Removed element: " << linkedStack.pop() << '\n';
    cout << "Remaining size: " << linkedStack.size() << "\n\n";

    cout << "BRACKET MATCHING\n";
    const string expressions[] = {"(a+b)*[c-d]", "{a+[b*(c+d)]}", "([a+b])}", "((a+b)"};
    for (size_t i = 0; i < 4; ++i) {
        cout << expressions[i] << " : " << (isBalanced(expressions[i]) ? "Balanced" : "Not balanced") << '\n';
    }

    cout << "\nINFIX TO POSTFIX AND EVALUATION\n";
    const string examples[] = {"3+4*2", "(3+4)*2", "8/2+5", "9-3*2", "2^3+1"};
    for (size_t i = 0; i < 5; ++i) {
        string postfix = infixToPostfix(examples[i]);
        cout << examples[i] << " -> " << postfix << " = " << evaluatePostfix(postfix) << '\n';
    }

    cout << "\nSIMPLE UNDO FEATURE\n";
    stack<string> history;
    string currentText = "";
    const string actions[] = {"Data", "Data Structures", "Data Structures Lab"};
    for (size_t i = 0; i < 3; ++i) {
        history.push(currentText);
        currentText = actions[i];
    }
    cout << "Current text: " << currentText << '\n';
    currentText = history.top();
    history.pop();
    cout << "After undo: " << currentText << '\n';

    return 0;
}
