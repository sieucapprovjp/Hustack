#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
}Node;

Node *head = NULL;
Node *tail = NULL;

Node *makeNode(int v) {
    Node *p = (Node*)malloc(sizeof(Node));
    p -> value = v;
    p -> next =NULL;
    return p;
}
void push(int v) {
    Node *p = makeNode(v);
    if (head == NULL) {
        head = tail = p;
    }
    else {
        tail -> next =p;
        tail =p;
    }
}
void pop() {
    if (head == NULL) {
        printf("NULL\n");
        return;
    }
    Node *temp = head;
    printf("%d\n", temp->value);
    head = head->next;
    if (head == NULL) tail = NULL;
    free(temp);
}
Node *freeNode(Node *head) {
    while (head != NULL) {
        Node *current = head;
        head = head -> next;
        free(current);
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
            push(u);
        }
        else if (strcmp(cmd,"POP")==0) {
            pop();
        }
    }
    freeNode(head);
    return 0;
}
