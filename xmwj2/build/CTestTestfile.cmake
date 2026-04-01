# CMake generated Testfile for 
# Source directory: D:/vscode/xmwj2/s043DoubleBuffering-main
# Build directory: D:/vscode/xmwj2/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[SmokeTest]=] "D:/vscode/xmwj2/build/bin/main.exe")
set_tests_properties([=[SmokeTest]=] PROPERTIES  TIMEOUT "15" WORKING_DIRECTORY "D:/vscode/xmwj2/build/bin" _BACKTRACE_TRIPLES "D:/vscode/xmwj2/s043DoubleBuffering-main/CMakeLists.txt;23;add_test;D:/vscode/xmwj2/s043DoubleBuffering-main/CMakeLists.txt;0;")
subdirs("SnakeGame")
