cmake_minimum_required(VERSION 3.10)
project(QUANLYTHUVIEN)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Tìm Qt6 (hoặc Qt5) – nếu có
find_package(Qt6 COMPONENTS Widgets)
if(NOT Qt6_FOUND)
    find_package(Qt5 COMPONENTS Widgets QUIET)
    if(Qt5_FOUND)
        set(QT_LIB Qt5::Widgets)
    endif()
endif()

# Tìm nlohmann/json
find_package(nlohmann_json REQUIRED)

# Thư mục include
include_directories(include)

# Tập hợp source files
set(SOURCES
    main.cpp
    src/models/Book.cpp
    src/models/Borrower.cpp
    src/models/user.cpp
    src/models/admin.cpp
    src/models/librarian.cpp
    src/services/BorrowReturnService.cpp
    src/services/FineCalculator.cpp
    src/services/TrackingService.cpp
    src/services/StatisticsService.cpp
    src/services/ReportGenerator.cpp
    src/patterns/Subject.cpp
    src/storage/DataManager.cpp
    src/utils/Date.cpp
    src/utils/helper.cpp
    src/library/LibraryManager.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

if(QT_LIB)
    target_link_libraries(${PROJECT_NAME} ${QT_LIB})
endif()
target_link_libraries(${PROJECT_NAME} nlohmann_json::nlohmann_json)