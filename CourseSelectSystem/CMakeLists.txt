cmake_minimum_required(VERSION 3.16)
project(CourseSelectSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 查找 PostgreSQL 客户端库 libpq
find_package(PostgreSQL REQUIRED)

# 自动收集 src 下全部源文件；各成员新增业务模块 .cpp 后无需改动此文件
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(CourseSelectSystem ${PROJECT_SOURCES})

target_include_directories(CourseSelectSystem PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    ${PostgreSQL_INCLUDE_DIRS}
)

target_link_libraries(CourseSelectSystem PRIVATE ${PostgreSQL_LIBRARIES})

# 安装到系统：通过系统应用菜单运行（展示考核要求，不通过 QtCreator 直接运行）
include(GNUInstallDirs)
install(TARGETS CourseSelectSystem RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/desktop/CourseSelectSystem.desktop"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/applications"
        OPTIONAL)
