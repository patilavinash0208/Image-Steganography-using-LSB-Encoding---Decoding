# 🖼️ Image Steganography using LSB Encoding & Decoding

<div align="center">

![C](https://img.shields.io/badge/Language-C-blue?style=for-the-badge&logo=c)
![BMP](https://img.shields.io/badge/Format-BMP-orange?style=for-the-badge)
![LSB](https://img.shields.io/badge/Technique-LSB-green?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)

*Hide secrets in plain sight — pixel by pixel.*

</div>

---

## 📌 Overview

This project implements **Image Steganography** in C using the **Least Significant Bit (LSB)** technique. A secret file is hidden inside a BMP image by modifying the least significant bits of its pixels. The hidden data can later be extracted from the stego image without visibly affecting image quality.

> 🔍 The human eye cannot perceive the difference when only the LSB of each byte is altered — making this an ideal technique for covert data hiding.

---

## ✨ Features

- 🔐 **Encode** secret data inside BMP images
- 🔓 **Decode** hidden data from stego images
- 🧩 **LSB-based** data hiding technique
- 🪄 **Magic string** verification for integrity
- 📄 **Secret file extension** encoding
- 📏 **Secret file size** encoding
- 📦 **Secret file content** encoding
- 💻 **Command-line interface** for ease of use
- 👁️ **Preserves original image appearance**

---

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Core implementation |
| File Handling | Reading & writing BMP and secret files |
| Bitwise Operations | LSB manipulation |
| BMP Image Processing | Pixel-level access |
| Data Encoding & Decoding | Hiding and extracting data |

---

## 📁 Project Structure

```text
.
├── main.c          # Entry point & argument parsing
├── encode.c        # Encoding logic
├── encode.h        # Encoding function declarations
├── decode.c        # Decoding logic
├── decode.h        # Decoding function declarations
├── common.h        # Shared constants and macros
├── types.h         # Custom type definitions
└── README.md       # Project documentation
```

---

## ⚙️ Working Principle

### 🔬 LSB Technique

Only the **least significant bit** of each image byte is modified to store one bit of the secret data. Since the change is so minimal, the image looks identical to the naked eye.

```text
Original Byte  →  10110110
Secret Bit     →         1
Modified Byte  →  10110111
```

---

### 🔒 Encoding Process

```text
📷 Source BMP Image
        │
        ▼
📋 Copy BMP Header
        │
        ▼
🪄 Encode Magic String
        │
        ▼
📎 Encode Secret File Extension
        │
        ▼
📏 Encode Secret File Size
        │
        ▼
📦 Encode Secret File Data
        │
        ▼
🖼️ Generate Stego Image
```

---

### 🔓 Decoding Process

```text
🖼️ Stego Image
      │
      ▼
✅ Verify Magic String
      │
      ▼
📎 Extract File Extension
      │
      ▼
📏 Extract File Size
      │
      ▼
📦 Extract Secret Data
      │
      ▼
💾 Generate Output File
```

---

## 🚀 Getting Started

### Prerequisites

- GCC compiler
- Linux / macOS / Windows (with MinGW)

### 🔧 Compilation

```bash
gcc *.c -o steganography
```

---

## 💡 Usage

### 🔒 Encoding

```bash
./steganography -e beautiful.bmp secret.txt stego.bmp
```

| Argument | Description |
|---|---|
| `-e` | Flag for encoding mode |
| `beautiful.bmp` | Source (cover) BMP image |
| `secret.txt` | File to hide inside the image |
| `stego.bmp` | Output stego image |

### 🔓 Decoding

```bash
./steganography -d stego.bmp
```

| Argument | Description |
|---|---|
| `-d` | Flag for decoding mode |
| `stego.bmp` | Stego image to extract data from |

---

## 🖥️ Sample Execution

### Encode

```bash
$ ./steganography -e beautiful.bmp secret.txt stego.bmp
Encoding done successfully
```

### Decode

```bash
$ ./steganography -d stego.bmp
Decoding done successfully
```

---

## 📚 Learning Outcomes

Through this project, hands-on experience was gained in:

- ⚡ Bitwise Operations
- 📂 File Handling in C
- 🖼️ BMP Image Processing
- 🔐 LSB Data Encoding
- 🔍 Data Extraction Techniques
- 💻 Command Line Argument Processing
- 🧱 Modular Programming
- 🐛 Debugging and Testing

---

## 🌍 Applications

- 🔒 Secure Communication
- 🏷️ Digital Watermarking
- 🕵️ Data Hiding
- 🛡️ Information Security
- 🎓 Cybersecurity Fundamentals

---

## 🔮 Future Enhancements

- [ ] 🖼️ Support PNG and JPEG images
- [ ] 🔑 Encrypt secret data before encoding
- [ ] 🔐 Password-protected extraction
- [ ] 🖥️ GUI-based application
- [ ] 📦 Support for larger file sizes

---

## 👨‍💻 Author

**Avinash Patil**

[![GitHub](https://img.shields.io/badge/GitHub-patilavinash0208-181717?style=for-the-badge&logo=github)](https://github.com/patilavinash0208)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-Avinash%20Patil-0A66C2?style=for-the-badge&logo=linkedin)](https://www.linkedin.com/in/avinash-patil-873b9b227)

---

<div align="center">

⭐ **If you found this project useful, consider giving it a star!** ⭐

</div>
