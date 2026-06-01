#!/bin/bash

# Создаём папки
mkdir -p src/core src/rating src/async src/ui

# CMakeLists.txt
cat > CMakeLists.txt << 'EOF'
cmake_minimum_required(VERSION 3.20)
project(LabAccounting)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.cpp
    src/core/Student.cpp
    src/core/Group.cpp
    src/core/LabWork.cpp
    src/rating/RatingCalculator.cpp
    src/async/DeadlineChecker.cpp
    src/async/ReportGenerator.cpp
    src/ui/ConsoleUI.cpp
)

add_executable(lab_accounting ${SOURCES})
target_compile_options(lab_accounting PRIVATE -fcoroutines)
target_link_libraries(lab_accounting pthread)
EOF

# src/main.cpp
cat > src/main.cpp << 'EOF'
#include "ui/ConsoleUI.h"
int main() {
    ConsoleUI ui;
    ui.run();
    return 0;
}
EOF

# src/ui/ConsoleUI.h
cat > src/ui/ConsoleUI.h << 'EOF'
#pragma once
class ConsoleUI {
public:
    void run();
};
EOF

echo "Файлы созданы. Запусти сборку:"
echo "cd ~/lab_accounting/build && rm -rf * && cmake .. && make && ./lab_accounting"
