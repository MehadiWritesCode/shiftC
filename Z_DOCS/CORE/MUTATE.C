# Mutation Engine (`mutate.c`)

## What this file does
This is what makes ShiftC "metamorphic" instead of just a plain
translator. It does two things to the generated C code:
1. **Renames every variable** to a random, unrelated-looking name.
2. **Injects junk code** — extra statements that don't affect the
   program's behavior, but change how the output file looks.

Both are called from `codegen.c` while it writes `output/output.c`.

## The mutation table
```c
typedef struct {
    char *original;
    char *mutated;
} MutationEntry;

static MutationEntry *mutation_table = NULL;
static int mutation_count = 0;
static int mutation_capacity = 10;
```
A growable array mapping each original ShiftLang variable name to the
random name it was assigned. This ensures **consistency** — if `x` is
renamed to `mehedi_042_x` the first time it's seen, every later use of
`x` in the same program uses that same mutated name.

## `init_mutator()`
```c
srand(time(NULL));
mutation_table = malloc(...);
```
Seeds the random number generator using the current time, so mutated
names differ between runs. Also allocates the initial mutation table.
Called once from `main.c`, before code generation starts.

## `get_mutated_variable_name()`
Builds one new random name:
```c
char *prefixes[] = {
    "result","cgpa","mehedi","section","batch",
    "fee","address","zilla","salary","color_value"
};
```
Picks a random prefix from this list, a random number `0–999`, and
appends the original variable name:
```
<prefix>_<3-digit-number>_<original-name>
```
Example: `x` might become `zilla_512_x`. The `_<original-name>` suffix
is kept so the generated code is still traceable back to the source
if you need to debug it, even though the prefix and number are random
noise.

Memory for the new name is sized precisely: longest possible prefix +
underscore + 3-digit number + underscore + original name length + 1
for the null terminator.

## `get_or_create_mutated_name()`
The function everything else calls (from `codegen.c`). Logic:
1. Search the mutation table for `original_name`.
2. If found, return the already-assigned mutated name (**consistency**
   — same source variable always maps to the same output name).
3. If not found, grow the table if needed (same doubling pattern as
   the symbol table in `ir.c`), generate a new name via
   `get_mutated_variable_name()`, store both the original and mutated
   name (both `strdup`'d), and return the new name.

## `inject_junk_code()`
Called from `codegen.c`'s statement-list loop, before some statements
(decided randomly), to write extra, harmless C code into the output.

**Logic:**
1. Give the junk block a unique id (so variable names never clash with
   real ones or with other junk blocks).
2. Declare a throwaway variable with a random value.
3. Randomly pick one of a few "junk patterns" to add on top — things
   like an unused variable, a loop that never actually runs, or a
   condition that's basically always true wrapped in an `if`.
4. Wrap the whole block in `// junk code ---` / `// ---` comments so
   it's still easy to spot when reading the output manually.

None of this touches any real ShiftLang variable or affects the
program's actual output — it exists purely to make the generated C
look different between runs, even for the same `.sc` input. This is
the part of the file most likely to change as new junk patterns are
added, since it's a good place to be creative — treat the details here
as an example implementation, not a fixed spec.

## `cleanup_mutation_table()`
Frees every stored `original` and `mutated` string, then frees the
table array itself. Called once from `main.c` after code generation
finishes.

## Why this exists
The point isn't to obfuscate maliciously — it's a demonstration of
how a compiler can apply source-level transformations (renaming,
insertion of semantically-inert code) as a distinct pass, separate
from parsing and "real" code generation. It's a good example for
learning about compiler passes and code transformation techniques.

## Related files
- `mutate.h` — public interface: `init_mutator`,
  `get_or_create_mutated_name`, `inject_junk_code`,
  `cleanup_mutation_table`.
- `codegen.c` — the only caller of these functions.
- `main.c` — calls `init_mutator()` and `cleanup_mutation_table()`.