# CMakeList.txt : CMake project for VectorTest, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10...4.4.2)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

set(PROJECT_NAME "VectorTest")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project (${PROJECT_NAME} VERSION 1.0.0
	DESCRIPTION "2A - Vector Test"
	LANGUAGES CXX)

if(WIN32)
    set(RESOURCE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/resources/windows/VectorTest.rc")
endif()

# Add source to this project's executable.
add_executable (${PROJECT_NAME})

file(GLOB SRC_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

target_sources(${PROJECT_NAME}
    PRIVATE
        ${SRC_FILES}
        ${RESOURCE_FILES}
)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)

set_target_properties(${PROJECT_NAME}
    PROPERTIES VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR})

target_include_directories(${PROJECT_NAME}
    PRIVATE
        "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

target_compile_options(${PROJECT_NAME} PRIVATE
    "$<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU,Clang>>:-Wall;-Wextra;-Wpedantic>"
)

# =================================================================================================

include(GNUInstallDirs)

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

set(CPACK_PACKAGE_NAME "VectorTest")
set(CPACK_PACKAGE_VENDOR "McNylo")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Milestone 2A Project - Vector Test")
set(CPACK_PACKAGE_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(CPACK_PACKAGE_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(CPACK_PACKAGE_VERSION_PATCH ${PROJECT_VERSION_PATCH})
set(CPACK_PACKAGE_CONTACT "mcnyloyt@gmail.com")
set(CPACK_RESOURCE_FILE_LICENSE
    "${CMAKE_SOURCE_DIR}/LICENSE"
)

install(
    FILES "${CMAKE_SOURCE_DIR}/LICENSE"
    DESTINATION .
)

if (WIN32)
    set(CPACK_GENERATOR "NSIS;ZIP")
    set(CPACK_NSIS_MODIFY_PATH ON)
    set(CPACK_PACKAGE_EXECUTABLES "VectorTest" "VectorTest")
    set(CPACK_CREATE_DESKTOP_LINKS "VectorTest")
    set(CPACK_NSIS_MUI_ICON "${CMAKE_SOURCE_DIR}/resources/windows/VectorTest.ico")
    set(CPACK_NSIS_MUI_UNIICON "${CMAKE_SOURCE_DIR}/resources/windows/VectorTest.ico")
    set(CPACK_NSIS_INSTALLED_ICON_NAME "bin/VectorTest.exe")

elseif (APPLE)
    set(CPACK_GENERATOR "productbuild;TGZ")
    set(CPACK_PACKAGING_INSTALL_PREFIX "/usr/local")
    set(CPACK_PRODUCTBUILD_IDENTIFIER "com.mcnylo.vectortest")

elseif (UNIX)
    set(CPACK_GENERATOR "DEB;RPM;TGZ")
    set(CPACK_PACKAGING_INSTALL_PREFIX "/usr")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER ${CPACK_PACKAGE_CONTACT})
    set(CPACK_DEBIAN_PACKAGE_SECTION "utils")
    set(CPACK_RPM_PACKAGE_LICENSE "MIT")

endif()

include(CPack)