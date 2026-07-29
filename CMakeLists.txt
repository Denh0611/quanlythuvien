cmake_minimum_required(VERSION 3.16)
project(QUANLYTHUVIEN LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Widgets)
if(NOT Qt6_FOUND)
    find_package(Qt5 COMPONENTS Widgets REQUIRED)
    set(QT_LIB Qt5::Widgets)
else()
    set(QT_LIB Qt6::Widgets)
endif()

include_directories(include)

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
    scr/ui/BookFormWidget.cpp
    scr/ui/BookSearchWidget.cpp
    scr/ui/BookDeleteWidget.cpp
    scr/ui/BookEditWidget.cpp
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
    include/ui/BookFormWidget.h
    include/ui/BookSearchWidget.h
    include/ui/BookDeleteWidget.h
    include/ui/BookEditWidget.h
)

set(EXTRA_FILES
    data/books.json
    data/borrowers.json
    data/users.json
    README.md
    .gitignore
)

add_executable(${PROJECT_NAME}
    main.cpp
    ${CORE_SOURCES}
    ${CORE_HEADERS}
    ${EXTRA_FILES}
)
target_link_libraries(${PROJECT_NAME} PRIVATE ${QT_LIB})