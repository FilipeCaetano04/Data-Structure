#include <iostream>
#include <string>
#include <vector> // Using std::vector as a stack for simplicity and safety
#include <cctype> // For isdigit

using namespace std;

// Function to perform an operation
float applyOperation(char op, float b, float a) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
    }
    return 0.0f;
}

float evaluateExpression(const string& expression) {
    vector<float> operands;
    vector<char> operators;

    for (int i = 0; i < expression.length(); ++i) {

        if (isspace(expression[i])) {
            continue;

        } else if (isdigit(expression[i])) {
            // Parse multi-digit numbers
            float num = 0;

            while (i < expression.length() && isdigit(expression[i])) {
                num = num * 10 + (expression[i] - '0');
                i++;
            }

            operands.push_back(num);
            i--; 

        } else if (expression[i] == '+' || expression[i] == '-' || expression[i] == '*' || expression[i] == '/') {
            operators.push_back(expression[i]);
    
        } else if (expression[i] == ')') {
            if (operands.size() < 2 || operators.empty()) {
                throw runtime_error("Invalid expression format.");
            }

            float val2 = operands.back(); operands.pop_back();
            float val1 = operands.back(); operands.pop_back();
            char op = operators.back(); operators.pop_back();
            
            operands.push_back(applyOperation(op, val2, val1));
        }
        
    }

    if (operands.size() != 1 || !operators.empty()) {
        throw runtime_error("Invalid expression format.");
    }

    return operands.back();
}

int main(){
    cout << "Digite uma expressão totalmente parentesiadas (e.x., ((10 * 2) + 5)): ";
    string sequence;
    getline(cin, sequence);

    try {
        float result = evaluateExpression(sequence);
        cout << "Result: " << result << endl;
    } catch (const std::exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}