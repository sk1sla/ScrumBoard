# Создаем исполняемый файл для тестов из board_test.cpp
add_executable(board_tests board_test.cpp)

# Линкуем его с нашей библиотекой (board_lib) и с Google Test
target_link_libraries(board_tests 
    PRIVATE 
    board_lib 
    GTest::gtest_main
)

# Регистрируем тесты, чтобы CTest их видел
include(GoogleTest)
gtest_discover_tests(board_tests)