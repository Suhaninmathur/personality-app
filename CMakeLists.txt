cmake_minimum_required(VERSION 3.14)
project(personality_app CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Fetch Crow (header-only) ---
include(FetchContent)

FetchContent_Declare(
    crow
    GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
    GIT_TAG        v1.2.0
)
FetchContent_MakeAvailable(crow)

# --- Find Asio (required by Crow) ---
find_package(Threads REQUIRED)

add_executable(personality_app src/main.cpp)

target_link_libraries(personality_app
    PRIVATE
        Crow::Crow
        Threads::Threads
)

# Render exposes PORT env var; default 8080
target_compile_definitions(personality_app PRIVATE DEFAULT_PORT=8080)
