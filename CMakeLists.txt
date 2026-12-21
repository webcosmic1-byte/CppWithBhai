cmake_minimum_required(VERSION 3.16)
project(groqchat LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)

include(FetchContent)
set(CROW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CROW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CROW_USE_BOOST OFF CACHE BOOL "" FORCE)
FetchContent_Declare(Crow
  GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
  GIT_TAG v1.2.1)
FetchContent_MakeAvailable(Crow)

add_executable(server
  src/main.cpp
  src/routes_static.cpp
  src/routes_chat.cpp
  src/routes_files.cpp
  src/groq.cpp
  src/store.cpp
  src/upload.cpp
  src/export_text.cpp
  src/export_pdf.cpp
  src/pdf_extract.cpp)

target_include_directories(server PRIVATE src)
target_link_libraries(server PRIVATE Crow::Crow CURL::libcurl nlohmann_json::nlohmann_json)
