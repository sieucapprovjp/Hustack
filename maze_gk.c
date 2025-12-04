#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define Max 1000

typedef struct Node {
    int row,col;
    int step;
    struct Node *next;
    struct Node *parent;
}Node;

Node *head = NULL;
Node *tail = NULL;

Node *makeNode(int r,int c,int step,Node *parent) {
    Node *p = (Node*)malloc(sizeof(Node));
    p -> row = r;
    p-> col = c;
    p-> step = step;
    p -> next = NULL;
    p -> parent = parent;
    return p;
}

void Push(Node *p) {
    if (head == NULL) head = tail = p;
    else {
        p = tail -> next;
        tail = p;
    }
}
Node* Pop() {
    if (head == NULL) return NULL;
    Node *p = head;
    head = head -> next;
    if (head == NULL) tail = NULL;
    return p;
}

int visited[Max][Max];
int n,m,r0,c0,r1,c1;
int A[Max][Max];
int dr[4] = {1,-1,0,0};
int dc[4] = {0,0,1,-1};
Node *target = NULL;

int legal(int r,int c) {
    if (r < 0|| r>= n ||c <0 || c>= m ) return 0;
    return (A[r][c]==0 && visited[r][c]==0);
}
void solve() {
    memset(visited,0,sizeof(visited));
    Node *start = makeNode(r0,c0,0,NULL);
    Push(start);
    visited[r0][c0] =1;
    while ( head != NULL) {
        Node *p = Pop();
        for (int i=0;i<4;i++) {
            int nr = p-> row +dr[i];
            int nc = p->col +dc[i];
            if (legal(nr,nc)) {
                visited[nr][nc] =1;
                Node *np = makeNode(nr,nc,p->step+1,p);
                if (nr == r1 && nc == c1) {
                    target =np;
                    return;
                }
                Push(np);
            }
        }
    }
}

void printResult() {
    if (target == NULL) {
        printf("-1\n");
    }
    else {
        printf("%d\n",target -> step);
    }
}
void super_scanf() {
    scanf("%d %d %d %d %d %d",&n,&m,&r0,&c0,&r1,&c1);
    r0--;
    c0--;
    r1--;
    c1--;
    for (int i=0;i<n;i++) {
        for (int j=0;j<m;j++) {
            scanf("%d",&A[i][j]);
        }
    }
}
int main() {
    super_scanf();
    solve();
    printResult();
    return 0;
}