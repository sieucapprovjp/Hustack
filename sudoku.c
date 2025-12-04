#include<stdio.h>

int x[9][9];
int dem = 0;

int check(int r, int c, int v){
    // Kiểm tra hàng
    for (int j = 0; j <= 8; j++)
        if(x[r][j] == v) return 0;
    // Kiểm tra cột
    for (int i = 0; i <= 8; i++)
        if(x[i][c] == v) return 0;
    // Kiểm tra khối 3x3
    int rStart = (r/3)*3;
    int cStart = (c/3)*3;
    for(int i=rStart; i<rStart+3; i++)
        for(int j=cStart; j<cStart+3; j++)
            if (x[i][j] == v) return 0;
    return 1;
}

void Try(int r, int c){
    // Nếu duyệt qua hàng 8 (tức r=9) nghĩa là đã điền xong cả bảng
    if(r == 9){
        dem++;
        return;
    }
    // Nếu duyệt hết cột (c=9) thì chuyển xuống hàng tiếp theo (r+1, c=0)
    if(c == 9){
        Try(r + 1, 0);
        return;
    }
    // Nếu ô đã có số sẵn (khác 0) thì bỏ qua, đi tiếp ô sau
    if(x[r][c] != 0) {
        Try(r, c+1);
    }
    else {
        // Thử điền các số từ 1 đến 9
        for(int v = 1; v <= 9; v++){
            if(check(r, c, v)){
                x[r][c] = v;    // Điền thử
                Try(r, c+1);    // Đệ quy
                x[r][c] = 0;    // Quay lui (trả lại ô trống)
            }
        }
    }
}

int main() {
    // Nhập dữ liệu
    for (int i = 0; i <= 8; i++)
        for (int j = 0; j <= 8; j++)
            scanf("%d", &x[i][j]);

    Try(0,0);
    // Chỉ in ra số lượng nghiệm tìm được
    printf("%d", dem);
    return 0;
}