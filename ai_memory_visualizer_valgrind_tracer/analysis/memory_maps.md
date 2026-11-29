# Memory Maps and Runtime Analysis

## 1. Stack vs. Heap Memory
- **Stack Memory**: Allocated implicitly on function call (`sub rsp, N`) and freed automatically on `ret`. Grows downward (`0x7fff4af76fe4` -> `0x7fff4af76f54`). Variable lifetime is strictly bound to the active stack frame.
- **Heap Memory**: Allocated explicitly via `malloc` and freed via `free`. Grows upward (`0x5648449056b0` -> `0x564844905710`). Object lifetime persists across function returns until explicitly deallocated.

## 2. stack_example.c (Recursion & Frame Reuse)
- `walk_stack(0, 3)` through `walk_stack(3, 3)` push 4 simultaneous frames (`-0x30` bytes each): `marker` at `0x7fff4af76fe4` (0), `0x7fff4af76fb4` (10), `0x7fff4af76f84` (20), and `0x7fff4af76f54` (30).
- Inside `dump_frame("enter", 3)`: `local_buf` is at `0x7fff4af76f10` (`"D"`), `local_int` is at `0x7fff4af76f04` (`103`), and `p_local` aliases `&local_int` (`0x7fff4af76f04`).
- **Lifetime & Frame Reuse**: When `dump_frame("enter", 3)` returns, its frame is popped. When `dump_frame("exit", 3)` runs next, it reuses the exact same addresses (`0x7fff4af76f04` and `0x7fff4af76f10`).

## 3. aliasing_example.c (Pointer Aliasing & Use-After-Free)
- `a = make_numbers(5)` allocates 20 bytes on the heap at `0x558390e5b6b0` (`{0, 11, 22, 33, 44}`). `make_numbers` frame variables (`i`, `arr`, `n`) expire on return, while the heap block survives.
- `b = a` creates an alias: both `a` and `b` in `main` hold `0x558390e5b6b0` (`a[2] == b[2] == 22`).
- `free(a)` releases `0x558390e5b6b0` to glibc `tcache`. Neither `a` nor `b` is set to `NULL`; both become dangling pointers.
- `b[2]` reads `1402763278` (glibc `tcache` metadata written into the freed payload), and `b[3] = 1234` writes into freed heap memory (Undefined Behavior).

## 4. heap_example.c (Nested Allocations & Leak)
- `alice` (`0x5648449056b0`) owns a nested pointer `alice->name` (`0x5648449056d0`). `bob` (`0x5648449056f0`) and `bob->name` (`0x564844905710`) are freed in reverse order (`free(bob->name)` then `free(bob)`). `person_free_partial(alice)` frees `0x5648449056b0` without freeing `0x5648449056d0`, leaking 6 bytes.

## 5. AI Error Review & Correction
- **AI Mistake 1 (Post-`free` State)**: The AI claimed `free(a)` zeroes out `0x558390e5b6b0` and unmaps the memory page, causing `b[2]` to print `0` or immediately segfault.
- **Why Wrong & Correction**: Glibc `free()` places small chunks into a user-space `tcache` free list without unmapping the virtual page or zeroing the buffer, overwriting the first bytes with `tcache` bookkeeping pointers. Corrected the map to show that `b` remains `0x558390e5b6b0`, `b[2]` reads allocator metadata (`1402763278`), and `b[3] = 1234` corrupts freed heap memory.
- **AI Mistake 2 (Stack Frame Addresses)**: The AI claimed `dump_frame` on exit gets a lower stack address than `dump_frame` on enter.
- **Why Wrong & Correction**: Unlike nested recursive calls (`walk_stack`), the enter call pops its stack frame upon `ret` before the exit call is invoked, so exit reuses `0x7fff4af76f04` and `0x7fff4af76f10`.
