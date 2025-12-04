#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Node {
    int value;
    struct Node *next;
}Node;

Node *head = NULL;

Node *makeNode(int v) {
    Node *p = (Node*)malloc(sizeof(Node));
    p -> value = v;
    p -> next = NULL;
    return p;
}
Node *push(Node *head,int v) {
    Node *p = makeNode(v);
    if (head == NULL) return p;
    else {
        p -> next = head;
        head = p;
        return p;
    }
}
void pop() {
    if (head == NULL) {
        printf("NULL\n");
        return;
    }
    Node *p = head;
    printf("%d\n",p->value);
    head = head -> next;
    free(p);
}

int top(Node *head) {
    return head->value;
}
bool isEmpty(Node *head) {
    if (head == NULL) return true;
    return false;
}

Node *freeNode(Node *head) {
    while (head != NULL) {
        Node *temp = head;
        head = head -> next;
        free(temp);
    }
    return NULL;
}
int main() {
    char cmd[20];
    while (1) {
        scanf("%s",cmd);
        if (strcmp(cmd,"#")==0) {
            break;
        }
        else if (strcmp(cmd,"PUSH")==0) {
            int u;
            scanf("%d",&u);
            head = push(head,u);
        }
        else if (strcmp(cmd,"POP")==0) {
            pop();
        }
    }
    freeNode(head);
    return 0;
}
