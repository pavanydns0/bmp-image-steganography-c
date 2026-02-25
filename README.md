# 🔐 Image Steganography in C

A command-line based Image Steganography project implemented in C using the Least Significant Bit (LSB) technique to hide secret text inside a BMP image.

---

## 📖 About The Project

This project demonstrates how secret data can be hidden inside an image file without visibly altering the image.

It works by modifying the Least Significant Bit of pixel values in a BMP image to embed secret text data.

This project strengthens concepts of:
- File handling (binary files)
- Bitwise operations
- Pointer manipulation
- BMP file structure understanding
- Low-level memory handling

---

## 🛠 Technologies Used

- C Programming
- GCC Compiler
- Bitwise Operators
- File Handling (fopen, fread, fwrite)
- Structures

---

## 📂 Project Structure

```
steganography/
│
├── encode.c
├── decode.c
├── encode.h
├── decode.h
├── types.h
├── main.c
├── Makefile
├── sample.bmp
├── secret.txt
└── README.md
```

---

## ⚙️ How It Works

### Encoding Process
1. Reads source BMP image
2. Validates BMP header
3. Embeds:
   - Magic string
   - Secret file extension
   - Secret file size
   - Secret file data
4. Generates stego image

### Decoding Process
1. Reads stego image
2. Extracts magic string
3. Extracts file extension
4. Extracts hidden data
5. Recreates secret file

---

## 🖥️ Compilation

```bash
gcc *.c -o stego
```

OR if using Makefile:

```bash
make
```

---

## ▶️ Execution

### 🔹 Encoding

```bash
./stego -e sample.bmp secret.txt output.bmp
or
./a.out -e sample.bmp secret.txt output.bmp
```

### 🔹 Decoding

```bash
./stego -d output.bmp extracted.txt
or
./a.out -d output.bmp extracted.txt
```

---

## 📸 Sample Output

### Encoding

```
INFO: Opening required files...
INFO: Checking capacity...
INFO: Encoding magic string...
INFO: Encoding secret file extension...
INFO: Encoding secret file size...
INFO: Encoding secret file data...
INFO: Encoding Done Successfully!
```

### Decoding

```
INFO: Opening required files...
INFO: Decoding magic string...
INFO: Decoding secret file extension...
INFO: Decoding secret file size...
INFO: Decoding secret file data...
INFO: Decoding Done Successfully!
```

After decoding, the extracted file will contain the original hidden message.

---

## 🎯 Key Concepts Demonstrated

- Binary file processing
- LSB bit manipulation
- Struct-based design
- Error handling in C
- Modular programming using header files

---

## 🚀 Future Improvements

- Support for PNG images
- Password-protected encoding
- GUI-based version
- Support for larger file formats

---

## 👨‍💻 Author

Pavan  
B.Tech Graduate | Embedded Systems Enthusiast  
Focused on C Programming & Low-Level Systems

---
