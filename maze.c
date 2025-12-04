#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define Max 1000

typedef struct Node {
    int row, col;
    int step;
    struct Node *next;
    struct Node *parent;
} Node;

Node *head = NULL;
Node *tail = NULL;

Node *makeNode(int row, int col, int step, Node *parent) {
    Node *p = (Node*)malloc(sizeof(Node));
    p->row = row;
    p->col = col;
    p->step = step;
    p->next = NULL;
    p->parent = parent;
    return p;
}

void Push(Node *p) {
    if (head == NULL) {
        head = tail = p;
    } else {
        tail->next = p;
        tail = p;
    }
}

Node *pop() {
    if (head == NULL) return NULL;
    Node *p = head;
    head = head->next;
    if (head == NULL) tail = NULL;
    return p;
}

int visited[Max][Max];
int A[Max][Max];
int r0, c0, n, m;
int dr[4] = {1, -1, 0, 0};
int dc[4] = {0, 0, 1, -1};
Node *target = NULL;

/*
❌ LỖI CỦA BẠN:
legal() truy cập A[r][c] mà không kiểm tra r,c có nằm trong biên → crash.

✔️ Sửa: kiểm tra biên trước.
*/
int legal(int r, int c) {
    if (r < 0 || r >= n || c < 0 || c >= m) return 0;
    return (A[r][c] == 0 && visited[r][c] == 0);
}

/*
❌ LỖI CỦA BẠN:
isTarget() dùng điều kiện 1-based (r<1) nhưng mảng 0-based.
Điều này khiến BFS phát hiện biên sai và có thể truy cập A[-1], A[n], gây crash.

✔️ Sửa: kiểm tra đúng biên 0-based.
*/
int isOutside(int r, int c) {
    return (r < 0 || r >= n || c < 0 || c >= m);
}

void solve() {
    memset(visited, 0, sizeof(visited));
    Node *start = makeNode(r0, c0, 0, NULL);
    Push(start);
    visited[r0][c0] = 1;

    while (head != NULL) {
        Node *p = pop();
        if (p == NULL) continue;

        for (int i = 0; i < 4; i++) {
            int nr = p->row + dr[i];
            int nc = p->col + dc[i];

            // Nếu ra ngoài lưới → đã escape.
            if (isOutside(nr, nc)) {
                target = makeNode(nr, nc, p->step + 1, p);
                return;    // ✔️ Thoát BFS ngay (bạn chỉ break được vòng FOR)
            }

            if (legal(nr, nc)) {
                visited[nr][nc] = 1;
                Node *np = makeNode(nr, nc, p->step + 1, p);
                Push(np);
            }
        }
    }
}

/*
❌ LỖI CỦA BẠN:
if (target != NULL) printf("NOT FOUND")
→ Điều kiện bị đảo ngược hoàn toàn.

✔️ Sửa: target == NULL → NOT FOUND.
*/
void printPath() {
    if (target == NULL) {
        printf("-1\n");
        return;
    }
    Node *stack[Max];
    int sz = 0;
    Node *p = target;

    while (p != NULL) {
        stack[sz++] = p;
        p = p->parent;
    }
    printf("%d\n", target->step); // so buoc
}

int main() {
    scanf("%d %d %d %d", &n, &m, &r0, &c0);

    /*
    ❌ Rất có thể input r0,c0 là 1-based (1..n)
    nhưng bạn dùng trực tiếp làm index 0-based → sai.

    ✔️ Sửa: trừ 1 để đưa về 0-based.
    */
    r0--;
    c0--;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &A[i][j]);
        }
    }
    solve();
    printPath();
    return 0;
}
