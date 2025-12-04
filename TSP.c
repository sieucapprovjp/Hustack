#include <stdio.h>
#include <limits.h> // Để dùng INT_MAX

#define MAX 20
// Biến toàn cục
int n;                          // Số thành phố
int C[MAX][MAX];                // Ma trận chi phí
int X[MAX];                     // Lưu đường đi hiện tại (X[1], X[2], ...)
int X_opt[MAX];                 // Lưu đường đi tốt nhất (kỷ lục)
int visited[MAX];               // Đánh dấu thành phố đã thăm
int f_current = 0;              // Chi phí hiện tại
int f_best = INT_MAX;           // Chi phí tốt nhất (kỷ lục), ban đầu là vô cùng
int c_min = INT_MAX;            // Chi phí cạnh nhỏ nhất trong toàn bộ ma trận
// Hàm cập nhật kỷ lục
void updateBest() {
    int total_cost = f_current + C[X[n]][1]; // Cộng thêm chi phí quay về thành phố 1
    if (total_cost < f_best) {
        f_best = total_cost;
        for (int i = 1; i <= n; i++) {
            X_opt[i] = X[i];
        }
    }
}
// Hàm quay lui - Nhánh và Cận
// k: Đang xét thành phố thứ k trong hành trình
void Try(int k) {
    // Duyệt qua các thành phố i có thể đến (từ 2 đến n, vì 1 là xuất phát)
    for (int i = 2; i <= n; i++) {
        if (!visited[i]) {
            int cost = C[X[k-1]][i];
            // --- ĐÁNH GIÁ CẬN (BRANCH AND BOUND) ---
            // Ước lượng: Nếu đi tiếp theo nhánh này, chi phí thấp nhất có thể đạt được là bao nhiêu?
            // Số cạnh còn lại phải đi: (n - k) cạnh để thăm hết các tp còn lại + 1 cạnh quay về.
            // Tổng cộng: n - k + 1 cạnh.
            if (f_current + cost + (n - k + 1) * c_min < f_best) {
                // 1. Ghi nhận phương án
                X[k] = i;
                visited[i] = 1;
                f_current += cost;

                // 2. Kiểm tra đích hoặc đệ quy
                if (k == n) {
                    // Nếu đã đi hết n thành phố, kiểm tra đường quay về 1
                    // Phải có đường đi từ X[n] về 1 (C[X[n]][1] > 0 nếu đề bài yêu cầu chặt chẽ)
                     if (f_current + C[X[n]][1] < f_best) {
                        updateBest();
                     }
                } else {
                    Try(k + 1);
                }

                // 3. Backtrack (Trả lại trạng thái cũ)
                visited[i] = 0;
                f_current -= cost;
            }
            // Ngược lại: Nếu cận dưới >= f_best, vòng lặp tự động bỏ qua (Cắt tỉa nhánh)
        }
    }
}

int main() {
    // 1. Nhập dữ liệu
    // Ví dụ nhập:
    // 4
    // 0 20 42 25
    // 20 0 30 34
    // 42 30 0 10
    // 25 34 10 0
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            scanf("%d", &C[i][j]);
            // Tìm c_min (bỏ qua đường chéo chính = 0)
            if (i != j && C[i][j] < c_min) {
                c_min = C[i][j];
            }
        }
    }

    // 2. Khởi tạo
    // Luôn bắt đầu từ thành phố 1
    X[1] = 1;
    visited[1] = 1;
    // Các thành phố khác chưa thăm
    for (int i = 2; i <= n; i++) visited[i] = 0;
    // 3. Chạy thuật toán
    Try(2); // Bắt đầu tìm thành phố thứ 2
    // 4. In kết quả
    if (f_best == INT_MAX) {
        printf("No solution\n");
    } else {
        printf("%d\n", f_best);
        printf("Hanh trinh: ");
        for (int i = 1; i <= n; i++) {
            printf("%d -> ", X_opt[i]);
        }
        printf("1\n"); // Quay về 1
    }
    return 0;
}