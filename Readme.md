# C Text Editor

## Project Introduction

The **C Text Editor** is a command-line-based text editing application developed using the C programming language. It uses a **Doubly Linked List and Stack data structures** to manage document content, cursor navigation, and editing operations.

The application maintains the document as a collection of dynamically allocated nodes, where each node represents a line of text. It provides various text editing operations, allowing users to insert, delete, search, replace, and navigate through document contents.

The application also supports clipboard operations, undo and redo functionality, and file handling operations to open and save text documents.

## Features

- **Document Management:** Creates and manages text documents using dynamically allocated memory.
- **Text Insertion:** Inserts characters and text at the current cursor position.
- **Text Deletion:** Deletes characters and text from the document.
- **Cursor Navigation:** Supports left, right, up, down, beginning-of-line, and end-of-line navigation.
- **Copy, Cut and Paste:** Supports clipboard operations for manipulating selected text.
- **Undo and Redo:** Maintains editing history using stacks to restore previous document states and reapply undone operations.
- **Search Text:** Searches for specific words or text within the document.
- **Find and Replace:** Replaces occurrences of specified text with new text.
- **File Handling:** Supports opening, saving, and closing text documents.
- **Dynamic Memory Management:** Uses dynamic memory allocation to manage document lines and editing history.

## Data Structures Used

### 1. Doubly Linked List

The project uses a doubly linked list to store document contents.

Each node represents a line in the document and contains:

- A pointer to the previous node.
- A dynamically allocated character array containing the line text.
- A pointer to the next node.

This structure allows document lines to be traversed in both forward and backward directions and supports efficient insertion and deletion of lines.

### 2. Stack

Stacks are used to implement undo and redo functionality.

Two separate stacks are maintained:

- **Undo Stack:** Stores previous document snapshots before editing operations.
- **Redo Stack:** Stores document snapshots that can be restored when a previously undone operation is reapplied.

This allows users to move backward and forward through their editing history.

### 3. Clipboard

A clipboard structure is used to temporarily store copied or cut text.

It maintains the copied text and its length, allowing the stored content to be pasted at the current cursor position.

## How It Works

### 1. Document Creation and Management

- Initializes an empty document.
- Allocates memory dynamically for document nodes.
- Maintains document lines using a doubly linked list.
- Tracks the current cursor position using line and column information.

### 2. Text Insertion and Deletion

- Inserts text at the current cursor position.
- Dynamically adjusts memory when the line length changes.
- Deletes characters or selected text from the document.
- Maintains the correct cursor position after editing operations.

### 3. Cursor Navigation

- Supports left and right navigation within a line.
- Supports up and down navigation between document lines.
- Provides beginning-of-line and end-of-line navigation.
- Maintains the current line and column position.

### 4. Copy, Cut and Paste

- Copies selected text into the clipboard.
- Removes selected text during cut operations.
- Pastes clipboard contents at the current cursor position.
- Uses dynamic memory management to handle clipboard contents.

### 5. Undo and Redo

- Creates document snapshots before editing operations.
- Pushes previous document states into the undo stack.
- Restores the previous document state during undo.
- Stores the current state in the redo stack.
- Reapplies previously undone changes during redo.

### 6. Search and Replace

- Searches for a specified word or text in the document.
- Identifies matching occurrences.
- Replaces the specified text with new text.
- Handles changes in string length during replacement.

### 7. File Handling

- Opens existing text files and loads their contents into the document.
- Saves document contents into a file.
- Supports closing the currently opened document.
- Uses standard C file handling functions.

## Project Structure

```text
Text-Editor-in-C/
│
├── 001_main.c
├── 002_text_editor.c
│
├── text_operations.c
├── text_operations.h
│
├── cursor_navigations.c
├── cursor_navigations.h
│
├── display_search.c
├── display_search.h
│
├── redo_undo.c
├── redo_undo.h
│
├── file_operations.c
├── file_operations.h
│
├── text_editor.h
├── Makefile
├── sample.txt
│
└── README.md
```

## File Description

| File | Description |
|---|---|
| `001_main.c` | Contains the main function and application entry point. |
| `002_text_editor.c` | Handles the main text editor operations and document management. |
| `text_operations.c` | Implements text insertion, deletion, copy, cut, paste, and replace operations. |
| `text_operations.h` | Contains declarations for text manipulation functions. |
| `cursor_navigations.c` | Implements cursor movement and navigation operations. |
| `cursor_navigations.h` | Contains cursor navigation function declarations. |
| `display_search.c` | Handles document display and text searching. |
| `display_search.h` | Contains display and search function declarations. |
| `redo_undo.c` | Implements undo and redo functionality using stacks. |
| `redo_undo.h` | Contains undo and redo function declarations. |
| `file_operations.c` | Implements file opening, saving, and closing operations. |
| `file_operations.h` | Contains file handling function declarations. |
| `text_editor.h` | Contains structure definitions, macros, and common function declarations. |
| `Makefile` | Automates compilation of the project. |
| `sample.txt` | Sample text file for testing the editor. |

## Compilation

Compile the project using the provided Makefile:

```bash
make
```

Alternatively, compile manually using GCC:

```bash
gcc -Wall -Wextra -g 001_main.c 002_text_editor.c text_operations.c cursor_navigations.c display_search.c redo_undo.c file_operations.c -o editor
```

## Execution

Run the executable:

```bash
./editor
```

To remove generated object files and the executable:

```bash
make clean
```

## Concepts Learned

- Doubly Linked Lists
- Stack Data Structure
- Dynamic Memory Allocation
- Structures and Pointers in C
- Pointer Manipulation
- String Manipulation
- File Handling
- Memory Management
- Undo and Redo Implementation
- Clipboard Operations
- Searching and Replacing Text
- Modular Programming
- Makefile and GCC Compilation

## Limitations

- The application is command-line-based and does not provide a graphical user interface.
- Document content is maintained in memory while the editor is running.
- Editing history depends on document snapshots, which require additional memory.
- Clipboard contents are maintained within the application.
- The editor is designed for text-based document editing.

## Future Improvements

- Implement a graphical user interface.
- Add support for multiple open documents.
- Improve cursor navigation and selection operations.
- Optimize memory usage for undo and redo operations.
- Add syntax highlighting for programming languages.
- Implement line numbering and additional editing shortcuts.
- Improve error handling and memory management for large documents.

## Author

**Lokesh Yadav**

# C-Text_Editor
