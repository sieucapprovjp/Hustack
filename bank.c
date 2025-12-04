#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Node{
    char id[8];     // mã khách
    char name[21];  // tên khách
    char level[7];  // hạng
    struct Node *next;
} Node;

// Hàm giải phóng toàn bộ danh sách
Node *freeList(Node *head) {
    Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    return NULL;
}

// Hàm Create: Đơn giản là reset danh sách
Node *create(Node *head) {
    return freeList(head); // Xóa cũ đi để tạo mới
}

// Hàm Insert: Phải chèn vào CUỐI danh sách (Queue)
Node *insert(Node *head, char id[], char name[], char level[]) {
    Node *p = (Node*)malloc(sizeof(Node));
    strcpy(p->id, id);
    strcpy(p->name, name);
    strcpy(p->level, level);
    p->next = NULL; // Node mới luôn trỏ vào NULL vì ở cuối

    if (head == NULL) {
        return p; // Nếu danh sách rỗng, node mới là head
    } else {
        Node *temp = head;
        while (temp->next != NULL) { // Duyệt đến phần tử cuối cùng
            temp = temp->next;
        }
        temp->next = p; // Nối vào đuôi
        return head; // Head không đổi
    }
}

void PrintDS(Node *head) {
    if (head == NULL) {
        printf("EMPTY\n");
        return;
    }
    Node *current = head;
    while (current != NULL) {
        printf("%s %s %s\n", current->id, current->name, current->level);
        current = current->next;
    }
}

// Hàm VIP: Cần trả về Node* vì head có thể thay đổi
Node* VIP(Node *head) {
    // 1. Xử lý phần đầu: Xóa liên tục nếu đầu là VIP
    while (head != NULL && strcmp(head->level, "VIP") == 0) {
        Node *temp = head;
        head = head->next;
        free(temp);
    }
    if (head == NULL) return NULL;
    Node *prev = head;
    Node *current = head->next;
    while (current != NULL) {
        if (strcmp(current->level, "VIP") == 0) {
            prev->next = current->next; // Nối bỏ qua current
            free(current);              // Xóa current
            current = prev->next;       // Cập nhật current mới (prev đứng yên)
        } else {
            prev = current;             // Cả 2 cùng tiến
            current = current->next;
        }
    }
    return head; // Trả về head mới cho main cập nhật
}

void GOLD(Node *head) {
    Node *current = head;
    int countGold = 0;
    while (current != NULL) {
        if (strcmp(current->level, "GOLD") == 0) {
            countGold++;
        }
        // Dòng này phải nằm ngoài if để luôn duyệt tiếp
        current = current->next;
    }

    if (countGold != 0) {
        printf("%d\n", countGold);
    } else {
        printf("NO GOLD\n");
    }
}

// Hàm Serve: Trả về Node* vì head thay đổi
Node* serve(Node *head) {
    if (head == NULL) return NULL;

    Node *temp = head;
    head = head->next;
    free(temp);
    return head;
}

int main() {
    Node *head = NULL; // Biến cục bộ trong main
    char id[8];
    char name[21];
    char level[7], cmd[21];

    while (1) {
        scanf("%s", cmd);
        if (strcmp(cmd, "#") == 0) break;

        else if (strcmp(cmd, "Create") == 0) {
            head = create(head);
        }
        else if (strcmp(cmd, "Insert") == 0) {
            // QUAN TRỌNG: Phải đọc dữ liệu trước khi gọi hàm Insert
            scanf("%s %s %s", id, name, level);
            head = insert(head, id, name, level);
        }
        else if (strcmp(cmd, "Print") == 0) {
            PrintDS(head);
        }
        else if (strcmp(cmd, "Vip") == 0) {
            head = VIP(head); // Cập nhật lại head từ kết quả trả về
        }
        else if (strcmp(cmd, "Gold") == 0) {
            GOLD(head);
        }
        else if (strcmp(cmd, "Serve") == 0) {
            head = serve(head); // Cập nhật lại head từ kết quả trả về
        }
    }
    freeList(head);
    return 0;
}