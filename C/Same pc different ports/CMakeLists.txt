cmake_minimum_required(VERSION 3.16)

project(RadarDDS C)

find_package(CycloneDDS REQUIRED)

idlc_generate(
    TARGET TestData_lib
    FILES TestData.idl
)

add_executable(publisher publisher.c)
add_executable(subscriber subscriber.c)

target_link_libraries(
    publisher TestData_lib CycloneDDS::ddsc
)

target_link_libraries(
    subscriber TestData_lib CycloneDDS::ddsc
)