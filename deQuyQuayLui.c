#include <stdio.h>

// Định nghĩa cấu trúc lưu thông tin cuộc họp
typedef struct {
    int start;          // Giờ bắt đầu
    int end;            // Giờ kết thúc
    int num_allowed;    // Số lượng phòng khả dụng
    int allowed_rooms[10]; // Danh sách ID các phòng khả dụng
} Meeting;

int N, M; // N: Số phòng, M: Số cuộc họp
Meeting meetings[20]; // Mảng lưu các cuộc họp (tối đa 20)
int schedule[10][24]; // Bảng lịch: schedule[phòng][giờ]. 0 là trống, 1 là bận.

// Hàm kiểm tra xem phòng 'room_id' có trống từ giờ 'start' đến 'end' không
int is_available(int room_id, int start, int end) {
    for (int t = start; t < end; t++) {
        if (schedule[room_id][t] == 1) {
            return 0; // Không trống
        }
    }
    return 1; // Trống
}

// Hàm cập nhật trạng thái phòng (status: 1 là đặt phòng, 0 là hủy đặt/trả phòng)
void set_room_status(int room_id, int start, int end, int status) {
    for (int t = start; t < end; t++) {
        schedule[room_id][t] = status;
    }
}

// Hàm đệ quy quay lui để tìm số giải pháp
long long solve(int meeting_idx) {
    // Nếu đã xét hết tất cả các cuộc họp (từ 0 đến M-1)
    if (meeting_idx == M) {
        return 1; // Tìm thấy 1 cách sắp xếp hợp lệ
    }

    long long count = 0;
    Meeting current = meetings[meeting_idx];

    // Duyệt qua tất cả các phòng mà cuộc họp này được phép tổ chức
    for (int i = 0; i < current.num_allowed; i++) {
        int room = current.allowed_rooms[i];

        // Kiểm tra xem phòng có bị trùng giờ với các cuộc họp trước đó không
        if (is_available(room, current.start, current.end)) {

            // THỬ: Đánh dấu phòng này bận
            set_room_status(room, current.start, current.end, 1);

            // ĐỆ QUY: Xét cuộc họp tiếp theo
            count += solve(meeting_idx + 1);

            // QUAY LUI: Trả lại trạng thái phòng trống để thử phòng khác
            set_room_status(room, current.start, current.end, 0);
        }
    }

    return count;
}

int main() {
    // 1. Nhập dữ liệu
    if (scanf("%d %d", &N, &M) != 2) return 0;

    for (int i = 0; i < M; i++) {
        scanf("%d %d %d", &meetings[i].start, &meetings[i].end, &meetings[i].num_allowed);
        for (int j = 0; j < meetings[i].num_allowed; j++) {
            scanf("%d", &meetings[i].allowed_rooms[j]);
        }
    }

    // 2. Khởi tạo lịch trống
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < 24; j++) {
            schedule[i][j] = 0;
        }
    }

    // 3. Giải và in kết quả
    long long result = solve(0);
    printf("%lld\n", result);

    return 0;
}