/* Một nhân viên có các thành phần sau:
1. Mã nhân viên. (Lưu ý mã nhân viên không được trùng)
2. Họ tên nhân viên.
3. Ngày tháng năm sinh.
4. Email.
5. Số điện thoại.
6. Số ngày công làm việc trong tháng.
7. Lương ngày.
8. Thực lĩnh = số ngày công x lương ngày.
Sử dụng mảng hoặc con trỏ viết chương trình bằng ngôn ngữ lập trình C++ thực
hiện quản lý danh sách nhân viên theo các chức năng sau:
1. Nhập danh sách nhân viên từ bàn phím, rồi ghi ra file DSNV.txt
2. Đọc danh sách nhân viên từ file DSNV.txt rồi xuất danh sách nhân viên ra
màn hình.
3. Tìm thông tin nhân viên theo mã nhân viên rồi xuất thông tin nhân viên đó
ra màn hình.
4. Tìm thông tin nhân viên theo tên nhân viên ( không phân biệt hoa thường),
rồi xuất thông tin nhân viên đó ra màn hình.
5. Xuất danh sách nhân viên có thực lĩnh thấp nhất ra màn hình.
6. Sắp xếp danh sách nhân viên giảm dần theo thực lĩnh rồi ghi ra file
DSNV_SAPXEP.txt
7. Xóa 1 nhân viên theo mã rồi ghi danh sách đó ra file DSNV_XOA.txt
8. Thêm mới 1 nhân viên theo mã rồi ghi danh sách đó ra file
DSNV_THEM.txt
9. Sửa thông tin 1 nhân viên theo mã rồi ghi danh sách đó ra file
DSNV_SUA.txt */
// chuyển hết về tiếng việt không dấu
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <regex>
using namespace std;
struct NgaySinh
{
    int Ngay;
    int Thang;
    int Nam;
    bool NgayHopLe() const // kiểm tra ngày tháng năm hợp lệ
    {
        if (Thang < 1 || Thang > 12)
            return false;
        if (Ngay < 1 || Ngay > 31)
            return false;
        if (Nam < 1900 || Nam > 2100)
            return false;
        if (Thang == 2)
        {
            bool namNhuan = (Nam % 4 == 0 && Nam % 100 != 0) || (Nam % 400 == 0);
            return Ngay <= (namNhuan ? 29 : 28);
        }
        if (Thang == 4 || Thang == 6 || Thang == 9 || Thang == 11)
        {
            return Ngay < 31;
        }
        return true;
    }
    string ngaySinh() const // định dạng kiểu ngày/tháng/năm
    {
        return to_string(Ngay) + "/" + to_string(Thang) + "/" + to_string(Nam);
    }
};
struct NhanVien
{
    string maNV;
    bool KTtrungma(const NhanVien *ds, int n, const string &ma)
    {
        for (int i = 0; i < n; i++)
        {
            if (ds[i].maNV == ma)
                return true;
        }
        return false;
    }
    string HoTen;
    NgaySinh ngaysinh;
    string Email;
    bool KiemTraEmail(const string &email) // kiểm tra định dạng email bằng regex
    {
        const regex pattern("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
        return regex_match(email, pattern);
    }
    string sdt;
    bool KiemTraSDT(const string &sdt) // tương tự bên trên
    {
        const regex pattern("^(\\+84|0)(3[2-9]|5[2|6|8]|7[0|6-9]|8[1-9]|9[0-4|6-9])[0-9]{7}$");
        return regex_match(sdt, pattern);
    }
    int SoNgayCong;
    double LuongNgay;
    double ThucLinh;
};
string toLower(string s) // chuyển chuỗi về chữ thường
{
    for (char &c : s)
    {
        c = tolower((unsigned char)c);
    }
    return s;
}
void trimSpaces(string &s) //hàm xử lí khoảng trống dấu cách ở đàu, cuối và giữa chuỗi, trừ xuống dòng, khi nhập dữ liệu
{
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos || end == string::npos)
    {
        s = "";
    }
    else
    {
        s = s.substr(start, end - start + 1);
    }
    size_t pos;
    while ((pos = s.find("  ")) != string::npos)
    {
        s.replace(pos, 2, " ");
    }
}
void NhapDSNV(NhanVien *ds, int &n)
{
    cin.ignore();
    for (int i = 0; i < n; i++)
    {
        cout << "--Nhap thong tin nhan vien thu " << i + 1;
        cout << "Ma nhan vien: ";
        getline(cin, ds[i].maNV);
        while (!ds[i].KTtrungma(ds, n, ds[i].maNV))
        {
            cout << "Ma nhan vien da ton tai. Vui long nhap lai: ";
            getline(cin, ds[i].maNV);
        }
        cout << "Ho ten: ";
        getline(cin, ds[i].HoTen);
        ds[i].HoTen = toLower(ds[i].HoTen);
        trimSpaces(ds[i].HoTen);
        cout << "Ngay sinh (dd/mm/yyyy): ";
        while (true)
        {
            char slash1, slash2;
            cin >> ds[i].ngaysinh.Ngay >> slash1 >> ds[i].ngaysinh.Thang >> slash2 >> ds[i].ngaysinh.Nam;
            if (cin.fail() || slash1 != '/' || slash2 != '/' || !ds[i].ngaysinh.NgayHopLe())
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Ngay sinh khong hop le. Vui long nhap lai (dd/mm/yyyy): ";
                continue;
            }
            cin.ignore();
            break;
        }
        cout << "Email: ";
        getline(cin, ds[i].Email);
        while (!ds[i].KiemTraEmail(ds[i].Email))
        {
            cout << "Email khong hop le. Vui long nhap lai: ";
            getline(cin, ds[i].Email);
        }
        cout << "So dien thoai: ";
        getline(cin, ds[i].sdt);
        while (!ds[i].KiemTraSDT(ds[i].sdt))
        {
            cout << "So dien thoai khong hop le. Vui long nhap lai: ";
            getline(cin, ds[i].sdt);
        }
        cout << "So ngay cong: ";
        while (!(cin >> ds[i].SoNgayCong) || ds[i].SoNgayCong < 0)
        {
            cout << "Gia tri khong hop le. Nhap lai so ngay cong: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Luong ngay: ";
        while (!(cin >> ds[i].LuongNgay) || ds[i].LuongNgay < 0)
        {
            cout << "Gia tri khong hop le. Nhap lai luong ngay: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        ds[i].ThucLinh = ds[i].LuongNgay * ds[i].SoNgayCong;
        cin.ignore();
    }
}
void GhiFile(NhanVien *ds, int n)
{
    ofstream file("DSNV.txt");
    if (!file.is_open())
    {
        cerr << "Khong the mo file de ghi!" << endl;
        return;
    }
    file << "DANH SACH NHAN VIEN\n";
    for (int i = 0; i < n; i++)
    {
        file << "Ma nhan vien: " << ds[i].maNV << endl;
        file << "Ho ten: " << ds[i].HoTen << endl;
        file << "Ngay sinh: " << ds[i].ngaysinh.ngaySinh() << endl;
        file << "Email: " << ds[i].Email << endl;
        file << "So dien thoai: " << ds[i].sdt << endl;
        file << "So ngay cong: " << ds[i].SoNgayCong << endl;
        file << "Luong ngay: " << ds[i].LuongNgay << endl;
        file << "Thuc linh: " << ds[i].ThucLinh << endl;
        file << "--------------------------" << endl;
    }
    file.close();
}
int main()
{
    int n;
    cout << "--Nhap so luong nhan vien: " << "--\n";
    while (!(cin >> n) || n <= 0)
    {
        cout << "Gia tri khong hop le. Vui long nhap lai so luong nhan vien: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    NhanVien *ds = new NhanVien[n];
    NhapDSNV(ds, n);
    GhiFile(ds, n);
    delete[] ds;
    return 0;
};