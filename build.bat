@echo off

clang -Wno-deprecated-declarations -std=c11 -o main.exe main.c && main.exe
