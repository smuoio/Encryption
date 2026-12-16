cmake_minimum_required(VERSION 3.10)

# Set some basic project attributes
project (Encryption
	VERSION 0.1
	DESCRIPTION "A Hello World Project")
find_package(OpenSSL REQUIRED)

# This project will output an executable file
add_executable(${PROJECT_NAME} Encryption.cpp)
target_link_libraries(Encryption PRIVATE OpenSSL::Crypto)
# Create a simple configuration header
configure_file(config.h.in config.h)

# Include the configuration header in the build
#target_include_directories(${PROJECT_NAME} PUBLIC "${PROJECT_BINARY_DIR}")

# Include the configuration header in the build
target_include_directories(
    Encryption
    
    PRIVATE ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${PROJECT_SOURCE_DIR}/src
    
)

target_include_directories(${PROJECT_NAME} PUBLIC "${PROJECT_BINARY_DIR}")

target_sources(
Encryption
#header files
PRIVATE ${PROJECT_SOURCE_DIR}/include/Encryption.hpp
#source files
PRIVATE ${PROJECT_SOURCE_DIR}/src/Encryption_impl.cpp

)
