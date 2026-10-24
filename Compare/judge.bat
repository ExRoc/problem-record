@echo off
g++ -g -std=c++17 -O2 -Wall -Wextra -Werror my.cpp -o my.exe       || (pause & exit /b)
g++ -g -std=c++17 -O2 right.cpp -o right.exe                       || (pause & exit /b)
g++ -g -std=c++17 -O2 data.cpp -o data.exe                         || (pause & exit /b)
:loop
	data.exe > test.txt
	right.exe < test.txt > right_ans.txt
	my.exe < test.txt > my_ans.txt 2> debug.txt
	fc right_ans.txt my_ans.txt
	if not errorlevel 1 goto loop
pause
goto loop