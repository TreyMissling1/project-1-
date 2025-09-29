#include "sqll.h"

//======================= STACK ===========================

Stack::Stack()
{
    top = nullptr; 
}

Stack::~Stack() 
{
    while (!isEmpty()) 
    {
        pop();
    }
}

void Stack::push(string& value) 
{
    node* newNode = new node;
    newNode->data = value;
    newNode->next = top;  
    top = newNode;
}

string Stack::pop() 
{
    if (isEmpty()) 
    {
        throw runtime_error("Stack is empty");
    }
    
    string data = top->data;    
    node* temp = top;          
    top = top->next;           
    delete temp;                
    return data;    
}

string Stack::peek() 
{
    if (isEmpty()) 
    {
        throw runtime_error("Stack is empty");
    }

    return top->data;  
}

bool Stack::isEmpty() 
{
    return top == nullptr;
}

void Stack::display()
{
    node* current = top;
    cout << "Stack: ";
    while (current != nullptr) 
    {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

//======================= QUEUE ===========================

Queue::Queue()
{
    front = nullptr;
    rear = nullptr; 
}

Queue::~Queue() 
{
    while (!isEmpty()) 
    {
        dequeue();
    }
}

void Queue::enqueue(string& value) 
{
    // Create a new node
    node* newNode = new node;
    newNode->data = value;
    newNode->next = nullptr; 
    
    if (isEmpty()) 
    {
        front = newNode;
        rear = newNode;
    } 
    else 
    {
        rear->next = newNode;
        rear = newNode;
    }
}

string Queue::dequeue() 
{
   if (isEmpty()) 
    {
        throw runtime_error("Queue is empty");
    }
    
    string data = front->data;   
    node* temp = front;          
    front = front->next;         
    
    if (front == nullptr) 
    {
        rear = nullptr;
    }
    
    delete temp;  
    return data;              
}

bool Queue::isEmpty() 
{
    return front == nullptr;
}

void Queue::display()
{
    node* current = front;
    cout << "Queue: ";
    
    while (current != nullptr) 
    {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}
//======================= DIJKSTRA'S TWO STACK ===========================
double evaluateExpression(string& expr) 
{
        stack<double> values;  
    stack<char> operators;  
    
    for (int i = 0; i < expr.length(); i++) 
    {
        char c = expr[i];
        
        if (c == ' ') 
            continue;
            
        if (isdigit(c) || c == '.') 
        {
            string num = "";
            while (i < expr.length() && (isdigit(expr[i]) || expr[i] == '.')) 
            {
                num += expr[i];
                i++;
            }
            i--; 
            values.push(stod(num)); 
        }
        
        else if (c == '(') 
        {
            operators.push(c);
        }
        
        else if (c == ')') 
        {
            while (!operators.empty() && operators.top() != '(') 
            {
                double val2 = values.top(); values.pop();
                double val1 = values.top(); values.pop();
                char op = operators.top(); operators.pop();
                
                values.push(applyOperation(val1, val2, op));
            }
            operators.pop(); 
        }
        
        else if (c == '+' || c == '-' || c == '*' || c == '/') 
        {
            while (!operators.empty() && precedence(operators.top()) >= precedence(c)) 
            {
                double val2 = values.top(); values.pop();
                double val1 = values.top(); values.pop();
                char op = operators.top(); operators.pop();
                
                values.push(applyOperation(val1, val2, op));
            }
            operators.push(c);
        }
    }
    
    while (!operators.empty()) 
    {
        double val2 = values.top(); values.pop();
        double val1 = values.top(); values.pop();
        char op = operators.top(); operators.pop();
        
        values.push(applyOperation(val1, val2, op));
    }
    
    return values.top();
}

int precedence(char op) 
{
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return 0;
}

double applyOperation(double a, double b, char op) 
{
    switch (op) 
    {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': 
            if (b == 0) throw runtime_error("Division by zero");
            return a / b;
        default: throw runtime_error("Invalid operator");
    }
}

// ============= JOSEPHUS PROBLEM ===========================
void josephus(int n, int k) 
{
    queue<int> people;

    for (int i = 1; i <= n; i++) 
    {
        people.push(i);
    }
    
    cout << "Elimination order: ";
    
    while (people.size() > 1) 
    {
        for (int i = 1; i < k; i++) 
        {
            int person = people.front();
            people.pop();
            people.push(person); 
        }
        
        int eliminated = people.front();
        people.pop();
        cout << eliminated << " ";
    }

    cout << "\nSurvivor: " << people.front() << endl;
}


