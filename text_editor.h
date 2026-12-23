#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Doubly Linked List Node
typedef struct Node
{
    char *line;
    struct Node *prev;
    struct Node *next;
} Node;


// Document Structure
typedef struct
{
    Node *head;
    Node *tail;
    int total_lines;

} Document;


//Cursor Structure
typedef struct
{
    Node *current_line;
    int column;

} Cursor;


/* Clipboard Structure */
typedef struct
{
    char *data;
    int length;

} Clipboard;


// History Structure - Defined in redo_undo.c
typedef struct History History;


// Main Editor Structure
typedef struct{
    Document doc;
    Cursor cursor;
    Clipboard clipboard;

    History *undo_stack;
    History *redo_stack;

    char *filename;
    int modified;

} Editor;


/* Editor Functions */
void initialize_editor(Editor *editor);
void display_banner(void);
void display_help(void);
void command_loop(Editor *editor);
void cleanup_editor(Editor *editor);
#endif