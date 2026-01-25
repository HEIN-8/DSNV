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
#include <iostream>
#include <algorithm>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>
using namespace std;
struct NgaySinh
{
    int Ngay;
    int Thang;
    int Nam;
    bool NgayHopLe() const
    {
        if (Thang < 1 || Thang > 12)
            return false;
        if (Ngay < 1 || Ngay > 31)
            return false;
        if (Nam < 1900 || Nam > 2026)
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
    string ngaySinh() const
    {
        return to_string(Ngay) + "/" + to_string(Thang) + "/" + to_string(Nam);
    }
};
struct NhanVien
{
    string maNV;
    string HoTen;
    NgaySinh ngaysinh;
    string Email;
    string sdt;
    int SoNgayCong;
    double LuongNgay;
    double ThucLinh;
    void TinhThucLinh()
    {
        ThucLinh = SoNgayCong * LuongNgay;
    }
};
string toLower(string s)
{
    for (char &c : s)
    {
        c = tolower((unsigned char)c);
    }
    return s;
}
void BoKhoangTrong(string &s)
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
bool KTtrungma(const NhanVien *ds, int currentIndex, const string &ma)
{
    for (int i = 0; i < currentIndex; i++)
    {
        if (ds[i].maNV == ma)
            return true;
    }
    return false;
}
bool KiemTraEmail(const string &email)
{
    const regex pattern("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    return regex_match(email, pattern);
}
bool KiemTraSDT(const string &sdt)
{
    const regex pattern("^(\\+84|0)(3[2-9]|5[2|6|8]|7[0|6-9]|8[1-9]|9[0-4|6-9])[0-9]{7}$");
    return regex_match(sdt, pattern);
}
string TienVND(double amount)
{
    stringstream ss;
    ss.precision(0);
    ss << fixed << amount;
    string s = ss.str();
    int n = s.length();
    int count = 0;
    string result;
    for (int i = n - 1; i >= 0; i--)
    {
        result.insert(result.begin(), s[i]);
        count++;
        if (count == 3 && i != 0)
        {
            result.insert(result.begin(), '.');
            count = 0;
        }
    }
    return result + " VND";
}
void Nhap1NV(NhanVien *ds, int n, int index)
{
    (void)n;
    cout << "\nMa nhan vien: ";
    getline(cin, ds[index].maNV);
    while (KTtrungma(ds, index, ds[index].maNV))
    {
        cout << "Ma nhan vien da ton tai. Vui long nhap lai: ";
        getline(cin, ds[index].maNV);
    }
    cout << "Ho ten: ";
    getline(cin, ds[index].HoTen);
    BoKhoangTrong(ds[index].HoTen);
    cout << "Ngay sinh (dd/mm/yyyy): ";
    while (true)
    {
        char slash1, slash2;
        cin >> ds[index].ngaysinh.Ngay >> slash1 >> ds[index].ngaysinh.Thang >> slash2 >> ds[index].ngaysinh.Nam;
        if (cin.fail() || slash1 != '/' || slash2 != '/' || !ds[index].ngaysinh.NgayHopLe())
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
    getline(cin, ds[index].Email);
    while (!KiemTraEmail(ds[index].Email))
    {
        cout << "Email khong hop le. Vui long nhap lai: ";
        getline(cin, ds[index].Email);
    }
    cout << "So dien thoai: ";
    getline(cin, ds[index].sdt);
    while (!KiemTraSDT(ds[index].sdt))
    {
        cout << "So dien thoai khong hop le. Vui long nhap lai: ";
        getline(cin, ds[index].sdt);
    }
    cout << "So ngay cong: ";
    while (!(cin >> ds[index].SoNgayCong) || ds[index].SoNgayCong < 0 || ds[index].SoNgayCong > 31)
    {
        cout << "Gia tri khong hop le. Nhap lai so ngay cong: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cout << "Luong ngay (VND): ";
    while (!(cin >> ds[index].LuongNgay) || ds[index].LuongNgay < 0)
    {
        cout << "Gia tri khong hop le. Nhap lai luong ngay: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    ds[index].TinhThucLinh();
    cin.ignore(1000, '\n');
}
void NhapDSNV(NhanVien *ds, int n)
{
    cin.ignore();
    for (int i = 0; i < n; i++)
    {
        cout << "\n-- Nhap nhan vien thu " << (i + 1) << " --";
        Nhap1NV(ds, n, i);
    }
}
void Xuat1NV(const NhanVien &ds)
{
    int i = 0;
    cout << "\n-- Nhan vien thu " << (i + 1) << " --";
    cout << "\n--------------------------\n";
    cout << "Ma nhan vien: " << ds.maNV << endl;
    cout << "Ho ten: " << ds.HoTen << endl;
    cout << "Ngay sinh: " << ds.ngaysinh.ngaySinh() << endl;
    cout << "Email: " << ds.Email << endl;
    cout << "So dien thoai: " << ds.sdt << endl;
    cout << "So ngay cong: " << ds.SoNgayCong << endl;
    cout << "Luong ngay (VND): " << TienVND(ds.LuongNgay) << endl;
    cout << "Thuc linh: " << TienVND(ds.ThucLinh) << endl;
    cout << "--------------------------\n";
}
void GhiNhanVien(ostream &out, const NhanVien &nv, int index)
{
    out << "\n-- Nhan vien thu " << (index + 1) << " --\n";
    out << "--------------------------\n";
    out << "Ma nhan vien: " << nv.maNV << '\n';
    out << "Ho ten: " << nv.HoTen << '\n';
    out << "Ngay sinh: " << nv.ngaysinh.ngaySinh() << '\n';
    out << "Email: " << nv.Email << '\n';
    out << "So dien thoai: " << nv.sdt << '\n';
    out << "So ngay cong: " << nv.SoNgayCong << '\n';
    out << "Luong ngay (VND): " << TienVND(nv.LuongNgay) << '\n';
    out << "Thuc linh: " << TienVND(nv.ThucLinh) << '\n';
    out << "--------------------------\n";
}
void XuatDSNV(NhanVien *ds, int n)
{
    if (n == 0)
    {
        cout << "Danh sach rong!\n";
        return;
    }

    cout << "\n===== DANH SACH NHAN VIEN =====\n";
    for (int i = 0; i < n; i++)
    {
        Xuat1NV(ds[i]);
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
        GhiNhanVien(file, ds[i], i);
    }
    file.close();
}
void GhiFile(NhanVien *ds, int n, const string &fileName, const string &header)
{
    ofstream file(fileName);
    if (!file.is_open())
    {
        cerr << "Khong the mo file de ghi!" << endl;
        return;
    }
    if (!header.empty())
    {
        file << header << '\n';
    }
    for (int i = 0; i < n; i++)
    {
        GhiNhanVien(file, ds[i], i);
    }
    file.close();
}
int DocFile(NhanVien *ds, int n)
{
    ifstream file("DSNV.txt");
    if (!file.is_open())
    {
        cerr << "Khong the mo file de doc!" << endl;
        return 0;
    }
    string line;
    getline(file, line); // Đọc dòng tiêu đề
    int count = 0;
    while (getline(file, line) && count < n)
    {
        if (line.find("Ma nhan vien: ") != string::npos)
        {
            ds[count].maNV = line.substr(14);
            getline(file, line);
            ds[count].HoTen = line.substr(8);
            getline(file, line);
            string dateStr = line.substr(12);
            stringstream ssDate(dateStr);
            char slash1, slash2;
            ssDate >> ds[count].ngaysinh.Ngay >> slash1 >> ds[count].ngaysinh.Thang >> slash2 >> ds[count].ngaysinh.Nam;
            getline(file, line);
            ds[count].Email = line.substr(7);
            getline(file, line);
            ds[count].sdt = line.substr(15);
            getline(file, line);
            ds[count].SoNgayCong = stoi(line.substr(14));
            getline(file, line);
            string luongStr = line.substr(14);
            ds[count].TinhThucLinh();
            count++;
        }
    }
    file.close();
    return count;
}
void TimTheoMa(NhanVien *ds, int n)
{
    string ma;
    cout << "Nhap ma nhan vien can tim: ";
    getline(cin, ma);
    BoKhoangTrong(ma);
    bool timThay = false;
    for (int i = 0; i < n; i++)
    {
        if (ds[i].maNV == ma)
        {
            cout << "\nKET QUA TIM KIEM\n";
            Xuat1NV(ds[i]);
            timThay = true;
            break;
        }
    }
    if (!timThay)
    {
        cout << "\nKhong tim thay nhan vien co ma: " << ma << endl;
    }
}
void TimTheoTen(NhanVien *ds, int n)
{
    string ten;
    cout << "Nhap ten nhan vien can tim: ";
    getline(cin, ten);
    BoKhoangTrong(ten);
    string tenTim = toLower(ten);
    bool timThay = false;
    cout << "\nKET QUA TIM KIEM\n";
    for (int i = 0; i < n; i++)
    {
        string tenNV = toLower(ds[i].HoTen);
        if (tenNV.find(tenTim) != string::npos)
        {
            Xuat1NV(ds[i]);
            timThay = true;
        }
    }
    if (!timThay)
    {
        cout << "\nKhong tim thay nhan vien co ten chua: " << ten << endl;
    }
}
void XuatThucLinhThapNhat(NhanVien *ds, int n)
{
    int i;
    double min;
    min = ds[0].ThucLinh;
    for (i = 1; i < n; i++)
    {
        if (ds[i].ThucLinh < min)
        {
            min = ds[i].ThucLinh;
        }
    }
    cout << "\nDanh sach nhan vien co thuc linh thap nhat:\n";
    for (i = 0; i < n; i++)
    {
        if (ds[i].ThucLinh == min)
        {
            Xuat1NV(ds[i]);
        }
    }
}
void SapXepGiamDanTheoThucLinh(NhanVien *ds, int n)
{
    sort(ds, ds + n, [](const NhanVien &a, const NhanVien &b)
         {
    if (a.ThucLinh == b.ThucLinh)
    {
        return a.maNV < b.maNV;
    }
    return a.ThucLinh > b.ThucLinh; });
    cout << "\nDanh sach sau khi sap xep giam dan theo thuc linh:\n";
    XuatDSNV(ds, n);
    GhiFile(ds, n, "DSNV_SAPXEP.txt", "DANH SACH NHAN VIEN SAP XEP GIAM DAN THEO THUC LINH");
    cout << "Da ghi danh sach vao file DSNV_SAPXEP.txt\n";
}
void XoaNhanVien(NhanVien *&ds, int &n)
{
    if (n == 0)
    {
        cout << "Danh sach rong, khong co gi de xoa.\n";
        return;
    }
    string ma;
    cout << "Nhap ma nhan vien can xoa: ";
    getline(cin, ma);
    BoKhoangTrong(ma);
    int index = -1;
    for (int i = 0; i < n; i++)
    {
        if (ds[i].maNV == ma)
        {
            index = i;
            break;
        }
    }
    if (index == -1)
    {
        cout << "Khong tim thay ma nhan vien!\n";
        return;
    }
    for (int i = index; i < n - 1; i++)
    {
        ds[i] = ds[i + 1];
    }
    n--;
    cout << "Da xoa nhan vien co ma " << ma << ".\n";
    GhiFile(ds, n, "DSNV_XOA.txt", "DANH SACH SAU KHI XOA");
    cout << "Da ghi danh sach sau khi xoa vao file DSNV_XOA.txt\n";
}
void ThemNhanVien(NhanVien *&ds, int &n)
{
    NhanVien *dsMoi = new NhanVien[n + 1];
    for (int i = 0; i < n; i++)
    {
        dsMoi[i] = ds[i];
    }
    cout << "\n--- Nhap thong tin nhan vien moi ---" << endl;
    Nhap1NV(dsMoi, n + 1, n);
    delete[] ds;
    ds = dsMoi;
    n++;
    cout << "Da them nhan vien thanh cong!\n";
    GhiFile(ds, n, "DSNV_THEM.txt", "DANH SACH SAU KHI THEM");
    cout << "Da ghi danh sach sau khi them vao file DSNV_THEM.txt\n";
    cout << "\nDanh sach sau khi them:\n";
    XuatDSNV(ds, n);
}
void suaNhanVien(NhanVien *&ds, int n)
{
    string ma;
    cout << "Nhap Ma NV can sua: ";
    getline(cin, ma);
    BoKhoangTrong(ma);
    int index = -1;
    for (int i = 0; i < n; i++)
    {
        if (ds[i].maNV == ma)
        {
            index = i;
            break;
        }
    }
    if (index == -1)
    {
        cout << "Khong tim thay ma nhan vien!\n";
        return;
    }
    NhanVien &nv = ds[index];
    cout << "Tim thay! Nhap thong tin moi (de trong hoac '.' de giu nguyen):\n";
    string temp;
    cout << "Ho ten (" << nv.HoTen << "): ";
    getline(cin, temp);
    if (!temp.empty() && temp != ".")
    {
        BoKhoangTrong(temp);
        nv.HoTen = temp;
    }
    cout << "Ngay sinh (" << nv.ngaysinh.ngaySinh() << ") [dd/mm/yyyy]: ";
    getline(cin, temp);
    if (!temp.empty() && temp != ".")
    {
        stringstream ssDate(temp);
        int ngay, thang, nam;
        char slash1, slash2;
        ssDate >> ngay >> slash1 >> thang >> slash2 >> nam;
        if (!ssDate.fail() && slash1 == '/' && slash2 == '/')
        {
            nv.ngaysinh.Ngay = ngay;
            nv.ngaysinh.Thang = thang;
            nv.ngaysinh.Nam = nam;
        }
        else
        {
            cout << "Ngay sinh khong hop le, giu nguyen gia tri cu.\n";
        }
    }
    cout << "Email (" << nv.Email << "): ";
    getline(cin, temp);
    if (!temp.empty() && temp != ".")
    {
        nv.Email = temp;
    }
    cout << "SDT (" << nv.sdt << "): ";
    getline(cin, temp);
    if (!temp.empty() && temp != ".")
    {
        nv.sdt = temp;
    }
    cout << "So ngay cong (" << nv.SoNgayCong << "): ";
    getline(cin, temp);
    if (!temp.empty() && temp != ".")
    {
        stringstream ss(temp);
        int soNgay;
        if (ss >> soNgay && soNgay >= 0 && soNgay <= 31)
        {
            nv.SoNgayCong = soNgay;
        }
        else
        {
            cout << "Gia tri so ngay cong khong hop le, giu nguyen.\n";
        }
    }
    cout << "Luong ngay (" << nv.LuongNgay << "): ";
    getline(cin, temp);
    if (!temp.empty() && temp != ".")
    {
        stringstream ss(temp);
        double luongNgay;
        if (ss >> luongNgay && luongNgay >= 0)
        {
            nv.LuongNgay = luongNgay;
        }
        else
        {
            cout << "Gia tri luong ngay khong hop le, giu nguyen.\n";
        }
    }
    nv.TinhThucLinh();
    cout << "Da cap nhat!\n";
    GhiFile(ds, n, "DSNV_SUA.txt", "DANH SACH SAU KHI SUA");
    cout << "Da ghi danh sach sau khi sua vao file DSNV_SUA.txt\n";
}
int main()
{
    NhanVien *ds = nullptr;
    int n = 0;
    int chon;
    do
    {
        cout << "\n-- Vui long chon 1 chuc nang --\n";
        cout << "1. Nhap danh sach nhan vien\n";
        cout << "2. Doc danh sach nhan vien\n";
        cout << "3. Tim thong tin nhan vien theo ma\n";
        cout << "4. Tim thong tin nhan vien theo ten\n";
        cout << "5. Nhan vien co thuc linh thap nhat\n";
        cout << "6. Sap xep giam dan theo thuc linh\n";
        cout << "7. Xoa nhan vien theo ma\n";
        cout << "8. Them nhan vien moi\n";
        cout << "9. Sua thong tin nhan vien\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        while (!(cin >> chon))
        {
            cout << "Lua chon khong hop le. Nhap lai: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cin.ignore();
        switch (chon)
        {
        case 1:
        {
            if (ds != nullptr)
                delete[] ds;
            cout << "Nhap so luong nhan vien: ";
            while (!(cin >> n) || n <= 0)
            {
                cout << "So luong khong hop le. Nhap lai: ";
                cin.clear();
                cin.ignore(1000, '\n');
            }
            ds = new NhanVien[n];
            NhapDSNV(ds, n);
            GhiFile(ds, n);
            break;
        }
        case 2:
        {
            if (ds == nullptr || n == 0)
            {
                cout << "\nChua co du lieu! Vui long nhap du lieu vao file truoc.\n";
            }
            else
            {
                int soLuong = DocFile(ds, n);
                XuatDSNV(ds, soLuong);
            }
            break;
        }
        case 3:
        {
            if (ds == nullptr || n == 0)
            {
                cout << "\nChua co du lieu! Vui long nhap du lieu vao file truoc.\n";
            }
            else
            {
                TimTheoMa(ds, n);
            }
            break;
        }
        case 4:
        {
            if (ds == nullptr || n == 0)
            {
                cout << "\nChua co du lieu! Vui long nhap du lieu vao file truoc.\n";
            }
            else
            {
                TimTheoTen(ds, n);
            }
            break;
        }
        case 5:
        {
            if (ds == nullptr || n == 0)
            {
                cout << "\nChua co du lieu! Vui long nhap du lieu vao file truoc.\n";
            }
            else
            {
                XuatThucLinhThapNhat(ds, n);
            }
            break;
        }
        case 6:
        {
            if (ds == nullptr || n == 0)
            {
                cout << "\nChua co du lieu! Vui long nhap du lieu vao file truoc.\n";
            }
            else
            {
                SapXepGiamDanTheoThucLinh(ds, n);
            }
            break;
        }
        case 7:
        {
            if (ds == nullptr || n == 0)
            {
                cout << "\nChua co du lieu! Vui long nhap du lieu vao file truoc.\n";
            }
            else
            {
                XoaNhanVien(ds, n);
            }
            break;
        }
        case 8:
        {
            if (ds == nullptr)
            {
                cout << "\nChua co du lieu! Vui long nhap du lieu vao file truoc.\n";
            }
            else
            {
                ThemNhanVien(ds, n);
            }
            break;
        }
        case 9:
        {
            if (ds == nullptr || n == 0)
            {
                cout << "\nChua co du lieu! Vui long nhap du lieu vao file truoc.\n";
            }
            else
            {
                suaNhanVien(ds, n);
            }
            break;
        }
        case 0:
            cout << "Tam biet!\n";
            break;
        default:
            cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);
    if (ds != nullptr)
        delete[] ds;
    return 0;
}