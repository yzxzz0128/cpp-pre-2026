@echo off
setlocal
cd /d "%~dp0\.."
if not exist cpp_pre.exe (
    echo Please run build.bat first.
    exit /b 1
)
copy /y data\equipment.txt tests\data_work.txt >nul
copy /y data\equipment.txt tests\data_edge.txt >nul
echo Running unit tests...
g++ -std=c++17 -Wall -Wextra -Iinclude tests\list_unit.cpp src\list.cpp -o tests\list_unit.exe || exit /b 1
tests\list_unit.exe || exit /b 1
g++ -std=c++17 -Wall -Wextra -Iinclude tests\util_unit.cpp src\util.cpp -o tests\util_unit.exe || exit /b 1
tests\util_unit.exe || exit /b 1
echo Running interaction tests...
for %%T in (basic crud bad missing empty savefail invalid_menu borrow_date add_invalid eof empty_ops bom query_cat query_borrower b05 r04) do (
    cpp_pre.exe < tests\input_%%T.txt > tests\output_%%T.txt 2>&1
)
echo Tests finished. Outputs are in tests\output_*.txt
endlocal
