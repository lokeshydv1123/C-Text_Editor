#include "file_operations.h"
#include "redo_undo.h"

// Open document
int open_document(Editor *editor, char *filename){
    if(editor == NULL || filename == NULL || filename[0] == '\0')
        return 0;

    FILE *fp = fopen(filename, "r");

    if(fp == NULL)
        return 0;

    // Temporary document
    Document newDoc;
    newDoc.head = NULL;
    newDoc.tail = NULL;
    newDoc.total_lines = 0;

    char buffer[1024];
    // Read file line by line
    while(fgets(buffer, sizeof(buffer), fp) != NULL){
        Node *newNode = malloc(sizeof(Node));

        if(newNode == NULL){
            fclose(fp);
            return 0;
        }

        newNode->line = malloc(strlen(buffer) + 1);
        if(newNode->line == NULL){
            free(newNode);
            fclose(fp);
            return 0;
        }
        strcpy(newNode->line, buffer);

        // Remove newline
        newNode->line[strcspn(newNode->line, "\n")] = '\0';
        newNode->prev = newDoc.tail;
        newNode->next = NULL;

        if(newDoc.head == NULL)
            newDoc.head = newNode;
        
        else
            newDoc.tail->next = newNode;
        
        newDoc.tail = newNode;
        newDoc.total_lines++;
    }
    fclose(fp);
    // Free old document
    Node *temp = editor->doc.head;
    while(temp != NULL){
        Node *next = temp->next;
        free(temp->line);
        free(temp);
        temp = next;
    }

    // Assign new document
    editor->doc = newDoc;

    // Move cursor to last line
    editor->cursor.current_line = editor->doc.tail;

    // Move cursor to end of last line
    if(editor->doc.tail != NULL)
        editor->cursor.column = strlen(editor->doc.tail->line);
    else
        editor->cursor.column = 0;

    // Update filename
    char *new_filename = malloc(strlen(filename) + 1);

    if(new_filename == NULL)
        return 0;

    strcpy(new_filename, filename);

    free(editor->filename);
    editor->filename = new_filename;
    editor->modified = 0;
    return 1;
}


int save_document(Editor *editor, char *filename){
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
        return 0;
    
    Node *current = editor->doc.head;
    // Write every node to the file
    while (current != NULL){
        if (fprintf(fp, "%s\n", current->line) < 0){
            fclose(fp);
            return 0;
        }
        current = current->next;
    }
    if (fclose(fp) != 0)
        return 0;
    
    // Allocate memory for the filename
    char *new_filename = malloc(strlen(filename) + 1);

    if (new_filename == NULL)
        return 0;
    
    strcpy(new_filename, filename);
    free(editor->filename);
    editor->filename = new_filename;
    editor->modified = 0;
    return 1;
}


//Close document
int close_document(Editor *editor){
    if(editor == NULL)
        return 0;
    
    if(editor->modified)
        printf("ERROR : Document has unsaved changes. Save before closing.\n");
    

    // Clear undo and redo history
    clear_history(editor);

    //Free all document nodes
    Node *temp = editor->doc.head;

    while (temp != NULL){
       Node *next = temp->next;
       free(temp->line);
       free(temp);
       temp = next;
    }

    //Reset document
    editor->doc.head = NULL;
    editor->doc.tail = NULL;

    //Reset cursor
    editor->cursor.current_line = NULL;
    editor->cursor.column = 0;

    // Free clipboard
    free(editor->clipboard.data);
    editor->clipboard.data = NULL;
    editor->clipboard.length = 0;

    // Free filename
    free(editor->filename);
    editor->filename = NULL;

    // Reset modified flag
    editor->modified = 0;
    
    return 1;
}