# RetroPad - Classic Windows Notepad Clone

A faithful recreation of Windows Notepad written in classic Petzold-style C, reminiscent of early Windows programming books.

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

1. **Generate the Icon File**:
   
   The icon needs to be created from an SVG design. You can use ImageMagick or an online converter:
   
   ```bash
   # Using ImageMagick (if available)
   convert -background none -density 256 icon_design.svg -define icon:auto-resize=256,128,64,48,32,16 retropad.ico
   ```
   
   Alternatively, use an online SVG to ICO converter like:
   - https://convertio.co/svg-ico/
   - https://cloudconvert.com/svg-to-ico
   
   Save the result as `retropad.ico` in the project directory.
   
   **Quick Alternative**: If you don't have an ICO file, you can temporarily comment out the icon line in `resource.rc` and the program will use a default Windows icon.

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
- **Resource Compiler**: windres

## Limitations

- Printing functionality is not implemented (as per requirements)
- Find/Replace uses simple text matching (not regex)
- No advanced encoding support (uses system ANSI/Unicode)

## License

This is educational/demonstration code. Feel free to use and modify as needed.

## Credits

Written in the spirit of Charles Petzold's "Programming Windows" series, which taught a generation of programmers how to write Windows applications.
