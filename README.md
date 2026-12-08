# Image Steganography Using C (LSB Technique)

## 📌 Project Overview

Image Steganography is a technique used to hide secret information inside an image without creating noticeable changes to the original image.

This project is implemented in **C language** using the **Least Significant Bit (LSB) technique** to hide secret files inside BMP images.

The project supports hiding different types of files, such as:

- Text files (`.txt`)
- Audio files (`.mp3`)
- Image files (`.jpg`, `.jpeg`)
- C source files (`.c`)
- Other file types

The encoded BMP image can be used to retrieve the original secret file through the decoding process.

## 🚀 Features

- Hide different types of files inside BMP images.
- Supports text, audio, image, source code, and other file formats.
- Uses the Least Significant Bit (LSB) technique.
- Extracts the original secret file from the encoded BMP image.
- Preserves the secret file extension during encoding and decoding.
- Uses a magic string to identify encoded data.
- Supports encoding and decoding through command-line arguments.
- File handling using standard C library functions.

## 🛠️ Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Image Format:** BMP
- **Technique:** Least Significant Bit (LSB)
- **Platform:** Linux / Ubuntu

## 📂 Project Structure

```text
Steganography/
│
├── main.c
├── encode.c
├── encode.h
├── decode.c
├── decode.h
├── types.h
│
├── sample.bmp
├── secret.txt
│
└── README.md
```

## ⚙️ Working Principle

This project uses the Least Significant Bit (LSB) technique.

### Encoding Process

1. Read the source BMP image.
2. Read the secret file.
3. Extract the secret file extension.
4. Check whether the BMP image has enough capacity.
5. Copy the BMP header into the output image.
6. Encode the magic string to identify the hidden data.
7. Encode the secret file extension.
8. Encode the secret file size.
9. Encode the secret file data into the LSBs of the image pixels.
10. Generate the final stego image.

### Decoding Process

1. Read the encoded BMP image.
2. Skip the BMP header.
3. Decode and verify the magic string.
4. Extract the secret file extension.
5. Extract the secret file size.
6. Decode the hidden file data.
7. Reconstruct the original secret file.
8. Save the extracted file with its original extension.

## 💻 Compilation

Compile the project using GCC:

```bash
gcc *.c
```

## ▶️ Execution

### 1. Encoding

```bash
./a.out -e <source_image.bmp> <secret_file>
```

Example:

```bash
./a.out -e beautiful.bmp song.mp3
```

This hides `song.mp3` inside `beautiful.bmp`.

To specify an output BMP filename:

```bash
./a.out -e beautiful.bmp song.mp3 output.bmp
```

### 2. Decoding

```bash
./a.out -d <stego_image.bmp>
```

Example:

```bash
./a.out -d output.bmp
```

To specify an output filename:

```bash
./a.out -d output.bmp extracted.mp3
```

## 📸 Sample Execution

### Encoding

```text
./a.out -e beautiful.bmp secret.txt

INFO: Opening required files
INFO: Checking image capacity
INFO: Encoding magic string
INFO: Encoding secret file extension
INFO: Encoding secret file size
INFO: Encoding secret file data
INFO: Encoding completed successfully
```

### Decoding

```text
./a.out -d steged_img.bmp

INFO: Opening encoded image
INFO: Decoding magic string
INFO: Decoding secret file extension
INFO: Decoding secret file size
INFO: Decoding secret file data
INFO: Decoding completed successfully
```

*Note: Sample messages are illustrative. Actual output depends on your implementation.*

## 🎯 Applications

- Secure file sharing.
- Hiding confidential information inside images.
- Data hiding techniques.
- Understanding image processing concepts.
- Learning bitwise operations and file handling in C.

## 📚 Concepts Learned

Through this project, I gained practical knowledge of:

- File handling in C.
- Binary file operations.
- Bitwise operators.
- Least Significant Bit (LSB) manipulation.
- Command-line argument handling (`argc`, `argv`).
- Dynamic memory and data management.
- Structures and header files.
- Encoding and decoding techniques.
- BMP image file structure.

## 🔮 Future Enhancements

- Support for additional image formats.
- Password-based data protection.
- Improved data integrity verification.
- Additional security mechanisms.

## 👨‍💻 Author

**Sagar Bedre**

C Programming | Embedded Systems | Software Development

---

⭐ If you find this project interesting, feel free to explore the repository!
