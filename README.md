# STACCTON
A windows console contact and emergency hotline directory, written in c++.

## Prerequisites
- Windows
- C++17 compiler (e.g. MinGW-w64 `g++`)

## Build and Run
1. Compile the application at the root folder:
```ps
g++ -std=c++17 Source.cpp -o STACCTON.exe
```
2. Run the executable:
```
.\STACCTON.exe
```

## Features
- Load and save contact records
- Browse paginated contact lists, sorted alphabetically
- Filter by contact types (Emergency Hotline and Regular Contacts)
- Create, Read, Update and Delete contact records

## Known Limitations
- Console App only works on Windows system due to the usage of Windows shell commands.
- Lookups match exact contact names and are case-sensitive

## Documentation
- [STACCTON Documentation (PDF)](assets/STACCTON-Documentation.pdf)
