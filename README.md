# RetroPad - Classic Windows Notepad Clone

A faithful recreation of Windows Notepad written in classic Petzold-style C, reminiscent of early Windows programming books.

This project was created using **Claude AI** and **ChatGPT**, following the inspiration from Dave W. Plummer's video: [Microsoft "Improved" Notepad. I Un-Improved It.](https://youtu.be/bmBd39OwvWg?si=Uv7Tl50idHTCGPxS)

## Features

- **Complete File Operations**: New, Open, Save, Save As
- **Full Edit Menu**: Undo, Cut, Copy, Paste, Delete, Select All, Time/Date
- **Search Functions**: Find, Find Next, Replace, Go To Line
- **Format Options**: Word Wrap toggle, Font selection
- **Modern Conveniences**: Keyboard accelerators, modified file tracking

## Building RetroPad

### Prerequisites

- MinGW-w64 or similar Windows C compiler
- GNU Make
- Windows SDK headers (usually included with MinGW)

### Build Steps

1. **Generate the Icon File** (Choose one method):

   **Method A - Using the included Python script (Recommended)**:
   ```bash
   python create_icon.py
   ```
   This creates a simple but valid retropad.ico file with no external dependencies.

   **Method B - Using ImageMagick**:
   ```bash
   convert -background none -density 256 icon_design.svg -define icon:auto-resize=256,128,64,48,32,16 retropad.ico
   ```

   **Method C - Online Converter**:
   - Save the SVG icon design to a file
   - Upload to https://convertio.co/svg-ico/ or https://cloudconvert.com/svg-to-ico
   - Download as `retropad.ico`

   **Method D - Skip Icon (Temporary)**:
   - Comment out line 8 in `resource.rc`: `// IDI_RETROPAD ICON "retropad.ico"`
   - The program will use a default Windows icon

2. **Compile the Project**:

   ```bash
   make
   ```

   This will:
   - Compile all C source files
   - Compile the resource script
   - Link everything into `retropad.exe`

3. **Clean Build Artifacts**:

   ```bash
   make clean
   ```

4. **Rebuild from Scratch**:

   ```bash
   make rebuild
   ```

### File Structure

```
retropad/
├── retropad.c          # Main application and WinMain
├── retropad.h          # Main header with global definitions
├── editor.c            # Edit control management
├── editor.h            # Editor function prototypes
├── file_ops.c          # File I/O operations
├── file_ops.h          # File operation prototypes
├── menu_handlers.c     # Menu command handlers
├── menu_handlers.h     # Menu handler prototypes
├── dialogs.c           # Dialog box implementations
├── dialogs.h           # Dialog prototypes
├── resource.rc         # Resource script (menus, dialogs)
├── retropad.ico        # Application icon
├── create_icon.py      # Python script to generate icon
├── Makefile            # Build script
└── README.md           # This file
```

## Usage

Run `retropad.exe` like you would run Notepad. All standard keyboard shortcuts work:

- **Ctrl+N**: New file
- **Ctrl+O**: Open file
- **Ctrl+S**: Save file
- **Ctrl+F**: Find
- **F3**: Find Next
- **Ctrl+H**: Replace
- **Ctrl+G**: Go to line
- **F5**: Insert time/date
- **Ctrl+Z**: Undo
- **Ctrl+X/C/V**: Cut/Copy/Paste
- **Ctrl+A**: Select all

## Troubleshooting

**If you get "file format not recognized" during linking:**
- Make sure you're using the updated Makefile with `-O coff` flag for windres
- Try `make clean` then `make`

**If you get "windres: syntax error":**
- Ensure you have a valid `retropad.ico` file (use `python create_icon.py`)
- Or comment out the icon line in `resource.rc`

**If the program crashes on startup:**
- Check that `resource.rc` compiled correctly
- Verify the icon file exists if you're using one

## Code Style

This project follows Charles Petzold's classic Windows programming style:

- Primarily C (not C++), with `.c` extensions
- Hungarian notation for Windows handles (`hwnd`, `hInstance`, etc.)
- Clear separation of concerns across multiple files
- Win32 API calls with minimal wrapper libraries
- Traditional message-based Windows programming
- Extensive comments for educational purposes

## Technical Details

- **Platform**: Win32 (Windows 95 and later)
- **Language**: C (with Windows extensions)
- **GUI Framework**: Pure Win32 API
- **Build System**: GNU Make
- **Resource Compiler**: windres (MinGW)

## Limitations

- Printing functionality is not implemented (as per original requirements)
- Find/Replace uses simple text matching (not regex)
- No advanced encoding support (uses system ANSI/Unicode)

## License

This is educational/demonstration code. Feel free to use and modify as needed.

## Credits

- Written by AI (Claude & ChatGPT) in the spirit of Charles Petzold's *Programming Windows* series
- Inspired by [Dave W. Plummer](https://www.youtube.com/@DavesGarage) and his excellent video on rebuilding Notepad
- Created as a learning exercise in classic Windows programming techniques

## Contributing

This is primarily an educational project, but suggestions and improvements are welcome! Feel free to:
- Report issues
- Suggest enhancements
- Submit pull requests
- Use this as a learning resource

---

**Note**: This project demonstrates traditional Win32 API programming techniques. While these methods are somewhat dated, they provide excellent insight into how Windows applications work at a fundamental level.
