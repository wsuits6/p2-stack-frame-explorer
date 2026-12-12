# P2 STACK FRAME EXPLORER — IMPLEMENTATION SPECIFICATION

## OBJECTIVE
Investigate x86-64 stack frame structure by examining frame pointers, saved base pointers, and return addresses using GCC built-in functions.

---

## 01. HEADER REQUIREMENTS

Import the standard input/output functionality needed to display frame information.

Import the fixed-width integer types needed to represent pointer values consistently.

Required headers:
- `stdio.h` for printf
- `stdint.h` for portable integer types (if needed for explicit pointer arithmetic)

---

## 02. FRAME INSPECTION FUNCTION

Implement:

```
Function name: inspect_frame
Return type: void
Parameter: const char *name
Storage class: static
```

**Purpose:**
- Examine the current stack frame
- Display frame pointer address
- Display saved RBP (base pointer from caller)
- Display return address (where execution will resume)
- Restrict visibility to this source file only

**Why static?**
- Limits function linkage to this translation unit
- Good practice for internal helper functions
- Prevents naming conflicts with other modules

---

## 03. OBTAINING THE FRAME POINTER

**Inside inspect_frame, obtain the current frame pointer:**

```
Identifier: fp
Type: void ** (pointer to pointer)
Value: (void **)__builtin_frame_address(0)
```

**Implementation sequence:**
1. Use GCC built-in `__builtin_frame_address(0)`
2. The argument 0 means "current frame"
3. Cast the result to `void **` to treat it as an array of pointers
4. This gives us a pointer to the base of the current stack frame

**Understand:**
- RBP (frame pointer) points to the base of the current stack frame
- The stack frame contains saved registers and return information
- Treating it as `void **` lets us index into successive pointer-sized slots
- Stack frames are linked structures

---

## 04. STACK FRAME STRUCTURE

**The x86-64 stack frame layout (at RBP) typically contains:**

```
[RBP + 8]  -> return address (where to jump after function returns)
[RBP]      -> saved RBP from the calling function
[RBP - 8]  -> first local variable (if any)
[RBP - 16] -> second local variable (if any)
...
```

**When we interpret RBP as `void **fp`:**
- `fp[0]` is the saved RBP (previous frame's base pointer)
- `fp[1]` is the return address (instruction address in caller)

**Understand:**
- Each function call creates a new frame
- Frames are chained via saved RBP values
- Return addresses enable proper control flow
- This is how backtraces work in debuggers

---

## 05. DISPLAY THE FRAME INFORMATION

**Print the following information:**

1. **Function name label:**
   - Display the name parameter enclosed in brackets
   - Format: `[function_name]`

2. **Current frame pointer (RBP):**
   - Label: "Frame Pointer (RBP):"
   - Value: cast fp to `(void *)` for printing
   - Format specifier: `%p`

3. **Saved RBP (previous frame's base pointer):**
   - Label: "Saved RBP:"
   - Value: `fp[0]` (first element in frame)
   - Format specifier: `%p`

4. **Return address:**
   - Label: "Return Address:"
   - Value: `fp[1]` (second element in frame)
   - Format specifier: `%p`

**Format requirements:**
- Use clear labels
- Align the colons for readability
- Use `%p` for all pointer values
- Cast appropriately to match printf expectations

---

## 06. UNDERSTANDING THE CALL INSTRUCTION

**When a function is called on x86-64:**

1. The CPU executes a CALL instruction
2. CALL automatically pushes the return address onto the stack
3. The return address is the address of the instruction immediately after CALL
4. CALL then jumps to the target function

**Function prologue (typical):**
```asm
push rbp          ; save caller's frame pointer
mov rbp, rsp      ; establish new frame pointer
sub rsp, N        ; allocate space for locals (if needed)
```

**Result:**
- The return address is now at [RBP + 8]
- The saved RBP is now at [RBP]
- Local variables grow downward from RBP

---

## 07. MAIN FUNCTION

Implement:

```
Function name: main
Return type: int
Parameters: none
```

**Implementation sequence:**
1. Call `inspect_frame` with a descriptive label
2. Suggested label: `"main -> inspect_frame"`
3. Return 0 to indicate successful execution

**Purpose:**
- Provide an entry point that creates a stack frame
- Demonstrate frame inspection from a simple call chain
- Show the relationship between caller and callee frames

---

## 08. OPTIONAL EXTENSION - NESTED CALLS

**For deeper investigation, add additional functions:**

```c
static void function_a(void) {
    inspect_frame("main -> function_a");
    function_b();
}

static void function_b(void) {
    inspect_frame("function_a -> function_b");
}
```

**Then in main, call function_a instead.**

**Observe:**
- Each frame has a different RBP value
- Saved RBP values chain the frames together
- Return addresses point back to the calling functions
- Stack grows downward (each new frame has a lower RBP)

---

## 09. COMPILATION AND EXECUTION

Compile with frame pointers enabled:
```bash
gcc -g -fno-omit-frame-pointer -o stack_explorer project2_stack_explorer.c
```

**Compiler flags explained:**
- `-g`: include debug information
- `-fno-omit-frame-pointer`: ensure RBP is used as frame pointer
- Some optimizations eliminate frame pointers for efficiency

Run the program and observe:
- The frame pointer address
- The saved frame pointer from the caller
- The return address pointing back into the caller

---

## 10. INVESTIGATION QUESTIONS

Document your observations in `notes/p2.md`:

1. What is the frame pointer address?
2. What is the saved RBP value?
3. What is the return address?
4. Use GDB to disassemble main - does the return address point to the instruction after the call to inspect_frame?
5. What happens if you create nested function calls?
6. How far apart are the frame pointers in nested calls?
7. Can you follow the chain of saved RBPs?
8. What would happen if a buffer overflow corrupted the return address?

---

## 11. GDB VERIFICATION

**Use GDB to verify frame structure:**

```bash
gdb ./stack_explorer
(gdb) break inspect_frame
(gdb) run
(gdb) info frame
(gdb) info registers rbp rsp
(gdb) x/2xg $rbp
```

**Compare GDB's frame information with your program's output.**

**Understand:**
- GDB uses frame pointers for backtraces
- The saved RBP creates a linked list of frames
- Return addresses enable proper unwinding
- This is fundamental to debugging and exception handling

---

## 12. SECURITY CONNECTION

**Understand why stack frame integrity matters:**

- Return addresses control program flow
- Corrupting a return address enables code injection attacks
- Stack canaries detect certain types of corruption
- Frame pointer chains help detect stack smashing
- Modern systems use ASLR to randomize stack addresses

**This is why buffer overflows are dangerous.**
