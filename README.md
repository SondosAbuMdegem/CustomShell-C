

Project Description:
This project implements a basic Unix Shell in the C programming language for the Linux operating system. The shell supports a variety of standard Linux commands such as cd, pwd, ls, cat, cp, chmod, nano, grep, and more.

Supported Commands:
pwd – Prints the current working directory path.

cd <path> – Changes the current directory to the specified path.

nano <file> – Opens the file using the nano editor.

cat <file> – Displays the contents of the file.

chmod <mode> <file> – Changes file permissions. Example: chmod 755 file.txt.

cp <file1> <file2> – Copies file1 to file2.

clear – Clears the terminal screen.

exit – Exits the shell.

grep <pattern> <file> – Searches for a pattern in the specified file.

grep -c <pattern> <file> – Counts how many lines contain the pattern.

ls / ls -l > output.txt – Lists directory contents, or saves output to a file.

tree – Displays the directory structure in a tree format (implemented in tree.c).

rmdir <dir> – Removes an empty directory.

<cmd1> | <cmd2> – Supports a single pipe between two commands.


Compilation:

Make sure you have the following files: shell.c, tree.c, shell.h.

Compile them using the following commands:
gcc shell.c -o shell
gcc tree.c -o tree

Execution:
To run the shell:
./shell

Directory Structure:
HwSys/
├── shell.c
├── shell.h
├── tree.c
├── shell          (compiled executable)
├── tree           (compiled executable)
├── myfile.txt     (example file)
└── README.md