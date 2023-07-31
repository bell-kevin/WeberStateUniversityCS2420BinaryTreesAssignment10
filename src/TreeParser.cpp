// Copyright 2023, Bradley Peterson, Weber State University, all rights reserved. (4/2023)

#include <iostream>
#include <string>
#include <stack>
#include <cmath>

#include "TreeParser.h"

using std::stack;
using std::string;
using std::cout;
using std::cerr;
using std::cin;
using std::endl;
using std::pow;


TreeParser::~TreeParser() {
  clear();
}

void TreeParser::clear() {
  clear(root);
  root = nullptr;
  expression = "";
  position = 0;
  while (!mathStack.empty()) {
    mathStack.pop();
  }
}

void TreeParser::clear(Node* p) {
  if (p) {
    clear(p->left);
    clear(p->right);
    delete p;
  }
}

void TreeParser::processExpression(string& expression) {
  clear();
  if (!expression.empty()) {
    this->expression = expression;
    position = 0;
    root = new Node;
    processExpression(root);
  }
}

void TreeParser::processExpression(Node* p) {
    while (position < expression.length()) {
        char c = expression[position];
        if (c == '(') {
            Node* newNode = new Node;
            p->left = newNode;
            position++;
            processExpression(p->left);
        } else if (isDigit(c)) {
            string number = "";
            while (position < expression.length() && (isDigit(expression[position]) || expression[position] == '.')) {
                number += expression[position++];
            }
            p->data = number;
            return;
        } else if (isOperator(c)) {
            p->data = c;
            Node* newNode = new Node;
            p->right = newNode;
            position++;
            processExpression(p->right);
        } else if (c == ')') {
            position++;
            return;
        } else if (c == ' ') {
            position++;
            continue;
        }
    }
}

double TreeParser::computeAnswer() {
  computeAnswer(root);
  return mathStack.top();
}

void TreeParser::computeAnswer(Node* ptr) {
    if (ptr) {
        computeAnswer(ptr->left);
        computeAnswer(ptr->right);
        if (isDigit(ptr->data[0])) {
            mathStack.push(std::stod(ptr->data));
        } else if (isOperator(ptr->data[0])) {
            double op2 = mathStack.top();
            mathStack.pop();
            double op1 = mathStack.top();
            mathStack.pop();
            double result;
            switch (ptr->data[0]) {
                case '+':
                    result = op1 + op2;
                    break;
                case '-':
                    result = op1 - op2;
                    break;
                case '*':
                    result = op1 * op2;
                    break;
                case '/':
                    result = op1 / op2;
                    break;
                case '^':
                    result = pow(op1, op2);
                    break;
            }
            mathStack.push(result);
        }
    }
}

bool TreeParser::isDigit(char c) const {
  return c >= '0' && c <= '9';
}

bool TreeParser::isOperator(char c) const {
  return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

void TreeParser::inOrderTraversal() const {
  inOrderTraversal(root);
}

void TreeParser::inOrderTraversal(Node* p) const {
  if (p) {
    inOrderTraversal(p->left);
    cout << p->data << " ";
    inOrderTraversal(p->right);
  }
}

void TreeParser::postOrderTraversal() const {
  postOrderTraversal(root);
}

void TreeParser::postOrderTraversal(Node* p) const {
  if (p) {
    postOrderTraversal(p->left);
    postOrderTraversal(p->right);
    cout << p->data << " ";
  }
}
