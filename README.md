# ShashyTerminal

**ShashyTerminal** is a custom Linux terminal emulator and shell developed in C using the X11 library. It provides a graphical, tab-based interface for executing Linux commands through multiple independent shell sessions.

The project demonstrates Linux systems programming concepts, including process management, command parsing, job control, synchronization, inter-process communication (IPC), and GUI event handling.

## Features

- **X11 Graphical Interface:** Custom graphical terminal window.
- **Multiple Tabs:** Independent shell runtime for each tab.
- **Dual Execution Modes:** Supports thread-based and process-based execution.
- **Command Execution:** Built-in commands and external Linux programs.
- **Command History:** Persistent history with Up/Down navigation and reverse search using `Ctrl+R`.
- **Pipelines and Redirection:** Supports command pipelines and input/output redirection.
- **Job Control:** Foreground and background command management.
- **Signal Handling:** Interrupt and suspend foreground commands.
- **Dynamic Text Wrapping:** Output adjusts when the window is resized.
- **MultiWatch:** Concurrent command execution and monitoring.
- **Synchronization and IPC:** Uses POSIX synchronization mechanisms, pipes, and shared memory.
- **Debian Packaging:** Installable `.deb` package with an application launcher and icon.

## Project Structure

```text
ShashyTerminal/
├── include/
│   ├── gui.h
│   ├── parser.h
│   ├── shell.h
│   └── tab_runtime.h
├── src/
│   ├── gui.c
│   ├── parser.c
│   ├── shell.c
│   └── tab_runtime.c
├── package/
│   ├── DEBIAN/
│   │   └── control
│   └── usr/
│       ├── bin/
│       └── share/
│           ├── applications/
│           └── icons/
├── main.c
├── Makefile
└── README.md
```

| File | Responsibility |
|---|---|
| `main.c` | Program entry point and execution mode selection |
| `include/gui.h` | GUI interface and mode declarations |
| `src/gui.c` | X11 window, drawing, keyboard input, tabs, and event loop |
| `include/parser.h` | Parser declarations |
| `src/parser.c` | Command tokenization and parsing |
| `include/shell.h` | Shell function declarations |
| `src/shell.c` | Command execution, built-ins, pipelines, redirection, and job control |
| `include/tab_runtime.h` | Per-tab shell runtime interface |
| `src/tab_runtime.c` | Starts and communicates with each tab's shell worker |
| `Makefile` | Build instructions |
| `package/` | Debian package configuration and application installation files |

## Requirements

ShashyTerminal requires a Linux environment with:

- GCC
- GNU Make
- X11 development libraries
- POSIX threads support
- `dpkg-deb` for creating Debian packages

On Ubuntu or Debian, install the dependencies:

```bash
sudo apt update
sudo apt install build-essential libx11-dev
```

## Build from Source

Clone the repository:

```bash
git clone https://github.com/YOUR_USERNAME/ShashyTerminal.git
cd ShashyTerminal
```

Compile the project:

```bash
make
```

The Makefile builds the `terminator` executable using GCC, X11, and pthread support.

To remove generated build files:

```bash
make clean
```

## Run ShashyTerminal

ShashyTerminal supports two execution modes.

### 1. Thread Mode (Default)

```bash
./terminator
```

In thread mode, the application uses a separate shell worker thread for each tab within the application process.

### 2. Process Mode

```bash
./terminator useProcess=True
```

In process mode, the GUI acts as the parent process, while individual tabs use separate shell processes.

The application window title identifies the active execution mode.

## Install Using the Debian Package

ShashyTerminal provides a Debian package (`ShashyTerminal.deb`) for Ubuntu and other Debian-based Linux distributions.

### 1. Download the Package

Download `ShashyTerminal.deb` from the repository or the project's GitHub Releases page.

### 2. Install

Open a terminal in the directory containing the downloaded package and execute:

```bash
sudo apt install ./ShashyTerminal.deb
```

This installs the application executable, desktop entry, and application icon.

### 3. Launch the Application

After installation, ShashyTerminal can be launched in two ways.

**Option 1: Applications Menu**

1. Open the Ubuntu Applications menu.
2. Search for `ShashyTerminal`.
3. Click the ShashyTerminal icon to launch the application.

**Option 2: Terminal**

```bash
shashyterminal
```

The graphical terminal window will open in the default thread mode.

### 4. Uninstall

To remove ShashyTerminal:

```bash
sudo apt remove shashyterminal
```

## Build the Debian Package

To generate the `.deb` package from the source project, first build the application:

```bash
make
```

Copy the executable into the package directory:

```bash
cp terminator package/usr/bin/shashyterminal
```

Build the Debian package:

```bash
dpkg-deb --root-owner-group --build package ShashyTerminal.deb
```

The generated `ShashyTerminal.deb` can be installed using the instructions in the previous section.

## Keyboard Shortcuts

| Shortcut | Action |
|---|---|
| `Enter` | Execute the current command |
| `Backspace` | Delete the previous character |
| `Up Arrow` | Browse older commands |
| `Down Arrow` | Browse newer commands |
| `Ctrl + R` | Reverse command history search |
| `Escape` | Cancel reverse history search |
| `Ctrl + C` | Interrupt the active command or stop MultiWatch in its owning tab |
| `Ctrl + Z` | Suspend the active foreground command |
| `Ctrl + T` | Open a new tab |
| `Ctrl + Tab` | Switch to the next tab |
| `Ctrl + W` | Close the active tab |

## Command History

ShashyTerminal maintains a shared command history across its tabs.

- Commands are maintained in memory while the application is running.
- History is loaded when the application starts.
- New commands are appended to `~/.terminator_history`.
- Up and Down arrows navigate through previous commands.
- `Ctrl+R` searches previous commands in reverse order.

## Architecture

### GUI Layer

`src/gui.c` manages the X11 display and window, draws the terminal interface, receives keyboard events, manages tabs, and refreshes each tab's output.

### Parser Layer

`src/parser.c` converts command-line input into a structured representation for the shell. It handles command tokenization, arguments, and supported operators.

### Shell Layer

`src/shell.c` executes parsed commands and implements shell functionality such as built-in commands, pipelines, redirection, and job management.

### Tab Runtime Layer

`src/tab_runtime.c` manages the shell worker associated with each tab. The GUI submits commands to workers and polls them for output and completion, allowing the graphical interface to remain responsive.

### Thread and Process Modes

- **Thread Mode:** Shell workers execute using the thread-based implementation.
- **Process Mode:** Shell workers execute using the process-based implementation.

Both modes provide independent shell sessions for individual tabs.

## Systems Programming Concepts

This project brings together several Linux systems programming concepts:

- X11 window creation, drawing, and event handling.
- Process creation and execution using `fork()` and `execvp()`.
- Process synchronization and waiting using `waitpid()`.
- Pipes and file-descriptor redirection.
- File operations using `open()`, `read()`, `write()`, and `close()`.
- File-descriptor duplication using `dup2()`.
- Signal handling and foreground/background job control.
- POSIX threads and synchronization.
- Shared memory and process-shared synchronization.
- Asynchronous worker communication.
- Command tokenization and parsing.
- Compilation and linking using Makefiles.

## Troubleshooting

### Cannot Open X Display

ShashyTerminal requires an active graphical display. Run it from a graphical Linux session with a valid display environment.

### X11 Header Not Found

Install the X11 development package:

```bash
sudo apt install libx11-dev
```

### Build Errors

Try a clean rebuild:

```bash
make clean
make
```

Ensure GCC, GNU Make, and the X11 development libraries are installed.

### Application Does Not Appear in the Applications Menu

Verify that the desktop entry is installed:

```bash
ls /usr/share/applications/shashyterminal.desktop
```

You can also launch the application directly:

```bash
shashyterminal
```

## Development Notes

- Build from the repository root so the Makefile can locate `include/` and `src/`.
- Each tab maintains its own runtime and output buffer.
- Command history is shared across tabs and protected by synchronization.
- The GUI periodically polls shell workers and background jobs instead of blocking while waiting for commands.
- The Debian package installs the executable as `/usr/bin/shashyterminal`.

## License

Add the project's chosen open-source license before distributing or publishing the repository.
