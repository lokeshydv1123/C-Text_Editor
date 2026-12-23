/*

Description   :
Name          : Lokesh Yadav
Roll no       : 26010A_073
Project Title : Text Editor C
Start Date    : 15/12/2026
End Date      : 21/12/2026

Sample Output :

===================================================
                 TEXT EDITOR v1.0
===================================================

Text Editor Commands:
---------------------------------------------------
1.  insert <text>          - Add text as a new line
2.  delete <num_chars>     - Delete characters
3.  print                  - Display document
4.  undo                   - Undo last operation
5.  redo                   - Redo last undone operation
6.  sol                    - Move to start of line
7.  eol                    - Move to end of line
8.  sof                    - Move to start of file
9.  eof                    - Move to end of file
10. left                   - Move cursor left
11. right                  - Move cursor right
12. up                     - Move cursor up
13. down                   - Move cursor down
14. copy <start> <end>     - Copy character range
15. cut <start> <end>      - Cut character range
16. paste                  - Paste clipboard contents
17. find <text>            - Search for text
18. replace <old> <new>    - Replace text
19. open <file>            - Open document
20. save <file>            - Save document
21. close                  - Close document
22. help                   - Display commands
23. exit                   - Exit editor
---------------------------------------------------

Enter command: insert Hello World
INFO : Line inserted successfully.
Line 1: Hello World
Cursor position: Line 1, Column 11

Enter command: insert Hi
INFO : Line inserted successfully.
Line 1: Hello World
Line 2: Hi
Cursor position: Line 2, Column 2

*/

#include "text_editor.h"

int main(){
    Editor editor;
    
    //Initialize editor
    initialize_editor(&editor);

    //Display startup banner
    display_banner();

    //Display available commands
    display_help();

    //Start command processing
    command_loop(&editor);

    //Release allocated memory
    cleanup_editor(&editor);

    return 0;
}