# Password Strength Checker

A small C program that rates a password as weak, moderate or strong.

**Do not enter a real password.** The text is visible as you type. This is a learning project: it does not detect dictionary words or leaked passwords.

## Download

Get the file for your system from the **Releases** page of this repository.

- **Windows:** run `password_checker-windows.exe`. SmartScreen may warn because the file is unsigned.
- **Linux (x86-64):** `chmod +x password_checker-linux && ./password_checker-linux`
- **macOS (Apple Silicon):** `chmod +x password_checker-macos && ./password_checker-macos`. If it is blocked, allow it in System Settings > Privacy & Security.

## Build from source

    gcc password_checker.c -o password_checker -lm
