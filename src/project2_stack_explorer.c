// P2 STACK FRAME EXPLORER
// Objective: Examine x86-64 stack frames - saved RBP and return addresses

// Include stdio.h for printf

// Include stdint.h for fixed-width integer types (optional but good practice)


// ============================================================
// FUNCTION: inspect_frame
// Purpose: Display the current stack frame information
// Parameters: const char *name (a label to print)
// Return: void
// Storage class: static (internal linkage only)
// ============================================================

// Declare a static function named inspect_frame that takes a const char *name

    // Declare a variable fp of type void **
    // Assign it the value: (void **)__builtin_frame_address(0)
    // This gets the current frame pointer (RBP) and treats it as an array of pointers
    
    
    // Print the name parameter enclosed in brackets
    // Format: "[%s]\n"
    
    
    // Print the frame pointer address
    // Cast fp to (void *) for printing
    // Label: " Frame Pointer (RBP): %p\n"
    
    
    // Print the saved RBP (previous frame's base pointer)
    // This is fp[0] - the first element in the frame
    // Label: " Saved RBP:           %p\n"
    
    
    // Print the return address (where execution will resume in caller)
    // This is fp[1] - the second element in the frame
    // Label: " Return Address:      %p\n"
    

// Close the inspect_frame function


// ============================================================
// FUNCTION: main
// Purpose: Entry point - calls inspect_frame to demonstrate stack frame
// ============================================================

// Declare the main function

    // Call inspect_frame with the label "main -> inspect_frame"
    
    
    // Return 0

// Close the main function


// UNDERSTANDING:
// When CALL instruction executes:
//   1. CPU pushes return address onto stack
//   2. CPU jumps to the called function
//
// Function prologue (typical):
//   push rbp          ; save caller's frame pointer
//   mov rbp, rsp      ; establish new frame pointer
//
// Stack frame layout at RBP:
//   [RBP]     -> saved RBP from caller
//   [RBP + 8] -> return address (instruction after CALL)
//
// When we treat RBP as void **fp:
//   fp[0] = saved RBP
//   fp[1] = return address
//
// INVESTIGATION:
// Compile with: gcc -g -fno-omit-frame-pointer -o stack_explorer project2_stack_explorer.c
// Run and observe the addresses
// Use GDB to verify: break inspect_frame, then: info frame, x/2xg $rbp
