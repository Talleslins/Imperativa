cmake_minimum_required(VERSION 3.10)
project(meu_app C)

set(CMAKE_C_STANDARD 99)


find_path(XLSXWRITER_INCLUDE_DIR xlsxwriter.h)


find_library(XLSXWRITER_LIBRARY xlsxwriter)


if(NOT XLSXWRITER_INCLUDE_DIR OR NOT XLSXWRITER_LIBRARY)
    message(FATAL_ERROR "Biblioteca libxlsxwriter não encontrada!")
endif()


include_directories(${XLSXWRITER_INCLUDE_DIR})


add_executable(meu_app src/conversor_xlsx.c)


target_link_libraries(meu_app ${XLSXWRITER_LIBRARY} z)