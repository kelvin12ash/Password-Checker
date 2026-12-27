# Password Strength Checker

A small C program that rates a password as weak, moderate or strong.

**Do not enter a real password.** The text is visible as you type. This is a learning project: it does not detect dictionary words or leaked passwords.

## Download

Get the file for your system from the **Releases** page of this repository(only windows).

- **Windows:** run `password_checker-windows.exe`. SmartScreen may warn because the file is unsigned..

## Build from source

    gcc password_checker.c -o password_checker -lm
