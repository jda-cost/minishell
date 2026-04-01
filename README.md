*This project has been created as part of the 42 curriculum by jda-cost, dquissan.*

# Minishell

## Description

Minishell is a simplified UNIX shell developed in C, inspired by bash.  
The goal of this project is to understand how shells work internally by implementing core features such as command execution, parsing, environment variables, and process control.

This project focuses on low-level programming concepts including:
- Process creation and management
- File descriptors and redirections
- Parsing and tokenization
- Signal handling
- Environment variable management

The final program behaves similarly to a basic bash shell, allowing users to execute commands, chain them, and interact with the system.

---

## Instructions

### Compilation

To compile the project, run:

make
make clean
make fclean
make re

### Execution

./minishell

### Test Examples

echo
cd
pwd
export
unset
env
exit
