#include <iostream>
#include <string>
#include <cctype>
#include <cmath>
#include <sstream>
#include <algorithm>

using namespace std;


void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void waitForAnyKey() {
    cout << "\nНажмите любую клавишу чтобы продолжить...";
    system("pause");
}

struct Node {
    string value;
    Node* next;
};

void push(Node*& head, const string& data) {
    Node* tmp = new Node;
    tmp->value = data;
    tmp->next = head;
    head = tmp;
}

string pop(Node*& head) {
    if (!head)
        return "";

    Node* tmp = head;
    string val = tmp->value;

    head = head->next;

    delete tmp;

    return val;
}

int sizeStack(Node* head) {
    int count = 0;

    while (head) {
        count++;
        head = head->next;
    }

    return count;
}

void deleteList(Node*& head) {
    while (head) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
}


struct Variable {
    char name;
    double value;
};

struct Pizza {
    string name;
    int number;
    string addres;
    string pizzaName;
    Pizza* ptr;
};

struct Queue {
    Pizza* head;
    Pizza* tail;
};

bool empty(Queue& q) {
    return q.head == nullptr;
}

void init(Queue& q) {
    q.head = nullptr;
    q.tail = nullptr;
}

void toQue(Queue& q, string name, int number, string addres, string pizzaName) {
    Pizza* tem = new Pizza;

    tem->name = name;
    tem->number = number;
    tem->addres = addres;
    tem->pizzaName = pizzaName;
    tem->ptr = nullptr;

    if (empty(q)) {
        q.head = tem;
        q.tail = tem;
    }
    else {
        q.tail->ptr = tem;
        q.tail = tem;
    }

}

void read(Queue& q) {
    cout << q.head->name;
    cout << q.head->number;
    cout << q.head->addres;
    cout << q.head->pizzaName;
}

void del(Queue& q) {
    Pizza* tem = q.head;
    q.head = q.head->ptr;
    delete tem;
    if (empty(q)) {
        q.tail = nullptr;
    }
}








Variable variables[26];
int varCount = 0;

bool variableExists(char c) {

    for (int i = 0; i < varCount; i++) {

        if (variables[i].name == c)
            return true;
    }

    return false;
}

double getVariableValue(char c) {

    for (int i = 0; i < varCount; i++) {

        if (variables[i].name == c)
            return variables[i].value;
    }

    return 0;
}

void requestVariables(const string& expr) {

    for (size_t i = 0; i < expr.length(); i++) {

        if (isalpha(expr[i])) {

            char var = expr[i];

            if (!variableExists(var)) {

                cout << "Введите значение переменной "
                    << var << ": ";

                cin >> variables[varCount].value;

                variables[varCount].name = var;

                varCount++;
            }
        }
    }
}


bool isOperator(char c) {

    return c == '+' ||
        c == '-' ||
        c == '*' ||
        c == '/' ||
        c == '^';
}

int getPriority(char op) {

    switch (op) {

    case '+':
    case '-':
        return 1;

    case '*':
    case '/':
        return 2;

    case '^':
        return 3;

    default:
        return 0;
    }
}


int prevNonSpace(const string& expr, int index) {

    index--;

    while (index >= 0 && isspace(expr[index])) {
        index--;
    }

    return index;
}


bool validateInfix(const string& expr) {

    Node* parentheses = NULL;

    bool lastWasOperator = true;
    bool hasSomething = false;

    for (size_t i = 0; i < expr.length(); i++) {

        char c = expr[i];

        if (isspace(c))
            continue;

        hasSomething = true;


        if (c == '(') {

            if (
                i > 0 &&
                (
                    isdigit(expr[i - 1]) ||
                    isalpha(expr[i - 1]) ||
                    expr[i - 1] == ')'
                    )
                ) {

                cout << "Ошибка перед (\n";
                return false;
            }

            push(parentheses, "(");

            lastWasOperator = true;
        }

        else if (c == ')') {

            if (
                i > 0 &&
                expr[i - 1] == '('
                ) {

                cout << "Пустые скобки\n";
                return false;
            }

            if (!parentheses) {

                cout << "Лишняя закрывающая скобка\n";
                return false;
            }

            pop(parentheses);

            lastWasOperator = false;
        }


        else if (isOperator(c)) {

            if (lastWasOperator && c != '-') {

                cout << "Ошибка операторов\n";
                return false;
            }

            if (
                i + 1 < expr.length() &&
                isOperator(expr[i + 1]) &&
                expr[i + 1] != '-'
                ) {

                cout << "Два оператора подряд\n";
                return false;
            }

            lastWasOperator = true;
        }


        else if (isdigit(c) || isalpha(c)) {

            if (
                i > 0 &&
                (
                    expr[i - 1] == ')' ||
                    isalpha(expr[i - 1])
                    )
                ) {

                cout << "Нет оператора\n";
                return false;
            }

            lastWasOperator = false;

            while (
                i + 1 < expr.length() &&
                (isdigit(expr[i + 1]) || expr[i + 1] == '.')
                ) {

                i++;
            }
        }


        else {

            cout << "Недопустимый символ\n";
            return false;
        }
    }


    if (parentheses) {

        deleteList(parentheses);

        cout << "Не закрыты скобки\n";

        return false;
    }

    if (lastWasOperator) {

        cout << "Выражение заканчивается оператором\n";

        return false;
    }

    if (!hasSomething) {

        cout << "Пустое выражение\n";
        return false;
    }

    return true;
}

string infixToPostfix(const string& expr) {

    Node* operators = NULL;

    string postfix;

    cout << "\nПреобразование в RPN:\n";

    for (size_t i = 0; i < expr.length(); i++) {

        char c = expr[i];

        if (isspace(c))
            continue;

        if (isdigit(c) || isalpha(c)) {

            string operand;

            if (isdigit(c)) {

                while (
                    i < expr.length() &&
                    (isdigit(expr[i]) || expr[i] == '.')
                    ) {

                    operand += expr[i];
                    i++;
                }

                i--;
            }

            else {

                operand += c;
            }

            postfix += operand + " ";
            cout << "  Добавлен операнд: " << operand << " -> RPN: " << postfix << endl;
        }

        else if (c == '(') {

            push(operators, string(1, c));
            cout << "  Открывающая скобка -> стек: (";
            cout << " (стек: ";
            Node* tmp = operators;
            while (tmp) { cout << tmp->value << " "; tmp = tmp->next; }
            cout << ")" << endl;
        }

        else if (c == ')') {

            cout << "  Закрывающая скобка, выталкиваем до (";
            while (
                operators &&
                operators->value != "("
                ) {

                postfix += pop(operators) + " ";
                cout << " -> RPN: " << postfix;
            }

            if (operators)
                pop(operators);
            cout << endl;
        }

        else if (isOperator(c)) {

            int j = i - 1;

            while (j >= 0 && isspace(expr[j])) {
                j--;
            }

            if (
                c == '-' &&
                (
                    j < 0 ||
                    expr[j] == '(' ||
                    isOperator(expr[j])
                    )
                ) {

                string operand = "-";

                i++;

                while (i < expr.length() && isspace(expr[i])) {
                    i++;
                }

                while (
                    i < expr.length() &&
                    (
                        isdigit(expr[i]) ||
                        expr[i] == '.' ||
                        isspace(expr[i])
                        )
                    ) {

                    if (!isspace(expr[i])) {
                        operand += expr[i];
                    }

                    i++;
                }

                i--;

                postfix += operand + " ";
                cout << "  Отрицательное число: "
                    << operand
                    << " -> RPN: "
                    << postfix << endl;

                continue;
            }

            cout << "  Оператор: " << c;

            while (
                operators &&
                operators->value != "(" &&
                (
                    getPriority(operators->value[0]) > getPriority(c)
                    ||
                    (
                        getPriority(operators->value[0]) == getPriority(c)
                        && c != '^'
                        )
                    )
                ) {

                postfix += pop(operators) + " ";
                cout << " -> вытолкнули "
                    << c
                    << ", RPN: "
                    << postfix;
            }

            push(operators, string(1, c));
            cout << " -> поместили в стек" << endl;
        }
    }

    cout << "  Выталкиваем оставшиеся операторы: ";
    while (operators) {

        postfix += pop(operators) + " ";
        cout << " " << postfix;
    }
    cout << endl;

    cout << "RPN: " << postfix << endl;
    return postfix;
}


double evaluateRPN(const string& rpn) {

    Node* values = NULL;

    stringstream ss(rpn);

    string token;

    cout << "\nВычисление RPN:\n";

    while (ss >> token) {

        bool isNumber = true;

        if (token == "-")
            isNumber = false;

        for (size_t i = 0; i < token.length(); i++) {

            if (
                !isdigit(token[i]) &&
                token[i] != '.' &&
                !(i == 0 && token[i] == '-')
                ) {

                isNumber = false;
                break;
            }
        }

        if (isNumber) {

            push(values, token);
            cout << "  Поместили число " << token << " в стек" << endl;
        }

        else if (
            token.length() == 1 &&
            isalpha(token[0])
            ) {

            push(
                values,
                to_string(getVariableValue(token[0]))
            );
            cout << "  Поместили значение " << token[0] << " = " << getVariableValue(token[0]) << " в стек" << endl;
        }

        else if (
            token.length() == 1 &&
            isOperator(token[0])
            ) {

            string sb = pop(values);
            string sa = pop(values);

            if (sb.empty() || sa.empty()) {

                cout << "Ошибка вычисления выражения\n";

                deleteList(values);

                return 0;
            }

            double b = stod(sb);
            double a = stod(sa);

            double result = 0;

            switch (token[0]) {

            case '+':
                result = a + b;
                break;

            case '-':
                result = a - b;
                break;

            case '*':
                result = a * b;
                break;

            case '/':
                result = a / b;
                break;

            case '^':
                result = pow(a, b);
                break;
            }

            push(values, to_string(result));
            cout << "  " << a << " " << token[0] << " " << b << " = " << result << " -> поместили в стек" << endl;
        }
    }

    double result = stod(pop(values));
    cout << "Результат: " << result << endl;

    deleteList(values);

    return result;
}


double evaluateInfix(const string& expr) {

    string rpn = infixToPostfix(expr);

    return evaluateRPN(rpn);
}

string infixToPrefix(const string& expr) {

    string reversed;

    for (int i = expr.length() - 1; i >= 0; i--) {

        char c = expr[i];

        if (c == '(')
            reversed += ')';

        else if (c == ')')
            reversed += '(';

        else {

            if (isdigit(c) || c == '.') {

                string number;

                while (
                    i >= 0 &&
                    (isdigit(expr[i]) || expr[i] == '.')
                    ) {

                    number += expr[i];
                    i--;
                }

                reverse(number.begin(), number.end());

                if (
                    i >= 0 &&
                    expr[i] == '-' &&
                    (
                        i == 0 ||
                        expr[i - 1] == '(' ||
                        isOperator(expr[i - 1])
                        )
                    ) {

                    number = "-" + number;
                    i--;
                }

                reversed += number;
                reversed += ' ';
                i++;
            }

            else {

                reversed += c;
                reversed += ' ';
            }
        }
    }

    cout << "\nПреобразование в PPN:" << endl;
    cout << "  Перевернутое выражение: " << reversed << endl;

    string postfix = infixToPostfix(reversed);

    string tokens[256];

    int count = 0;

    stringstream ss(postfix);

    string token;

    while (ss >> token) {

        tokens[count++] = token;
    }

    string result;

    for (int i = count - 1; i >= 0; i--) {

        result += tokens[i] + " ";
    }

    cout << "PPN: " << result << endl;

    return result;
}


double evaluatePPN(const string& ppn) {

    Node* values = NULL;

    string tokens[256];

    int count = 0;

    stringstream ss(ppn);

    string token;

    while (ss >> token) {

        tokens[count++] = token;
    }

    cout << "\nВычисление PPN:" << endl;

    for (int i = count - 1; i >= 0; i--) {

        token = tokens[i];

        bool isNumber = true;

        if (token == "-")
            isNumber = false;

        for (size_t j = 0; j < token.length(); j++) {

            if (
                !isdigit(token[j]) &&
                token[j] != '.' &&
                !(j == 0 && token[j] == '-')
                ) {

                isNumber = false;
                break;
            }
        }

        if (isNumber) {

            push(values, token);
            cout << "  Поместили число " << token << " в стек" << endl;
        }

        else if (
            token.length() == 1 &&
            isalpha(token[0])
            ) {

            push(
                values,
                to_string(getVariableValue(token[0]))
            );
            cout << "  Поместили значение " << token[0] << " = " << getVariableValue(token[0]) << " в стек" << endl;
        }

        else if (
            token.length() == 1 &&
            isOperator(token[0])
            ) {

            double a = stod(pop(values));
            double b = stod(pop(values));

            double result = 0;

            switch (token[0]) {

            case '+':
                result = a + b;
                break;

            case '-':
                result = a - b;
                break;

            case '*':
                result = a * b;
                break;

            case '/':
                result = a / b;
                break;

            case '^':
                result = pow(a, b);
                break;
            }

            push(values, to_string(result));
            cout << "  " << a << " " << token[0] << " " << b << " = " << result << " -> поместили в стек" << endl;
        }
    }

    double result = stod(pop(values));
    cout << "Результат: " << result << endl;

    deleteList(values);

    return result;
}


int main() {

    setlocale(LC_ALL, "Russian");

    string expression;

    int choice;


    cout << "\nВведите выражение: ";

    getline(cin, expression);

    if (!validateInfix(expression)) {

        cout << "Некорректное выражение\n";

        return 1;
    }

    requestVariables(expression);

    while (true) {
        clearScreen();

        cout << "\n============================\n";
        cout << "1. Преобразовать в RPN\n";
        cout << "2. Преобразовать в PPN\n";
        cout << "3. Вычислить выражение\n";
        cout << "4. Вычислить RPN\n";
        cout << "5. Вычислить PPN\n";
        cout << "6. Новое выражение\n";
        cout << "7. Выход\n";
        cout << "Выбор: ";

        cin >> choice;

        if (choice == 7) break;

        switch (choice) {

        case 1: {

            string rpn = infixToPostfix(expression);

            cout << "\nRPN:\n" << rpn << endl;
            waitForAnyKey();
            break;
        }

        case 2: {

            string ppn = infixToPrefix(expression);

            cout << "\nPPN:\n" << ppn << endl;
            waitForAnyKey();
            break;
        }

        case 3: {

            double result = evaluateInfix(expression);

            cout << "\nРезультат: " << result << endl;
            waitForAnyKey();
            break;
        }

        case 4: {

            string rpn = infixToPostfix(expression);

            double result = evaluateRPN(rpn);

            cout << "\nРезультат RPN: " << result << endl;
            waitForAnyKey();
            break;
        }

        case 5: {

            string ppn = infixToPrefix(expression);

            double result = evaluatePPN(ppn);

            cout << "\nРезультат PPN: " << result << endl;
            waitForAnyKey();
            break;
        }

        case 6: {

            cin.ignore(32767, '\n');

            varCount = 0;

            cout << "Введите выражение: ";

            getline(cin, expression);

            if (!validateInfix(expression)) {

                cout << "Некорректное выражение\n";

                break;
            }

            requestVariables(expression);
            waitForAnyKey();
            break;
        }

        case 7:

            cout << "Выход...\n";
            waitForAnyKey();
            break;

        default:

            cout << "Неверный выбор\n";
            waitForAnyKey();
        }
    }


    return 0;
}