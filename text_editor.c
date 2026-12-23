#include "text_editor.h"
#include "text_operations.h"
#include "display_search.h"
#include "file_operations.h"
#include "cursor_navigations.h"
#include "redo_undo.h"

//Initialize editor
void initialize_editor(Editor *editor){
    editor->doc.head = NULL;
    editor->doc.tail = NULL;
    editor->doc.total_lines = 0;

    editor->cursor.current_line = NULL;
    editor->cursor.column = 0;

    editor->clipboard.data = NULL;
    editor->clipboard.length = 0;

    editor->undo_stack = NULL;
    editor->redo_stack = NULL;

    editor->filename = NULL;
    editor->modified = 0;
}


//Display Banner
void display_banner(){
    printf("\n");
    printf("===================================================\n");
    printf("                 TEXT EDITOR v1.0\n");
    printf("===================================================\n");
}


//Display Menu
void display_help(){
    printf("\n");
    printf("Text Editor Commands:\n");

    printf("---------------------------------------------------\n");

    printf("1.  insert <text>          - Add text as a new line\n");
    printf("2.  delete <num_chars>     - Delete characters\n");
    printf("3.  print                  - Display document\n");

    printf("4.  undo                   - Undo last operation\n");
    printf("5.  redo                   - Redo last undone operation\n");

    printf("6.  sol                    - Move to start of line\n");
    printf("7.  eol                    - Move to end of line\n");
    printf("8.  sof                    - Move to start of file\n");
    printf("9.  eof                    - Move to end of file\n");

    printf("10. left                   - Move cursor left\n");
    printf("11. right                  - Move cursor right\n");
    printf("12. up                     - Move cursor up\n");
    printf("13. down                   - Move cursor down\n");

    printf("14. copy <start> <end>     - Copy character range\n");
    printf("15. cut <start> <end>      - Cut character range\n");
    printf("16. paste                  - Paste clipboard contents\n");

    printf("17. find <text>            - Search for text\n");
    printf("18. replace <old> <new>    - Replace text\n");

    printf("19. open <file>            - Open document\n");
    printf("20. save <file>            - Save document\n");
    printf("21. close                  - Close document\n");

    printf("22. help                   - Display commands\n");
    printf("23. exit                   - Exit editor\n");

    printf("---------------------------------------------------\n");
}
//command Loop
void command_loop(Editor *editor)
{
    char input[200];
    while(1){
        printf("\nEnter command: ");
        //Read user input using fgets
        if(fgets(input,sizeof(input),stdin) == NULL)
            break;
        

        //fgets reads the newline so remove the newline
        //we use strcspn which returns the position of first character

        input[strcspn(input,"\n")] = '\0';

        //ignore empty commands
        if(input[0] == '\0')
            continue;
        
        //exit command
        if(strcmp(input,"exit") == 0){
            printf("Exiting Text Editor...\n");
            break;
        }
        //help command
        else if(strcmp(input,"help") == 0)
            display_help();
        
        //print command
        else if(strcmp(input,"print") == 0)
            print_document(editor);
        
        //insert command
        else if(strncmp(input,"insert ",7) == 0){
            char *text = input + 7;
            if(insert_line(editor,text)){
                printf("INFO : Line inserted successfully.\n");
                print_document(editor);
            }
            else
                printf("ERROR : Unable to insert line.\n");
            
        }
        // Delete command
        else if(strncmp(input, "delete ", 7) == 0){
            char *arg = input + 7;
            char *endptr;
            //convert string to integer here 10 represents base 10(decimal)
            long num = strtol(arg, &endptr, 10);
            // Validate numeric argument
            if (arg == endptr || *endptr != '\0' || num <= 0 || num > 2147483647L)
                printf("ERROR: Invalid delete count.\n");
            
            else if (delete_chars(editor, (int)num)){
                printf("INFO: Characters deleted successfully.\n");
                print_document(editor);
            }
            else
                printf("ERROR: Cannot delete requested characters.\n");
            
        }
        //save command
        else if(strncmp(input,"save ",5) == 0){
            char *filename = input + 5;
            if(save_document(editor,filename)){
                printf("INFO : Doucument saved successfully.\n");
                print_document(editor);
            }
            else
                printf("ERROR : Unable to save document.\n");
            
        }
        
        //cursor commands
        //move left
        else if(strcmp(input,"left") == 0)
            move_left(editor);
        
        //move right
        else if(strcmp(input,"right") == 0)
            move_right(editor);
        
        //move up
        else if(strcmp(input,"up") == 0)
            move_up(editor);
        
        //move down
        else if(strcmp(input,"down") == 0)
            move_down(editor);
        
        //move start of the line
        else if(strcmp(input,"sol") == 0)
            move_sol(editor);
        
        //move end of the line
        else if(strcmp(input,"eol") == 0)
            move_eol(editor);
        
        //move start of the file
        else if(strcmp(input,"sof") == 0)
            move_sof(editor);
        
        //move end of the file
        else if(strcmp(input,"eof") == 0)
            move_eof(editor);
        
        //Copy command
        else if(strncmp(input, "copy ", 5) == 0){
            int startpos, endpos;
            char extra;
            if(sscanf(input + 5, "%d %d %c", &startpos, &endpos, &extra) != 2)
                printf("ERROR : Invalid copy arguments.\n");
            
            else if(copy_range(editor, startpos, endpos))
                printf("INFO : Characters copied successfully.\n");
            
            else
                printf("ERROR : Unable to copy characters.\n");
            
        }
        //Cut command
        else if(strncmp(input, "cut ", 4) == 0){
            int startpos, endpos;
            char extra;
            if(sscanf(input + 4, "%d %d %c", &startpos, &endpos, &extra) != 2)
                printf("ERROR : Invalid cut arguments.\n");
            
            else if(cut_range(editor, startpos, endpos)){
                printf("INFO : Characters cut successfully.\n");
                print_document(editor);
            }
            else
                printf("ERROR : Unable to cut characters.\n");
            
        }
        //Paste command
        else if(strcmp(input, "paste") == 0){
            if(paste_clipboard(editor)){
                printf("INFO : Clipboard contents pasted successfully.\n");
                print_document(editor);
            }
            else
                printf("ERROR : Unable to paste clipboard contents.\n");
            
        }
        //Replace command
        else if(strncmp(input, "replace ", 8) == 0){
            char old_text[100];
            char new_text[100];
            char extra;
            if(sscanf(input + 8, "%99s %99s %c",old_text, new_text, &extra) != 2)
                printf("ERROR : Invalid replace arguments.\n");
            
            else if(replace_text(editor, old_text, new_text)){
                printf("INFO : Text replaced successfully.\n");
                print_document(editor);
            }
            else
                printf("INFO : No occurrences found or replacement failed.\n");
            
        }
        //Find text
        else if(strncmp(input, "find ",5) == 0){
            char search_text[100];
            char extra;
            if(sscanf(input + 5,"%99s %c",search_text,&extra) != 1)
                printf("ERROR : Invalid find arguments.\n");
            
            else{
                int count = find_text(editor,search_text);
                if(count == 0)
                    printf("INFO : No occurrences found.\n");
                
                else
                    printf("Total occurrences: %d\n", count);
                
            }
        }

        // Open document
        else if(strncmp(input, "open ", 5) == 0){
            char filename[100];
            char extra;
            if(sscanf(input + 5, "%99s %c", filename, &extra) != 1)
                printf("ERROR : Invalid open arguments.\n");
            
            else if(open_document(editor, filename)){
                printf("INFO : File opened successfully.\n");
                print_document(editor);
            }
            else
                printf("ERROR : Unable to open file.\n");
            
        }

        // Close document
        else if(strcmp(input, "close") == 0){
            if(close_document(editor))
                printf("INFO : Document closed successfully.\n");
            
        }

        //Undo command
        else if(strcmp(input, "undo") == 0){
            if(undo_operation(editor)){
                printf("INFO : Undo successful.\n");
                print_document(editor);
            }
            else
                printf("ERROR : Nothing to undo.\n");
            
        }

        else if(strcmp(input, "redo") == 0){
            if(redo_operation(editor)){
                printf("INFO : Redo successful.\n");
                print_document(editor);
            }
            else
                printf("ERROR : Nothing to redo.\n");
            
        }

        //Unknown commands
        else{
            printf("ERROR : Unknown command.\n");
            printf("Enter help to see available commands.\n");
        }
    }
}

//Free Dynamically allocated memory
void cleanup_editor(Editor *editor){
    free(editor->clipboard.data);
    free(editor->filename);

    editor->clipboard.data = NULL;
    editor->filename = NULL;
}