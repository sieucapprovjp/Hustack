#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

Node *head = NULL;

Node *makeNode(int v) {
    Node *p = (Node *)malloc(sizeof(Node));
    p->value = v;
    p->next = NULL;
    return p;
}

Node *find(Node *head, int v) {
    Node *current = head;
    while (current != NULL) {
        if (current->value == v) return current;
        current = current->next;
    }
    return NULL;
}

Node *addFirst(Node *head, int v) {
    if (find(head, v) != NULL) return head; // avoid duplicates
    Node *p = makeNode(v);
    p->next = head;
    return p;
}

Node *addLast(Node *head, int v) {
    if (find(head, v) != NULL) return head;

    Node *p = makeNode(v);
    if (head == NULL) return p;

    Node *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = p;
    return head;
}

/* Correct addAfter(u, v): Insert u after value v */
Node *addAfter(Node *head, int u, int v) {
    if (find(head, u) != NULL) return head; // avoid duplicates

    Node *pos = find(head, v); // find the node containing v
    if (pos == NULL) return head; // v not found → do nothing
    Node *p = makeNode(u);
    p->next = pos->next;
    pos->next = p;
    return head;
}

/* Correct addBefore(u, v): Insert u before value v */
Node *addBefore(Node *head, int u, int v) {
    if (find(head, u) != NULL) return head; // avoid duplicates

    /* Insert before head */
    if (head != NULL && head->value == v) {
        Node *p = makeNode(u);
        p->next = head;
        return p;
    }

    Node *current = head;
    Node *prev = NULL;

    while (current != NULL) {
        if (current->value == v) {
            Node *p = makeNode(u);
            p->next = current;
            prev->next = p;
            return head;
        }
        prev = current;
        current = current->next;
    }

    return head; // v not found
}

Node *remove_node(Node *head, int k) {
    if (head == NULL) return NULL;

    if (head->value == k) {
        Node *temp = head;
        head = head->next;
        free(temp);
        return head;
    }

    Node *current = head;
    while (current->next != NULL) {
        if (current->next->value == k) {
            Node *temp = current->next;
            current->next = temp->next;
            free(temp);
            return head;
        }
        current = current->next;
    }
    return head;
}

Node *reverse(Node *head) {
    Node *current = head;
    Node *prev = NULL;
    Node *next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

void printList(Node *head) {
    Node *current = head;
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}

Node *freeNode(Node *head) {
    while (head != NULL) {
        Node *current = head;
        head = head->next;
        free(current);
    }
    return NULL;
}

int main() {
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        int val;
        scanf("%d", &val);
        head = addLast(head, val);
    }

    char cmd[20];
    while (1) {
        scanf("%s", cmd);
        if (strcmp(cmd, "#") == 0) break;

        if (strcmp(cmd, "addlast") == 0) {
            int v;
            scanf("%d", &v);
            head = addLast(head, v);
        }
        else if (strcmp(cmd, "addfirst") == 0) {
            int v;
            scanf("%d", &v);
            head = addFirst(head, v);
        }
        else if (strcmp(cmd, "addafter") == 0) {
            int u, v;
            scanf("%d %d", &u, &v);
            head = addAfter(head, u, v);
        }
        else if (strcmp(cmd, "addbefore") == 0) {
            int u, v;
            scanf("%d %d", &u, &v);
            head = addBefore(head, u, v);
        }
        else if (strcmp(cmd, "remove") == 0) {
            int v;
            scanf("%d", &v);
            head = remove_node(head, v);
        }
        else if (strcmp(cmd, "reverse") == 0) {
            head = reverse(head);
        }
    }
    printList(head);
    freeNode(head);
    return 0;
}
