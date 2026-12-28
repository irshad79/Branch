# Branch – Virtual File Explorer

**Irshad Mohammad Khan** · Roll No. 19 · MCA Semester 1  
Department of Computer Science and Applications, Panjab University, Chandigarh

Branch lets you create, edit, move and restore virtual files and folders. It saves changes in `data.txt` and leaves your computer’s other files untouched.

The backend uses C++14. The browser interface uses HTML, CSS and JavaScript.

## Data structures and algorithms

| Feature | Implementation |
| --- | --- |
| Folder hierarchy | N-ary tree |
| Back and Forward | Doubly linked list |
| Recycle bin | Singly linked list |
| Undo | Stack |
| Level-order traversal | Breadth-first search using a queue |
| Sorting and searching | Merge sort and binary search on names in the current folder |

## Run on Windows

1. Download and extract the project.
2. Double-click `Branch.exe` on 64-bit Windows, or run `.\run.bat` in PowerShell to compile with MinGW g++.
3. Keep the terminal open and visit [127.0.0.1:8080](http://127.0.0.1:8080) if the browser does not open automatically.
4. Press Ctrl+C in the terminal to stop the server.

To see binary search in action, search for `Welcome.txt` in **My files**. The DSA inspector shows each comparison.
