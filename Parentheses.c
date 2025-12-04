#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Node {
    char value;
    struct Node *next;
} Node;

Node *head = NULL;

Node *makeNode(char c) {
    Node *p = (Node *)malloc(sizeof(Node));
    p->value = c;
    p->next = NULL;
    return p;
}

void push(char c) {
    Node *p = makeNode(c);
    p->next = head;
    head = p;
}

char pop() {
    if (head == NULL) return '\0';
    Node *temp = head;
    head = head->next;
    char result = temp->value;
    free(temp);
    return result;
}

int match(char a, char b) {
    return (a == '(' && b == ')') ||
           (a == '[' && b == ']') ||
           (a == '{' && b == '}');
}

int check(char *str) {
    head = NULL;  // reset stack

    for (int i = 0; i < strlen(str); i++) {
        char c = str[i];
        if (c == '(' || c == '[' || c == '{') {
            push(c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (head == NULL) return 0;
            char o = pop();
            if (!match(o, c)) return 0;
        }
    }

    return head == NULL;
}

int main() {
    char s[1000];
    scanf("%s", s);
    int res = check(s);
    printf("%d", res);
    return 0;
}
