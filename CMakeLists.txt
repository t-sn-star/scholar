cmake_minimum_required(VERSION 3.20)

project(ScholarSync VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql PrintSupport)

qt_add_executable(ScholarSync
    src/main.cpp
    src/database/DatabaseManager.cpp
    src/database/DatabaseManager.h
    src/models/Profile.h
    src/models/Scholarship.h
    src/services/ExportService.cpp
    src/services/ExportService.h
    src/services/ScholarshipService.cpp
    src/services/ScholarshipService.h
    src/services/ThemeService.cpp
    src/services/ThemeService.h
    src/viewmodels/DashboardViewModel.cpp
    src/viewmodels/DashboardViewModel.h
    src/widgets/CalendarWidget.cpp
    src/widgets/CalendarWidget.h
    src/widgets/DayPanel.cpp
    src/widgets/DayPanel.h
    src/widgets/FilterPanel.cpp
    src/widgets/FilterPanel.h
    src/widgets/MainWindow.cpp
    src/widgets/MainWindow.h
    src/widgets/SetupWizard.cpp
    src/widgets/SetupWizard.h
    src/widgets/ScholarshipCard.cpp
    src/widgets/ScholarshipCard.h
    src/widgets/StatsView.cpp
    src/widgets/StatsView.h
    src/widgets/TrackerWidget.cpp
    src/widgets/TrackerWidget.h
)

target_include_directories(ScholarSync PRIVATE src)
target_link_libraries(ScholarSync PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Sql Qt6::PrintSupport)

if(WIN32)
    set_target_properties(ScholarSync PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
