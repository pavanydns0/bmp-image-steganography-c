# 🖼️ BMP Image Steganography in C

A C-based implementation of **LSB (Least Significant Bit) Image Steganography** for securely encoding and decoding secret files within BMP images.

---

## 📌 Project Overview

This project demonstrates how secret data can be hidden inside a BMP image using the **Least Significant Bit (LSB)** technique.

The program allows:

- 🔐 Encoding a secret file into a BMP image  
- 🔓 Decoding hidden data from a stego image  
- 🧾 Preserving file extension and file size  
- 🧠 Magic string verification for integrity check  

This project focuses on low-level file handling and bit manipulation in C.

---

## 🛠️ Technologies Used

- C Programming
- File Handling (fopen, fread, fwrite, fseek, ftell)
- Bitwise Operations
- BMP File Structure Understanding
- Command-line Argument Parsing
- Modular Programming Design

---

## 📂 Project Structure

⚙️ Compilation
gcc main.c encode.c decode.c -o stego

🚀 Usage
🔐 Encoding
./stego -e input.bmp secret.txt output.bmp


Example:

./stego -e beautiful.bmp secret.txt stego.bmp

🔓 Decoding
./stego -d stego.bmp


With custom output name:

./stego -d stego.bmp output.txt
🧠 How It Works

Reads BMP header (54 bytes)

Encodes:

Magic string

Secret file extension

Secret file size

Secret file data

Uses LSB substitution technique

Copies remaining image data unchanged

👨‍💻 Author

Pavan
C Programming & Embedded Systems Enthusiast
