#include "BTree.h"
#include <iostream>

// =====================================================================
// NutCay
// =====================================================================
NutCay::NutCay(int bacCay, bool la) {
    soKhoa = 0;                              // nút mới chưa có khóa
    laLa = la;
    khoa = new string[bacCay];               // m ô khóa (m-1 + 1 ô dư)
    duLieu = new MucSanPham*[bacCay];        // m ô con trỏ sản phẩm
    con = new NutCay*[bacCay + 1];           // m+1 ô con trỏ nút con
    for (int i = 0; i < bacCay; i++) duLieu[i] = nullptr;    // khởi tạo con trỏ = nullptr
    for (int i = 0; i <= bacCay; i++) con[i] = nullptr;
}

NutCay::~NutCay() {
    delete[] khoa;                           // new[] đi với delete[] (slide 5)
    delete[] duLieu;                         // chỉ xóa MẢNG con trỏ, không xóa sản phẩm
    delete[] con;                            // chỉ xóa MẢNG con trỏ, không xóa nút con
}

// =====================================================================
// Khởi tạo / hủy cây
// =====================================================================
BTree::BTree(int bacCay) {
    if (bacCay < 3) bacCay = 3;              // B-cây tối thiểu bậc 3
    bac = bacCay;
    soKhoaToiThieu = (bacCay + 1) / 2 - 1;   // ceil(m/2)-1 ; (m+1)/2 là ceil(m/2) với số nguyên
    goc = nullptr;                           // cây rỗng
    tongSoSanPham = 0;
}

BTree::~BTree() {
    giaiPhongNut(goc);
    goc = nullptr;
}

// Giải phóng đệ quy theo thứ tự sau (con trước, cha sau)
void BTree::giaiPhongNut(NutCay* nut) {
    if (nut == nullptr) return;
    if (!nut->laLa)
        for (int i = 0; i <= nut->soKhoa; i++)   // nút trong có soKhoa+1 con
            giaiPhongNut(nut->con[i]);
    for (int i = 0; i < nut->soKhoa; i++)
        delete nut->duLieu[i];               // xóa từng mục đã new (kéo theo hàng đợi lô)
    delete nut;                              // cuối cùng xóa chính nút
}

NutCay* BTree::taoNut(bool la) {
    return new NutCay(bac, la);
}

// =====================================================================
// TÌM KIẾM (slide Chương 5) - có đếm số nút truy xuất
// soNutDaVao: mỗi lần thuật toán đi VÀO một nút thì tăng 1
// =====================================================================
NutCay* BTree::timNut(const string& maVach, int& viTri, int& soNutDaVao) {
    soNutDaVao = 0;                          // bộ đếm = 0 trước khi tìm
    NutCay* p = goc;
    while (p != nullptr) {
        soNutDaVao++;                        // vừa đi vào nút p
        int i = 0;
        while (i < p->soKhoa && maVach > p->khoa[i]) i++;   // tìm i đầu tiên có maVach <= khoa[i]
        if (i < p->soKhoa && maVach == p->khoa[i]) {        // bằng => tìm thấy
            viTri = i;
            return p;
        }
        if (p->laLa) return nullptr;         // đã tới lá mà không thấy
        p = p->con[i];                       // ngược lại xuống con thứ i
    }
    return nullptr;                          // cây rỗng
}

MucSanPham* BTree::timSanPham(const string& maVach) {
    int viTri = 0, soNut = 0;
    NutCay* nut = timNut(maVach, viTri, soNut);
    if (nut == nullptr) return nullptr;
    return nut->duLieu[viTri];
}

int BTree::demSoNutTruyCap(const string& maVach) {
    int viTri = 0, soNut = 0;
    timNut(maVach, viTri, soNut);            // tìm thấy hay không đều đếm số nút đã vào
    return soNut;
}

// =====================================================================
// THÊM: chèn vào lá, tràn thì tách và đẩy khóa giữa lên cha
// =====================================================================

// TÁCH nút con thứ i của cha. Điều kiện: con[i] đang tràn (có đúng m khóa)
void BTree::tachNutCon(NutCay* cha, int i) {
    NutCay* y = cha->con[i];                 // nút bị tràn
    NutCay* z = taoNut(y->laLa);             // nút phải mới (cùng loại lá/trong với y)
    int giua = bac / 2;                      // vị trí khóa giữa (m=5: chỉ số 2)

    // Nút phải z nhận các khóa SAU khóa giữa: chỉ số giua+1 .. m-1
    z->soKhoa = y->soKhoa - giua - 1;
    for (int j = 0; j < z->soKhoa; j++) {
        z->khoa[j] = y->khoa[giua + 1 + j];
        z->duLieu[j] = y->duLieu[giua + 1 + j];
    }
    if (!y->laLa)                            // nút trong thì chuyển cả các con tương ứng
        for (int j = 0; j <= z->soKhoa; j++)
            z->con[j] = y->con[giua + 1 + j];

    // Nút trái y chỉ giữ giua khóa đầu (chỉ số 0..giua-1)
    string khoaLen = y->khoa[giua];          // khóa giữa sẽ đưa lên cha
    MucSanPham* duLieuLen = y->duLieu[giua];
    y->soKhoa = giua;

    // Chừa chỗ trong cha: dời các khóa và con từ vị trí i sang phải 1 ô
    for (int j = cha->soKhoa; j > i; j--) {
        cha->khoa[j] = cha->khoa[j - 1];
        cha->duLieu[j] = cha->duLieu[j - 1];
    }
    for (int j = cha->soKhoa + 1; j > i + 1; j--)
        cha->con[j] = cha->con[j - 1];

    cha->khoa[i] = khoaLen;                  // khóa giữa lên cha
    cha->duLieu[i] = duLieuLen;
    cha->con[i + 1] = z;                     // con phải mới nằm ngay sau khóa đó
    cha->soKhoa++;                           // cha có thêm 1 khóa (có thể tràn: tầng trên xử lý)
}

// Chèn khóa k (đã biết chưa tồn tại) vào cây con gốc nut
void BTree::chenDeQuy(NutCay* nut, const string& k, MucSanPham* muc) {
    int i = 0;
    while (i < nut->soKhoa && k > nut->khoa[i]) i++;   // vị trí chèn / con cần xuống

    if (nut->laLa) {                         // lá: chèn khóa vào đúng thứ tự
        for (int j = nut->soKhoa; j > i; j--) {        // dời các khóa lớn hơn sang phải
            nut->khoa[j] = nut->khoa[j - 1];
            nut->duLieu[j] = nut->duLieu[j - 1];
        }
        nut->khoa[i] = k;
        nut->duLieu[i] = muc;
        nut->soKhoa++;                       // có thể đạt m khóa => tràn (nhờ ô dư nên vẫn đủ chỗ)
    } else {                                 // nút trong: chèn vào con thứ i
        chenDeQuy(nut->con[i], k, muc);
        if (nut->con[i]->soKhoa == bac)      // con vừa bị tràn
            tachNutCon(nut, i);              // tách ngay; cha có thể tràn và tầng trên xử lý tiếp
    }
}

bool BTree::themMucSanPham(const MucSanPham& muc) {
    string k = muc.sanPham.barcode;
    int viTri = 0, soNut = 0;
    if (timNut(k, viTri, soNut) != nullptr) return false;   // mã vạch trùng => từ chối

    MucSanPham* moi = new MucSanPham(muc);   // tạo bản sao trên Heap (hàng đợi lô được sao chép sâu)
    if (goc == nullptr) goc = taoNut(true);  // cây rỗng: gốc là một lá

    chenDeQuy(goc, k, moi);
    if (goc->soKhoa == bac) {                // gốc bị tràn => cây cao thêm 1 mức
        NutCay* gocMoi = taoNut(false);
        gocMoi->con[0] = goc;                // gốc cũ thành con của gốc mới
        tachNutCon(gocMoi, 0);               // tách gốc cũ, khóa giữa thành gốc mới
        goc = gocMoi;
    }
    tongSoSanPham++;
    return true;
}

bool BTree::themSanPham(const Product& sp) {
    MucSanPham muc = { sp, BatchQueue() };   // sản phẩm mới có hàng đợi lô rỗng
    return themMucSanPham(muc);
}

// =====================================================================
// XÓA: quy về xóa ở lá, thiếu khóa thì mượn hoặc gộp
// =====================================================================

// MƯỢN từ anh em TRÁI: khóa phân cách ở cha xuống nút thiếu, khóa cuối anh em trái lên cha
void BTree::muonTuAnhEmTrai(NutCay* cha, int i) {
    NutCay* c = cha->con[i];                 // nút thiếu khóa
    NutCay* l = cha->con[i - 1];             // anh em trái (đang dư khóa)

    for (int j = c->soKhoa; j > 0; j--) {    // dời khóa của c sang phải để chừa ô 0
        c->khoa[j] = c->khoa[j - 1];
        c->duLieu[j] = c->duLieu[j - 1];
    }
    if (!c->laLa)
        for (int j = c->soKhoa + 1; j > 0; j--)
            c->con[j] = c->con[j - 1];

    c->khoa[0] = cha->khoa[i - 1];           // khóa phân cách từ cha XUỐNG c
    c->duLieu[0] = cha->duLieu[i - 1];
    if (!c->laLa) c->con[0] = l->con[l->soKhoa];   // con cuối của l sang làm con đầu của c

    cha->khoa[i - 1] = l->khoa[l->soKhoa - 1];     // khóa cuối của l LÊN cha
    cha->duLieu[i - 1] = l->duLieu[l->soKhoa - 1];
    l->soKhoa--;
    c->soKhoa++;
}

// MƯỢN từ anh em PHẢI: đối xứng với trên
void BTree::muonTuAnhEmPhai(NutCay* cha, int i) {
    NutCay* c = cha->con[i];
    NutCay* r = cha->con[i + 1];

    c->khoa[c->soKhoa] = cha->khoa[i];       // khóa phân cách XUỐNG cuối c
    c->duLieu[c->soKhoa] = cha->duLieu[i];
    if (!c->laLa) c->con[c->soKhoa + 1] = r->con[0];   // con đầu của r sang làm con cuối của c

    cha->khoa[i] = r->khoa[0];               // khóa đầu của r LÊN cha
    cha->duLieu[i] = r->duLieu[0];

    for (int j = 0; j < r->soKhoa - 1; j++) {   // dời khóa của r sang trái 1 ô
        r->khoa[j] = r->khoa[j + 1];
        r->duLieu[j] = r->duLieu[j + 1];
    }
    if (!r->laLa)
        for (int j = 0; j < r->soKhoa; j++)
            r->con[j] = r->con[j + 1];
    r->soKhoa--;
    c->soKhoa++;
}

// GỘP con i, khóa phân cách cha->khoa[i], và con i+1 thành MỘT nút (nằm ở con i)
void BTree::gopNut(NutCay* cha, int i) {
    NutCay* trai = cha->con[i];
    NutCay* phai = cha->con[i + 1];

    trai->khoa[trai->soKhoa] = cha->khoa[i];     // khóa phân cách từ cha XUỐNG nút gộp
    trai->duLieu[trai->soKhoa] = cha->duLieu[i];
    for (int j = 0; j < phai->soKhoa; j++) {     // chép khóa của phai
        trai->khoa[trai->soKhoa + 1 + j] = phai->khoa[j];
        trai->duLieu[trai->soKhoa + 1 + j] = phai->duLieu[j];
    }
    if (!trai->laLa)
        for (int j = 0; j <= phai->soKhoa; j++)  // chép cả các con của phai
            trai->con[trai->soKhoa + 1 + j] = phai->con[j];
    trai->soKhoa = trai->soKhoa + 1 + phai->soKhoa;

    for (int j = i; j < cha->soKhoa - 1; j++) {  // cha mất khóa i: dời khóa sang trái
        cha->khoa[j] = cha->khoa[j + 1];
        cha->duLieu[j] = cha->duLieu[j + 1];
    }
    for (int j = i + 1; j < cha->soKhoa; j++)    // và mất con i+1: dời con sang trái
        cha->con[j] = cha->con[j + 1];
    cha->soKhoa--;

    delete phai;                             // chỉ xóa nút phai (khóa/sản phẩm đã chuyển sang trai)
}

// Nếu con i của cha thiếu khóa thì sửa: mượn trái, mượn phải, hoặc gộp
void BTree::suaNutCon(NutCay* cha, int i) {
    if (cha->con[i]->soKhoa >= soKhoaToiThieu) return;   // đủ khóa rồi
    if (i > 0 && cha->con[i - 1]->soKhoa > soKhoaToiThieu)
        muonTuAnhEmTrai(cha, i);
    else if (i < cha->soKhoa && cha->con[i + 1]->soKhoa > soKhoaToiThieu)
        muonTuAnhEmPhai(cha, i);
    else if (i < cha->soKhoa)
        gopNut(cha, i);                      // gộp với anh em phải
    else
        gopNut(cha, i - 1);                  // không có anh em phải thì gộp với anh em trái
}

// Xóa khóa k (đã biết tồn tại) khỏi cây con gốc nut
void BTree::xoaDeQuy(NutCay* nut, const string& k) {
    int i = 0;
    while (i < nut->soKhoa && k > nut->khoa[i]) i++;
    bool timThay = (i < nut->soKhoa && nut->khoa[i] == k);

    if (timThay && nut->laLa) {              // TH1: khóa nằm ở lá => xóa thẳng
        delete nut->duLieu[i];               // giải phóng mục sản phẩm (kéo theo hàng đợi lô)
        for (int j = i; j < nut->soKhoa - 1; j++) {
            nut->khoa[j] = nut->khoa[j + 1]; // dời các khóa sau sang trái
            nut->duLieu[j] = nut->duLieu[j + 1];
        }
        nut->soKhoa--;
    } else if (timThay) {                    // TH2: khóa ở nút trong => dùng khóa LIỀN TRƯỚC
        NutCay* hienTai = nut->con[i];       // đi vào cây con trái
        while (!hienTai->laLa) hienTai = hienTai->con[hienTai->soKhoa];  // rồi luôn rẽ phải tới lá
        int cuoiLa = hienTai->soKhoa - 1;    // khóa lớn nhất của cây con trái = khóa liền trước
        string khoaTam = nut->khoa[i];       // hoán đổi: khóa cần xóa xuống lá, khóa liền trước lên đây
        MucSanPham* duLieuTam = nut->duLieu[i];
        nut->khoa[i] = hienTai->khoa[cuoiLa];
        nut->duLieu[i] = hienTai->duLieu[cuoiLa];
        hienTai->khoa[cuoiLa] = khoaTam;
        hienTai->duLieu[cuoiLa] = duLieuTam;
        xoaDeQuy(nut->con[i], k);            // bây giờ k nằm ở lá => quy về TH1
        suaNutCon(nut, i);                   // quay lên: con i có thể thiếu khóa
    } else {                                 // TH3: khóa không ở nút này => xuống con thứ i
        xoaDeQuy(nut->con[i], k);
        suaNutCon(nut, i);
    }
}

bool BTree::xoaSanPham(const string& maVach) {
    int viTri = 0, soNut = 0;
    if (timNut(maVach, viTri, soNut) == nullptr) return false;   // không có thì thôi

    xoaDeQuy(goc, maVach);
    if (goc->soKhoa == 0) {                  // gốc hết khóa
        NutCay* cu = goc;
        if (goc->laLa) goc = nullptr;        // cây rỗng hoàn toàn
        else goc = goc->con[0];              // gốc chỉ còn 1 con => con đó thành gốc, cây thấp đi 1 mức
        delete cu;
    }
    tongSoSanPham--;
    return true;
}

// =====================================================================
// DUYỆT / IN
// =====================================================================

// Duyệt giữa: con 0, khóa 0, con 1, khóa 1, ... => các khóa tăng dần
void BTree::duyetDeQuy(NutCay* nut) {
    if (nut == nullptr) return;
    for (int i = 0; i < nut->soKhoa; i++) {
        if (!nut->laLa) duyetDeQuy(nut->con[i]);
        cout << nut->khoa[i] << " ";
    }
    if (!nut->laLa) duyetDeQuy(nut->con[nut->soKhoa]);   // con cuối cùng
}

void BTree::inCacMaVach() {
    duyetDeQuy(goc);
    cout << endl;
}

// In cây: mỗi nút một dòng, thụt lề theo mức; gốc ở trên cùng
void BTree::inDeQuy(NutCay* nut, int mucSau) {
    if (nut == nullptr) return;
    for (int i = 0; i < mucSau; i++) cout << "    ";     // thụt lề theo mức
    cout << "[";
    for (int i = 0; i < nut->soKhoa; i++) {
        cout << nut->khoa[i];
        if (i < nut->soKhoa - 1) cout << " ";
    }
    cout << "]" << endl;
    if (!nut->laLa)
        for (int i = 0; i <= nut->soKhoa; i++)
            inDeQuy(nut->con[i], mucSau + 1);
}

void BTree::inCay() {
    if (goc == nullptr) { cout << "(cay rong)" << endl; return; }
    inDeQuy(goc, 0);
}

// =====================================================================
// Thông tin và lấy toàn bộ sản phẩm
// =====================================================================
int BTree::demSoSanPham() const {
    return tongSoSanPham;
}

int BTree::layBac() const {
    return bac;
}

void BTree::gomDeQuy(NutCay* nut, MucSanPham** ketQua, int sucChua, int& dem) {
    if (nut == nullptr) return;
    for (int i = 0; i < nut->soKhoa; i++) {
        if (!nut->laLa) gomDeQuy(nut->con[i], ketQua, sucChua, dem);
        if (dem < sucChua) ketQua[dem++] = nut->duLieu[i];   // không ghi vượt sức chứa
    }
    if (!nut->laLa) gomDeQuy(nut->con[nut->soKhoa], ketQua, sucChua, dem);
}

int BTree::layTatCaSanPham(MucSanPham** ketQua, int sucChua) {
    int dem = 0;
    gomDeQuy(goc, ketQua, sucChua, dem);
    return dem;                              // số mục đã chép
}
