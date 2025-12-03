# Makefile for RetroPad
# Classic Windows application in Petzold style
# Use with MinGW or similar toolchain

# Compiler and tools
CC = gcc
RC = windres
RM = del /Q

# Target executable
TARGET = retropad.exe

# Compiler flags
CFLAGS = -Wall -O2 -mwindows -DUNICODE -D_UNICODE
LDFLAGS = -mwindows
LIBS = -lcomctl32 -lcomdlg32 -lgdi32

# Source files
SOURCES = retropad.c \
          editor.c \
          file_ops.c \
          menu_handlers.c \
          dialogs.c

# Object files
OBJECTS = $(SOURCES:.c=.o)

# Resource files
RESOURCES = resource.rc
RES_OBJ = resource.res

# Default target
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJECTS) $(RES_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)
	@echo.
	@echo ========================================
	@echo RetroPad built successfully!
	@echo Executable: $(TARGET)
	@echo ========================================

# Compile C source files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compile resource file
$(RES_OBJ): $(RESOURCES)
	$(RC) -O coff -i $< -o $@

# Clean build artifacts
clean:
	-$(RM) $(OBJECTS) $(RES_OBJ) $(TARGET) 2>nul

# Rebuild everything
rebuild: clean all

# Dependencies
retropad.o: retropad.c retropad.h editor.h file_ops.h menu_handlers.h
editor.o: editor.c editor.h retropad.h
file_ops.o: file_ops.c file_ops.h retropad.h editor.h
menu_handlers.o: menu_handlers.c menu_handlers.h retropad.h editor.h file_ops.h dialogs.h
dialogs.o: dialogs.c dialogs.h retropad.h
resource.res: resource.rc retropad.h retropad.ico

.PHONY: all clean rebuild
