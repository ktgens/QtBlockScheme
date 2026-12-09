cmake_minimum_required(VERSION 3.16)
project(QtBlockScheme LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

if(WIN32)
    set(CMAKE_PREFIX_PATH "C:/Qt/5.15.0/msvc2019_64")
else()
    set(Qt5_DIR "/opt/homebrew/opt/qt@5/lib/cmake/Qt5")
endif()

find_package(Qt5 COMPONENTS Widgets REQUIRED)

# Поиск bison (yacc) и flex (lex) для ЛР 8
find_program(BISON_EXECUTABLE NAMES bison yacc
    HINTS "C:/msys64/usr/bin" "/opt/homebrew/opt/bison/bin" "/usr/bin"
    REQUIRED)
find_program(FLEX_EXECUTABLE NAMES flex lex
    HINTS "C:/msys64/usr/bin" "/opt/homebrew/opt/flex/bin" "/usr/bin"
    REQUIRED)

set(PARSER_OUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/parser_gen")
file(MAKE_DIRECTORY "${PARSER_OUT_DIR}")

set(BISON_OUT_CPP "${PARSER_OUT_DIR}/uml.tab.cpp")
set(BISON_OUT_HPP "${PARSER_OUT_DIR}/uml.tab.hpp")
set(FLEX_OUT_CPP  "${PARSER_OUT_DIR}/lex.yy.cpp")

add_custom_command(
    OUTPUT "${BISON_OUT_CPP}" "${BISON_OUT_HPP}"
    COMMAND "${BISON_EXECUTABLE}" -d -o "${BISON_OUT_CPP}" "${CMAKE_CURRENT_SOURCE_DIR}/parser/uml.y"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/parser/uml.y"
    COMMENT "Generating Yacc/Bison parser (uml.y)"
)

add_custom_command(
    OUTPUT "${FLEX_OUT_CPP}"
    COMMAND "${FLEX_EXECUTABLE}" -o "${FLEX_OUT_CPP}" "${CMAKE_CURRENT_SOURCE_DIR}/parser/uml.l"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/parser/uml.l" "${BISON_OUT_HPP}"
    COMMENT "Generating Lex/Flex lexer (uml.l)"
)

add_executable(QtBlockScheme
    main.cpp
    uml/UmlItem.h
    uml/UmlItem.cpp
    uml/UmlScene.h
    uml/UmlScene.cpp
    parser/uml_parser.h
    "${BISON_OUT_CPP}"
    "${FLEX_OUT_CPP}"
)

target_include_directories(QtBlockScheme PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/blockscheme"
    "${CMAKE_CURRENT_SOURCE_DIR}/uml"
    "${CMAKE_CURRENT_SOURCE_DIR}/parser"
    "${PARSER_OUT_DIR}"
)

target_link_libraries(QtBlockScheme PRIVATE Qt5::Widgets)
