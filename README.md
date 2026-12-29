# my_sudo

## Description

`my_sudo` is a simplified implementation of the Unix `sudo` command, developed as part of the Epitech Unix System Programming module.

The program allows an authorized user to execute commands with the privileges of another user or group, after successful password authentication.

## Features

- User authentication using system password information.
- Authorization checks based on `/etc/sudoers`.
- Support for user and group selection.
- Execution of commands with selected privileges.
- Support for command-line arguments.
- Password input without terminal echo.
- Three password attempts.

## Compilation

To compile the project, run:

```bash
make
```

To clean object files:

```bash
make clean
```

To remove all generated files:

```bash
make fclean
```

To recompile the project:

```bash
make re
```

## Usage

```bash
./my_sudo [OPTIONS] COMMAND [ARGUMENTS...]
```

Display help:

```bash
./my_sudo -h
```

## Options

| Option | Description |
|---|---|
| `-u USER` | Execute the command as the specified user. |
| `-g GROUP` | Execute the command with the specified group. |
| `-h` | Display usage information. |

## Examples

Execute a command as root:

```bash
./my_sudo whoami
```

Execute a command as another user:

```bash
./my_sudo -u nobody whoami
```

Execute a command with another group:

```bash
./my_sudo -g users id
```

Execute a command with arguments:

```bash
./my_sudo ls -l /home
```

## Project Structure

The project is organized into several source files, each handling a specific part of the program:

- `arguments.c`: Command-line argument parsing.
- `authentication.c`: User authentication.
- `database.c`: System database parsing utilities.
- `execution.c`: Command execution and privilege changes.
- `file.c`: System file loading.
- `group.c`: Group information retrieval.
- `group_members.c`: Group membership verification.
- `my_sudo.c`: Main program flow.
- `password.c`: Password input handling.
- `sudoers.c`: User authorization checks.
- `sudoers_id.c`: UID and GID authorization checks.
- `user.c`: User information retrieval.

## Error Handling

The program returns:

- `0` on success.
- `84` on failure.

Error messages are displayed on the standard error output.

## Author

Developed as part of the Epitech curriculum.