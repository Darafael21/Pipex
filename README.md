_This project has been created as part of the 42 curriculum by darafael._

**Description**
-----------
Pipex is a project focused on understanding and reproducing UNIX pipes.
The program emulates the behavior of the following shell command:

**< file1 cmd1 | cmd2 > file2**

It uses low-level system calls to handle process creation, redirections and inter-process communication.

**Instructions**
------------
Compilation:
make
make fclean
make clean

Example of commands:

- **cat -e | wc -l :** prints the number of lines in the input
- **grep a | wc -l :** number of lines containing a
- **grep main | cat -e :** matching lines with visible newlines
- **cat | head -5 :** first 5 lines only
- **yes | head -10 :** 10 lines of y
- **ls | wc -l :** number of files in directory
- **ls | cat -e :** filenames with visible line endings
- **sleep 2 | wc -l :** 0 after ~2 seconds
- **true | wc -l :** 0 instantly
- **cat | wc -c :** total number of bytes
- **notvalidcommand | wc -l :** 0, error printed
- **cat | wc -l > outfile_without_permissions :** error + exit status ≠ 0
- **sleep 3 | cat :** no output, ~3 seconds runtime
- **tr a-z A-Z | cat -e :** uppercase text with visible newlines
- **rev | cat -e :** reversed lines

Usage:

- ./pipex file1 cmd1 cmd2 file2

Example:

- ./pipex infile "ls -l" "wc -l" outpipex

Equivalent shell behavior:

- < infile ls -l | wc -l > outshell

Test the difference between outputs:

- ./pipex basic.txt "cat -e" "wc -l" out_pipex
< basic.txt cat -e | wc -l > out_shell
diff out_pipex out_shell

**Resources**
---------
- man pipe
- man fork
- man dup2
- man execve

AI tools were used for conceptual clarification and explanation, such as understanding UNIX system calls, edge cases, and error handling and extensive testing.
