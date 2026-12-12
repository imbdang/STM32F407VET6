---
name: coding_style
description: Coding style and working rules for this STM32F407 learning repo (Allman braces, no comments in code, explain in chat, write code only on request). Use it before writing, editing, refactoring or reviewing any file here, including C, headers, the linker script and the Makefile, and before showing code snippets in chat, even if the user does not mention style.
---

# Coding style

This repo exists so the user can learn STM32 bare-metal and build a small scheduler.
Understanding matters more than finishing quickly.

## Working rules

- Create or change code only when the user clearly asks for it. A question, a bug report or "what is next?" is not a request for code: explain, then let the user decide.
- Do only the step that was asked. Do not start the next step or add extra features.
- Explain in chat, in Vietnamese: what the code does, why, and which section of RM0090 or PM0214 (in `docs/datasheet/`) it comes from. The code has no comments, so the chat is where the explanation lives.

## No comments

Write no comments in any file: no `//`, no `/* */`, no `#` comments in the Makefile. Remove them from files you refactor.
Let names carry the meaning instead:

- Replace magic numbers with named macros that use the reference manual names.
- Move a block that would need a comment into a small function whose name says what it does.

Preprocessor lines such as `#include` and `#define` are code, not comments.

## Allman braces

Every brace goes on its own line, aligned with the statement that owns it. This covers functions, `if`, `else`, `for`, `while`, `do`, `switch`, `struct`, `enum`, `union` and array initializers. Use braces even for a single statement.

```c
#define RCC_AHB1ENR_GPIOAEN (1u << 0)

static void led_update(uint32_t is_on)
{
    if (is_on)
    {
        led_on();
    }
    else
    {
        led_off();
    }
}
```

An empty infinite loop follows the same rule:

```c
while (1)
{
}
```

## Formatting and names

- Indent with 4 spaces, no tabs. Makefile recipes are the exception, because make requires a tab.
- One declaration per line, and one blank line between functions.
- Functions and variables: `snake_case`. Macros and constants: `UPPER_CASE`. Types: `snake_case_t`.
- Interrupt handlers keep their ARM/ST names (`SysTick_Handler`), because the vector table and the weak aliases match on the name.
- Functions used in one file only are `static`.
- Use fixed-width types from `<stdint.h>`, and the `u` suffix on register constants.

## After changing code

Run `make` in `user/` and fix every warning. A refactor must not change behavior, so compare the build before and after. Report what was checked, and say plainly if it was not run on the board.
