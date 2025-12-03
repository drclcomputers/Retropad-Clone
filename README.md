# RetroPad - Classic Windows Notepad Clone

A faithful recreation of Windows Notepad written in classic Petzold-style C, reminiscent of early Windows programming books.  
This project was created using **Claude AI** and **ChatGPT**, following the inspiration from Dave W. Plummer's video: [Creating a Notepad Clone](https://youtu.be/bmBd39OwvWg?si=Uv7Tl50idHTCGPxS).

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

