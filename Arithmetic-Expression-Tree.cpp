
#include <iostream>
#include <string.h>
#include <cctype>

using namespace std;

class Node {
public:
    char value[20];
    Node* right;
    Node* left;

    Node(char value[20], Node* left, Node* right) {
        strcpy(this->value, value);
        this->left = left;
        this->right = right;

        for (int i = 0; i < 100; i++) {
            nodes[i] = NULL;
        }
    }

    Node* nodes[100];

    void visit(Node* node);
};

void shift(int index, char value[20]) {
    int j;

    // Shift the characters one position to the left.
    for (j = index; value[j] != '\0'; j++) {
        value[j] = value[j + 1];
    }
}

class Algebra {
public:
    bool process(Node* root, int& nodeIndex, Node* treeRoot) {
        char leftValue[20] = {0};
        char rightValue[20] = {0};

        int i, j, k;
        int parenthesesLevel = 0;
        int operatorIndex = -1;

        // Check whether the expression starts with an opening parenthesis.
        while (root->value[0] == '(') {
            parenthesesLevel = 0;

            for (i = 0; root->value[i] != '\0'; i++) {
                if (root->value[i] == '(') {
                    parenthesesLevel++;
                }
                else if (root->value[i] == ')') {
                    parenthesesLevel--;
                }

                if (parenthesesLevel == 0) {
                    break;
                }
            }

            // Remove surrounding parentheses when they enclose the entire expression.
            if (i == strlen(root->value) - 1) {
                shift(i, root->value);
                shift(0, root->value);
            }
            else {
                break;
            }
        }

        // Search for addition or subtraction operators outside parentheses.
        parenthesesLevel = 0;

        for (i = 0; root->value[i] != '\0'; i++) {

            if (root->value[i] == '(') {
                parenthesesLevel++;
            }
            else if (root->value[i] == ')') {
                parenthesesLevel--;
            }

            if (parenthesesLevel == 0 &&
                (root->value[i] == '+' || root->value[i] == '-')) {

                operatorIndex = i;
            }
        }

        // Search for multiplication or division if no lower-precedence operator exists.
        if (operatorIndex == -1) {
            parenthesesLevel = 0;

            for (i = 0; root->value[i] != '\0'; i++) {

                if (root->value[i] == '(') {
                    parenthesesLevel++;
                }
                else if (root->value[i] == ')') {
                    parenthesesLevel--;
                }

                if (parenthesesLevel == 0 &&
                    (root->value[i] == '*' || root->value[i] == '/')) {

                    operatorIndex = i;
                }
            }
        }

        // Return if the expression contains no arithmetic operator.
        if (operatorIndex == -1) {
            return true;
        }

        // Check whether both sides of the operator contain an expression.
        if (operatorIndex == 0 ||
            root->value[operatorIndex + 1] == '\0') {
            return false;
        }

        // Store the expression on the right side of the operator.
        for (i = operatorIndex + 1, k = 0;
             root->value[i] != '\0';
             i++, k++) {
            rightValue[k] = root->value[i];
        }

        rightValue[k] = '\0';

        // Store the expression on the left side of the operator.
        for (i = 0; i < operatorIndex; i++) {
            leftValue[i] = root->value[i];
        }

        leftValue[i] = '\0';

        // Check the available space in the node array.
        if (nodeIndex + 2 >= 100) {
            return false;
        }

        // Store the operator in the current node.
        root->value[0] = root->value[operatorIndex];
        root->value[1] = '\0';

        // Create the left and right child nodes.
        Node* leftNode = new Node(leftValue, NULL, NULL);
        treeRoot->nodes[nodeIndex] = leftNode;
        nodeIndex++;

        Node* rightNode = new Node(rightValue, NULL, NULL);
        treeRoot->nodes[nodeIndex] = rightNode;
        nodeIndex++;

        treeRoot->nodes[nodeIndex] = NULL;

        root->left = leftNode;
        root->right = rightNode;

        return true;
    }
};

void Node::visit(Node* node) {
    if (node != NULL) {
        cout << node->value << ",";
        visit(node->left);
        visit(node->right);
    }
}

// Check whether the parentheses are properly matched.
bool checkParentheses(char expression[]) {
    int parenthesesLevel = 0;

    for (int i = 0; expression[i] != '\0'; i++) {
        if (expression[i] == '(') {
            parenthesesLevel++;
        }
        else if (expression[i] == ')') {
            parenthesesLevel--;

            if (parenthesesLevel < 0) {
                return false;
            }
        }
    }

    return parenthesesLevel == 0;
}

// Check whether the expression contains valid characters.
bool checkExpression(char expression[]) {
    if (strlen(expression) == 0) {
        return false;
    }

    for (int i = 0; expression[i] != '\0'; i++) {
        if (!isalnum(static_cast<unsigned char>(expression[i])) &&
            expression[i] != '+' &&
            expression[i] != '-' &&
            expression[i] != '*' &&
            expression[i] != '/' &&
            expression[i] != '(' &&
            expression[i] != ')') {
            return false;
        }
    }

    return checkParentheses(expression);
}

// Release all dynamically allocated tree nodes.
void destroyTree(Node* node) {
    if (node != NULL) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

int main() {
    char value[20];
    int i, nodeIndex = 0, nextNodeIndex = 0;

    cout << "========== ARITHMETIC EXPRESSION TREE ==========" << endl;
    cout << "Enter an arithmetic expression (maximum 19 characters): ";

    cin.width(20);
    cin >> value;

    if (cin.fail()) {
        cout << "\nError: The expression is too long." << endl;
        return 1;
    }

    if (!checkExpression(value)) {
        cout << "\nError: Invalid expression or unmatched parentheses." << endl;
        return 1;
    }

    Node* root;
    Node* currentNode;

    Algebra expressionProcessor;

    root = new Node(value, NULL, NULL);

    // Process the root node.
    if (!expressionProcessor.process(root, nextNodeIndex, root)) {
        cout << "\nError: Unable to process the expression." << endl;
        destroyTree(root);
        return 1;
    }

    // Process the remaining nodes to construct the expression tree.
    for (i = 0; root->nodes[i] != NULL; i++) {

        currentNode = root->nodes[i];

        if (strlen(currentNode->value) != 1) {

            nodeIndex = nextNodeIndex;

            if (!expressionProcessor.process(currentNode, nextNodeIndex, root)) {
                cout << "\nError: Unable to construct the expression tree." << endl;
                destroyTree(root);
                return 1;
            }
        }
    }

    cout << "\nExpression Tree (Preorder Traversal):" << endl;
    root->visit(root);
    cout << endl;

    destroyTree(root);

    return 0;
}
