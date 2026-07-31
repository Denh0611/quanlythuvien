#include "ui/CuaSoChinh.h"
#include "ui/AddUserDialog.h"
#include "ui/AddEditBookDialog.h"
#include <QInputDialog>
#include <QDialog>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>

CuaSoChinh::CuaSoChinh(User* nguoiDung, LibraryManager& manager, QWidget *cha)
    : QMainWindow(cha), nguoiDungHienTai(nguoiDung), quanLyThuVien(manager) {
    thietLapGiaoDien();
    ketNoiTinHieu();
}

CuaSoChinh::~CuaSoChinh() {
}

void CuaSoChinh::thietLapGiaoDien() {
    setWindowTitle("Hệ Thống Quản Lý Thư Viện");
    setMinimumSize(1024, 600);
    setWindowState(Qt::WindowMaximized);
    setStyleSheet("QMainWindow { background-color: #F8FAF8; }");

    vungTrungTam = new QWidget(this);
    setCentralWidget(vungTrungTam);

    QVBoxLayout* boCucChinh = new QVBoxLayout(vungTrungTam);
    boCucChinh->setContentsMargins(0, 0, 0, 0);
    boCucChinh->setSpacing(0);

    taoThanhCongCu();

    QHBoxLayout* boCucPhanThan = new QHBoxLayout();
    boCucPhanThan->setContentsMargins(0, 0, 0, 0);
    boCucPhanThan->setSpacing(0);

    // Kiểm tra quyền admin
    bool isAdmin = (nguoiDungHienTai->getRole() == "admin");
    bangDieuHuong = new BangDieuHuong(isAdmin, this);
    bangDieuHuong->setMinimumWidth(280);
    bangDieuHuong->setMaximumWidth(280);

    QString tenTaiKhoan = QString::fromStdString(nguoiDungHienTai->getUsername());
    bangDieuKhien = new BangDieuKhien(tenTaiKhoan, this);

    // Ngăn xếp nội dung: trang 0 = Dashboard, trang 1 = Mượn/Trả sách (nhúng thẳng, không mở cửa sổ riêng)
    nganXepNoiDung = new QStackedWidget(this);
    nganXepNoiDung->addWidget(bangDieuKhien);      // index 0
    trangMuonTra = taoTrangMuonTra();
    nganXepNoiDung->addWidget(trangMuonTra);       // index 1
    nganXepNoiDung->setCurrentIndex(0);

    boCucPhanThan->addWidget(bangDieuHuong);
    boCucPhanThan->addWidget(nganXepNoiDung, 1);

    boCucChinh->addWidget(thanhCongCu);
    boCucChinh->addLayout(boCucPhanThan);
}

QWidget* CuaSoChinh::taoTrangMuonTra() {
    QWidget* trang = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(trang);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Thanh trên cùng có nút quay lại Dashboard
    QWidget* thanhTren = new QWidget(trang);
    thanhTren->setStyleSheet("QWidget { background-color: #FFFFFF; border-bottom: 1px solid #E0E0E0; }");
    thanhTren->setFixedHeight(50);
    QHBoxLayout* layoutThanhTren = new QHBoxLayout(thanhTren);
    layoutThanhTren->setContentsMargins(16, 8, 16, 8);

    QPushButton* nutQuayLai = new QPushButton("← Quay lại Dashboard", thanhTren);
    nutQuayLai->setCursor(Qt::PointingHandCursor);
    nutQuayLai->setStyleSheet(
        "QPushButton {"
        "   background-color: transparent;"
        "   color: #2E7D32;"
        "   font-weight: bold;"
        "   font-size: 13px;"
        "   border: none;"
        "   padding: 6px 10px;"
        "}"
        "QPushButton:hover { color: #1B5E20; }"
    );
    connect(nutQuayLai, &QPushButton::clicked, this, &CuaSoChinh::veDashboard);

    layoutThanhTren->addWidget(nutQuayLai);
    layoutThanhTren->addStretch();

    muonTraWidget = new MuonTraSachWidget(quanLyThuVien, trang);

    layout->addWidget(thanhTren);
    layout->addWidget(muonTraWidget, 1);

    return trang;
}

void CuaSoChinh::veDashboard() {
    nganXepNoiDung->setCurrentIndex(0);
}

void CuaSoChinh::taoThanhCongCu() {
    thanhCongCu = new QWidget(this);
    thanhCongCu->setFixedHeight(65);
    thanhCongCu->setStyleSheet(
        "QWidget {"
        "   background-color: #FFFFFF;"
        "   border-bottom: 1px solid #D1D5DB;"
        "}"
    );

    QHBoxLayout* boCucCongCu = new QHBoxLayout(thanhCongCu);
    boCucCongCu->setContentsMargins(20, 0, 20, 0);
    boCucCongCu->setSpacing(0);

    QWidget* vungTrai = new QWidget(thanhCongCu);
    vungTrai->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    thanhTimKiem = new ThanhTimKiem(thanhCongCu);

    QWidget* vungPhai = new QWidget(thanhCongCu);
    vungPhai->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QHBoxLayout* boCucPhai = new QHBoxLayout(vungPhai);
    boCucPhai->setContentsMargins(0, 0, 0, 0);
    boCucPhai->setSpacing(15);

    boCucPhai->addStretch();

    QLabel* nhanAnhDaiDien = new QLabel("👤", vungPhai);
    nhanAnhDaiDien->setStyleSheet("font-size: 24px; border: none;");

    QString tenHienThi = QString::fromStdString(nguoiDungHienTai->getUsername());
    QLabel* nhanTenNguoiDung = new QLabel(tenHienThi, vungPhai);
    nhanTenNguoiDung->setStyleSheet("color: #1F2937; font-weight: bold; font-size: 15px; border: none;");

    QPushButton* nutDangXuat = new QPushButton("Logout", vungPhai);
    nutDangXuat->setCursor(Qt::PointingHandCursor);
    nutDangXuat->setStyleSheet(
        "QPushButton {"
        "   background-color: #2E7D32;"
        "   color: #FFFFFF;"
        "   border: none;"
        "   border-radius: 6px;"
        "   padding: 8px 16px;"
        "   font-weight: bold;"
        "   font-size: 13px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #1B5E20;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #145A1A;"
        "}"
    );

    boCucPhai->addWidget(nhanAnhDaiDien);
    boCucPhai->addWidget(nhanTenNguoiDung);
    boCucPhai->addWidget(nutDangXuat);

    boCucCongCu->addWidget(vungTrai);
    boCucCongCu->addWidget(thanhTimKiem);
    boCucCongCu->addWidget(vungPhai);

    connect(nutDangXuat, &QPushButton::clicked, this, &CuaSoChinh::yeuCauDangXuat);
}

void CuaSoChinh::ketNoiTinHieu() {
    // Kết nối tìm kiếm
    connect(thanhTimKiem, &QLineEdit::textChanged, bangDieuHuong, &BangDieuHuong::xuLyTimKiem);

    // Kết nối từ sidebar và dashboard đến slot xử lý chức năng
    connect(bangDieuHuong, &BangDieuHuong::tinHieuChonChucNang,
            this, &CuaSoChinh::xuLyChucNang);
    connect(bangDieuKhien, &BangDieuKhien::chucNangDuocChon,
            this, &CuaSoChinh::xuLyChucNang);

    // Đồng thời, để dashboard nhận lịch sử từ sidebar
    connect(bangDieuHuong, &BangDieuHuong::tinHieuChonChucNang,
            bangDieuKhien, &BangDieuKhien::themTruyCapMoi);
}

void CuaSoChinh::xuLyChucNang(const QString& bieuTuong, const QString& tenChucNang) {
    Q_UNUSED(bieuTuong);
    // Chuẩn hóa tên nút, xóa khoảng trắng thừa
    QString ten = tenChucNang.trimmed();

    // Nếu chọn chức năng khác Mượn/Trả sách thì quay lại Dashboard làm nền
    if (!ten.contains("Mượn sách", Qt::CaseInsensitive) &&
        !ten.contains("Trả sách", Qt::CaseInsensitive)) {
        nganXepNoiDung->setCurrentIndex(0);
    }

    if (ten == "Thêm tài khoản") {
        if (nguoiDungHienTai->getRole() != "admin") {
            QMessageBox::warning(this, "Lỗi", "Bạn không có quyền thực hiện chức năng này.");
            return;
        }
        AddUserDialog dialog(quanLyThuVien, this);
        dialog.exec();
    }
    // =========================================================
    // 1. CHỨC NĂNG THÊM SÁCH
    // =========================================================
    else if (ten.contains("Thêm sách", Qt::CaseInsensitive)) {
        AddEditBookDialog dialog(this);
        if (dialog.exec() == QDialog::Accepted) {
            Book newBook = dialog.getBookData();
            quanLyThuVien.addBook(newBook);
            QMessageBox::information(this, "Thành công",
                                     "Đã lưu sách mới vào hệ thống:\n\n📖 " + QString::fromStdString(newBook.getTitle()));
        }
    }
    // =========================================================
    // 2. CHỨC NĂNG SỬA THÔNG TIN SÁCH (Lấy dữ liệu thật)
    // =========================================================
    else if (ten.contains("Sửa", Qt::CaseInsensitive) && ten.contains("sách", Qt::CaseInsensitive)) {
        bool ok;
        QString bookId = QInputDialog::getText(this, "Sửa thông tin sách", "Nhập Mã sách cần sửa:", QLineEdit::Normal, "", &ok);

        if (ok && !bookId.trimmed().isEmpty()) {
            QString targetId = bookId.trimmed();
            auto allBooks = quanLyThuVien.getBooks();
            bool found = false;
            Book bookToEdit;

            // Tìm sách thật trong Backend
            for (const auto& b : allBooks) {
                if (QString::fromStdString(b.getId()) == targetId) {
                    bookToEdit = b;
                    found = true;
                    break;
                }
            }

            if (found) {
                // Đổ dữ liệu thật lên Form
                AddEditBookDialog dialog(this, &bookToEdit);
                if (dialog.exec() == QDialog::Accepted) {
                    Book updatedBook = dialog.getBookData();
                    quanLyThuVien.updateBook(targetId.toStdString(), updatedBook);
                    QMessageBox::information(this, "Thành công", "Đã cập nhật thông tin sách thành công!");
                }
            } else {
                QMessageBox::warning(this, "Lỗi", "Không tìm thấy mã sách '" + targetId + "' trong hệ thống!");
            }
        }
    }
    // =========================================================
    // 3. CHỨC NĂNG XÓA SÁCH (Có xác nhận kép chống xóa nhầm)
    // =========================================================
    else if (ten.contains("Xóa sách", Qt::CaseInsensitive)) {
        bool ok;
        QString bookId = QInputDialog::getText(this, "Xóa sách", "Nhập Mã sách cần xóa:", QLineEdit::Normal, "", &ok);

        if (ok && !bookId.trimmed().isEmpty()) {
            // Hiển thị cảnh báo xác nhận chuyên nghiệp
            QMessageBox::StandardButton xacNhan = QMessageBox::question(this, "Xác nhận xóa",
                                                                        "Bạn có chắc chắn muốn xóa vĩnh viễn sách mã <b>'" + bookId + "'</b> không?<br><i>Hành động này không thể hoàn tác.</i>",
                                                                        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

            if (xacNhan == QMessageBox::Yes) {
                bool daXoa = quanLyThuVien.removeBook(bookId.trimmed().toStdString());
                if (daXoa) {
                    QMessageBox::information(this, "Thành công", "Đã xóa sách vĩnh viễn khỏi hệ thống!");
                } else {
                    QMessageBox::warning(this, "Lỗi", "Không tìm thấy mã sách '" + bookId + "'!");
                }
            }
        }
    }
    // =========================================================
    // 4. CHỨC NĂNG TÌM SÁCH (Tìm đa trường, không phân biệt hoa/thường)
    // =========================================================
    else if (ten.contains("Tìm sách", Qt::CaseInsensitive)) {
        bool ok;
        QString tuKhoa = QInputDialog::getText(this, "Tìm sách", "Nhập Mã, Tên sách hoặc Tác giả:", QLineEdit::Normal, "", &ok);

        if (ok && !tuKhoa.trimmed().isEmpty()) {
            QString kw = tuKhoa.trimmed();
            auto allBooks = quanLyThuVien.getBooks();
            QString ketQuaText = "";
            int dem = 0;

            for (const auto& book : allBooks) {
                QString id = QString::fromStdString(book.getId());
                QString title = QString::fromStdString(book.getTitle());
                QString author = QString::fromStdString(book.getAuthor());

                // So sánh không phân biệt hoa/thường (CaseInsensitive)
                if (id.contains(kw, Qt::CaseInsensitive) ||
                    title.contains(kw, Qt::CaseInsensitive) ||
                    author.contains(kw, Qt::CaseInsensitive)) {

                    dem++;
                    ketQuaText += QString("▪ [%1] <b>%2</b><br>   <i>Tác giả: %3 | Số lượng: %4</i><br><br>")
                                      .arg(id).arg(title).arg(author).arg(book.getQuantity());
                }
            }

            if (dem > 0) {
                QMessageBox msgBox(this);
                msgBox.setWindowTitle(QString("Tìm thấy %1 kết quả").arg(dem));
                msgBox.setText("Danh sách phù hợp với từ khóa <b>'" + kw + "'</b>:<br><br>" + ketQuaText);
                msgBox.exec();
            } else {
                QMessageBox::warning(this, "Trống",
                                     "Không tìm thấy cuốn sách nào khớp với từ khóa <b>'" + kw + "'</b>!");
            }
        }
    }
    // =========================================================
    // 5. CHỨC NĂNG MƯỢN / TRẢ SÁCH
    // =========================================================
    else if (ten.contains("Mượn sách", Qt::CaseInsensitive) ||
             ten.contains("Trả sách", Qt::CaseInsensitive)) {
        // Nhúng thẳng vào nền chính thay vì mở cửa sổ riêng
        if (ten.contains("Trả sách", Qt::CaseInsensitive)) {
            muonTraWidget->chuyenTabTra();
        } else {
            muonTraWidget->chuyenTabMuon();
        }
        nganXepNoiDung->setCurrentIndex(1);
    }
    // =========================================================
    // CÁC CHỨC NĂNG KHÁC (Thống kê...)
    // =========================================================
    else {
        QMessageBox::information(this, "Chức năng", "Bạn đã chọn: " + tenChucNang + "\nChức năng đang phát triển.");
    }
}