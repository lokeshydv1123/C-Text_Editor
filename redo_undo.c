#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "redo_undo.h"

// History node structure
struct History {
    Document doc;
    Node *cursor_line;
    int column;
    struct History *next;
};

// Free all nodes belonging to a document
static void free_document(Document *doc){
    Node *temp = doc->head;
    while(temp != NULL){
        Node *next = temp->next;
        free(temp->line);
        free(temp);
        temp = next;
    }
    doc->head = NULL;
    doc->tail = NULL;
    doc->total_lines = 0;
}

// Create a snapshot and push it onto the selected stack
static int push_snapshot(Editor *editor, History **stack){
    if(editor == NULL || stack == NULL)
        return 0;

    History *new_history = malloc(sizeof(History));

    if(new_history == NULL)
        return 0;

    new_history->doc.head = NULL;
    new_history->doc.tail = NULL;
    new_history->doc.total_lines = 0;
    new_history->cursor_line = NULL;
    new_history->column = editor->cursor.column;
    new_history->next = NULL;

    Node *current = editor->doc.head;

    while(current != NULL){
        Node *new_node = malloc(sizeof(Node));

        if(new_node == NULL){
            free_document(&new_history->doc);
            free(new_history);
            return 0;
        }

        new_node->line = malloc(strlen(current->line) + 1);

        if(new_node->line == NULL){
            free(new_node);
            free_document(&new_history->doc);
            free(new_history);
            return 0;
        }

        strcpy(new_node->line, current->line);
        new_node->prev = new_history->doc.tail;
        new_node->next = NULL;

        if(new_history->doc.head == NULL)
            new_history->doc.head = new_node;
        else
            new_history->doc.tail->next = new_node;

        new_history->doc.tail = new_node;
        new_history->doc.total_lines++;

        if(current == editor->cursor.current_line)
            new_history->cursor_line = new_node;

        current = current->next;
    }
    new_history->next = *stack;
    *stack = new_history;
    return 1;
}

// Save current document before editing
int push_undo_snapshot(Editor *editor){
    if(editor == NULL)
        return 0;

    return push_snapshot(editor, &editor->undo_stack);
}

// Undo operation
int undo_operation(Editor *editor){
    if(editor == NULL || editor->undo_stack == NULL)
        return 0;

    // Save current state in redo stack
    if(!push_snapshot(editor, &editor->redo_stack))
        return 0;

    History *temp = editor->undo_stack;
    editor->undo_stack = temp->next;

    // Free current document
    free_document(&editor->doc);

    // Restore previous document
    editor->doc = temp->doc;

    editor->cursor.current_line = temp->cursor_line;
    editor->cursor.column = temp->column;

    // Snapshot ownership transferred to editor
    free(temp);
    editor->modified = 1;

    return 1;
}

// Redo operation
int redo_operation(Editor *editor)
{
    if(editor == NULL || editor->redo_stack == NULL)
        return 0;

    // Save current state in undo stack
    if(!push_snapshot(editor, &editor->undo_stack))
        return 0;

    History *temp = editor->redo_stack;
    editor->redo_stack = temp->next;

    // Free current document
    free_document(&editor->doc);

    // Restore next document state
    editor->doc = temp->doc;

    editor->cursor.current_line = temp->cursor_line;
    editor->cursor.column = temp->column;

    // Snapshot ownership transferred to editor
    free(temp);
    editor->modified = 1;

    return 1;
}

// Clear redo stack
void clear_redo_stack(Editor *editor)
{
    if(editor == NULL)
        return;

    History *temp;

    while(editor->redo_stack != NULL)
    {
        temp = editor->redo_stack;
        editor->redo_stack = temp->next;

        free_document(&temp->doc);
        free(temp);
    }
}

// Clear both undo and redo stacks
void clear_history(Editor *editor)
{
    if(editor == NULL)
        return;

    History *temp;

    while(editor->undo_stack != NULL)
    {
        temp = editor->undo_stack;
        editor->undo_stack = temp->next;

        free_document(&temp->doc);
        free(temp);
    }

    clear_redo_stack(editor);
}