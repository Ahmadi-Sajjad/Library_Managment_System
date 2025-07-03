cmake_minimum_required(VERSION 3.16)

project(LibraryManagmentSystem VERSION 0.1 LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/forms")


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets LinguistTools)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools)

set(TS_FILES LibraryManagmentSystem_en_US.ts) # This file is in the root, so path is fine

set(PROJECT_SOURCES
    src/main.cpp
    src/Mainwindow_Class_Functions.cpp
    src/Validation_Class_Functions.cpp
    src/BookCppFiles/TextBookManagement.cpp
    src/BookCppFiles/BookManagement.cpp
    src/BookCppFiles/MagazineManagement.cpp
    src/BookCppFiles/ReferenceBookManagement.cpp
    src/UserManagment.cpp
    src/MainWindowCppFiles/P9_BookManagment.cpp
    src/MainWindowCppFiles/P10_UserManagment.cpp
    include/Mainwindow_Class.hpp
    include/Validation_Class.hpp
    include/Book_Management_Class.hpp
    include/User_Managment_Class.hpp
    forms/mainwindow.ui   # AutoUic will now know to look in CMAKE_AUTOUIC_SEARCH_PATHS for this if triggered by an include
    resources.qrc
    ${TS_FILES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(LibraryManagmentSystem
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
    # Android specific properties for Qt 6
    # set_property(TARGET LibraryManagmentSystem APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
    #               ${CMAKE_CURRENT_SOURCE_DIR}/android)

    qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
else() # Qt 5
    if(ANDROID)
        add_library(LibraryManagmentSystem SHARED
            ${PROJECT_SOURCES}
        )
        # set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(LibraryManagmentSystem
            ${PROJECT_SOURCES}
        )
    endif()
    qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
endif()

target_include_directories(LibraryManagmentSystem PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}"
    # The following is automatically added by CMAKE_AUTOUIC/AUTOMOC for generated files:
    # "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_autogen/include"
)

target_link_libraries(LibraryManagmentSystem PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.LibraryManagmentSystem)
endif()
set_target_properties(LibraryManagmentSystem PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS LibraryManagmentSystem
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(LibraryManagmentSystem)
endif()
