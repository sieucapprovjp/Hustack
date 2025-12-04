//https://hustack.soict.ai/programming-contest/student-view-contest-problem-detail/PROGRAMMING_BASIC/nhp_20241_K1DSLK
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node{
    char msv[6];
    char ten[31];
    int diem;
    struct Node* next;
}Node;
Node *head = NULL;

Node *insert(Node *head,char msv[],char ten[],int diem) {
    Node *p = (Node *)malloc(sizeof(Node));
    strcpy(p -> msv,msv);
    strcpy(p -> ten,ten);
    p -> diem = diem;
    p -> next = head;
    return p;
}

Node* freeList(Node *head) {
    Node *current = head;
    while (current != NULL) {
        next = current -> next;
        free(current);
        current = next;
    }
    return NULL;
}
Node *createList(Node *head) {
    return freeList(head);
}
Node *delete_node(Node *head,char msv[]) {
    if (head == NULL) return NULL;
    Node *current = head;
    Node *prev = NULL;
    if (strcmp(current -> msv,msv)==0) {
        Node *p = current -> next;
        free(current);
        return p;
    }
    while (current != NULL && strcmp(current->msv, msv) != 0) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) return head;
    prev -> next = current -> next;
    free(current);
    return head;
}
void printSV(Node *head) {
    if (head == NULL) {
        printf("EMPTY\n");
        return;
    }
    Node *current = head;
    while (current != NULL) {
        printf("%s %s %d\n",current->msv,current->ten,current->diem);
        current = current -> next;
    }
}
void Max(Node *head) {
    if (head == NULL) {
        printf("EMPTY\n");
        return;
    }
    int maxDiem = head -> diem;
    Node* current = head -> next;
    while (current != NULL) {
        if (current -> diem > maxDiem) {
            maxDiem = current -> diem;
        }
        current =  current -> next;
    }
    printf("%d\n",maxDiem);
}
void average(Node *head) {
    if (head == NULL) {
        printf("EMPTY\n");
        return;
    }
    int tongDiem = 0,count =0;
    Node *current = head;
    while (current != NULL) {
        count++;
        tongDiem += current -> diem;
        current = current -> next;
    }
    float trungBinh = (float)tongDiem / count;
    printf("%.2f\n",trungBinh);
}

int main() {
    Node *head = NULL;
    char cmd[20];
    char msv[6],ten[31];
    int diem;
    while (1) {
        scanf("%s",cmd);
        if (strcmp(cmd,"*")==0) break;
        else if (strcmp(cmd,"createList")==0) {
            head = createList(head);
        }
        else if (strcmp(cmd,"Insert")==0) {
            scanf("%s %s %d",msv,ten,&diem);
            head = insert(head,msv,ten,diem);
        }
        else if (strcmp(cmd,"Delete")==0) {
            scanf("%s",msv);
            head = delete_node(head,msv);
        }
        else if (strcmp(cmd,"Print")==0) {
            printSV(head);
        }
        else if (strcmp(cmd,"Max")==0) {
            Max(head);
        }
        else if (strcmp(cmd,"Avg")==0) {
            average(head);
        }
    }
    head = freeList(head);
    return 0;
}