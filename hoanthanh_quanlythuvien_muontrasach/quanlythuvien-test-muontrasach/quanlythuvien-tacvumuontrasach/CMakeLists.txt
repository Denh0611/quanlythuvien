cmake_minimum_required(VERSION 3.16)
project(QUANLYTHUVIEN LANGUAGES CXX)

# --- CẤU HÌNH C++ STANDARD ---
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- CẤU HÌNH MOC/UIC/RCC CHO QT ---
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# --- TÌM VÀ LIÊN KẾT GÓI QT (ƯU TIÊN QT6, FALLBACK SANG QT5) ---
find_package(Qt6 COMPONENTS Widgets PrintSupport QUIET)
if(Qt6_FOUND)
    set(QT_LIB Qt6::Widgets Qt6::PrintSupport)
else()
    find_package(Qt5 COMPONENTS Widgets PrintSupport REQUIRED)
    set(QT_LIB Qt5::Widgets Qt5::PrintSupport)
endif()

# --- KHAI BÁO CÁC DANH SÁCH FILE SỐNG/HEADER/DỮ LIỆU ---
set(CORE_SOURCES
    scr/models/Book.cpp
    scr/models/Borrower.cpp
    scr/models/user.cpp
    scr/models/admin.cpp
    scr/models/librarian.cpp
    scr/services/BorrowReturnService.cpp
    scr/services/FineCalculator.cpp
    scr/services/TrackingService.cpp
    scr/services/StatisticsService.cpp
    scr/services/ReportGenerator.cpp
    scr/patterns/Subject.cpp
    scr/storage/DataManager.cpp
    scr/utils/Date.cpp
    scr/utils/helper.cpp
    scr/library/LibraryManager.cpp
    scr/ui/LoginWindow.cpp
    scr/ui/CuaSoChinh.cpp
    scr/ui/BangDieuHuong.cpp
    scr/ui/BangDieuKhien.cpp
    scr/ui/ThanhTimKiem.cpp
    scr/ui/TheChucNang.cpp
    scr/ui/AddUserDialog.cpp
    scr/ui/AddEditBookDialog.cpp
    scr/ui/MuonTraSachWidget.cpp
)

set(CORE_HEADERS
    include/models/Book.h
    include/models/Borrower.h
    include/models/user.h
    include/models/admin.h
    include/models/librarian.h
    include/services/BorrowReturnService.h
    include/services/FineCalculator.h
    include/services/TrackingService.h
    include/services/StatisticsService.h
    include/services/ReportGenerator.h
    include/patterns/Subject.h
    include/patterns/Observer.h
    include/storage/DataManager.h
    include/utils/Date.h
    include/utils/helper.h
    include/library/LibraryManager.h
    include/ui/LoginWindow.h
    include/ui/CuaSoChinh.h
    include/ui/BangDieuHuong.h
    include/ui/BangDieuKhien.h
    include/ui/ThanhTimKiem.h
    include/ui/TheChucNang.h
    include/ui/AddUserDialog.h
    include/ui/AddEditBookDialog.h
    include/ui/MuonTraSachWidget.h
)

set(EXTRA_FILES
    data/books.json
    data/borrowers.json
    data/users.json
    README.md
)

# --- TẠO FILE THỰC THI (EXECUTABLE) ---
add_executable(${PROJECT_NAME}
    main.cpp
    ${CORE_SOURCES}
    ${CORE_HEADERS}
    ${EXTRA_FILES}
)

# --- THÊM ĐƯỜNG DẪN INCLUDE ---
# Dùng target_include_directories hiện đại hơn include_directories toàn cục
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/scr
)

# --- LIÊN KẾT CÁC THƯ VIỆN QT ---
target_link_libraries(${PROJECT_NAME} PRIVATE ${QT_LIB})