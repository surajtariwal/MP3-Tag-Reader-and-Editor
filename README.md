# MP3-Tag-Reader-and-Editor
A C-based MP3 Tag Reader and Editor that parses and modifies ID3 metadata from MP3 files using low-level binary file handling

📌 Overview

This project implements a MP3 Tag Reader and Editor in C that reads and modifies metadata (ID3 tags) from MP3 files.

It demonstrates strong understanding of:
Binary file handling
File pointers (fseek, ftell)
Structures
Dynamic memory management
Parsing file formats

🚀 Features

📖 Read ID3 metadata from MP3 files
Title
Artist
Album
Year
Genre

✏️ Edit and update tag fields

💾 Safe file modification

🧠 Binary-level file parsing

📂 Command-line interface

🛠 Technologies Used

C Programming
File Handling (fopen, fseek, fread, fwrite)
Structures
Dynamic Memory Allocation
Linux / GCC

⚙️ How It Works

Opens MP3 file in binary mode.
Reads ID3 tag header.
Parses metadata frames (Title, Artist, Album, etc.).
Displays extracted information.
Allows user to modify selected fields.
Writes updated metadata back to file safely.

🏗 Project Structure
main.c
read.c
edit.c
header.h
Makefile

▶️ How to Compile & Run
make
./mp3_tag_reader sample.mp3
