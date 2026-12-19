# How the comments work

The source is a reconstruction of a game written in 1997–98. Most names are invented, because the
original shipped without debug symbols. The comments exist so that someone who has never seen the game
code can follow what each part does and why.

## The rule that matters most

**Comments never change the code.** Every function was checked against the original executable: first in
an emulator, then against the real game running on Windows XP. Any change to the code itself, even a
"harmless" tidy-up or a fix for an obvious bug, would undo that check. So:

- bugs in the original are **reproduced and marked**, never fixed;
- odd-looking code (unused variables, repeated work, strange casts) is usually there on purpose,
  because the original compiler produced it that way; it is explained, not cleaned up.

## Kinds of comment

### File header
At the top of every file: what the class or module is, in plain words, what part of the game it belongs
to, and which other files it works with. Technical notes about the reconstruction follow it.

### Function summary
Above each function: one to three lines saying what it does, in game terms where possible
("Moves the lift up one floor when a creature presses the up button"), not a restatement of the code.

### Inline notes
Inside a function, only where a step is not obvious: magic numbers, bit flags, message numbers,
the meaning of a field, why a step comes before another.

### Tags
Four fixed tags make the notable places searchable (`grep -rn "ORIGINAL BUG:"`):

| Tag | Meaning |
|---|---|
| `// ORIGINAL BUG:` | Something the original game gets wrong: a crash, an overrun, a wrong result, a leak. Reproduced on purpose. Says what goes wrong and when. |
| `// ORIGINAL QUIRK:` | Odd but harmless: dead code, a check that can never fail, a value computed and thrown away, inconsistent behaviour a player would not notice. |
| `// LOGIC NOTE:` | Behaviour that works but is surprising or easy to misread, such as an off-by-one that happens to be right, or an order of operations that matters. |
| `// RECONSTRUCTION NOTE:` | About the reconstruction, not the game: why the code is written in a particular shape to match the original compiler's output, or where a name is a guess. |

### Addresses
`// 0x00438fb0` above a function is the function's address in the original executable.
`// RE_CLASS(...)` and `// RE_HOOK(name, address)` lines list every reconstructed function of a class;
the validation tools read them. Both are kept exactly as they are.

## Terms used throughout

| Term | Meaning |
|---|---|
| Norn, Grendel, Ettin | The three species of creature. |
| Object, agent | Anything in the world that is not the background: toys, food, lifts, doors, creatures. |
| Script, macro | The small programs (CAOS language) attached to objects that drive their behaviour. |
| Genome, gene | A creature's DNA file; genes build its brain, chemistry, organs and appearance. |
| Lobe, neuron, dendrite | Parts of a creature's simulated brain. |
| Chemical, receptor, emitter | Parts of a creature's simulated biochemistry. |
| Kit, applet | The game's tool windows (Health Kit, Breeder's Kit, ...), each its own executable, that connect to the running world. |
| MFC | Microsoft Foundation Classes 4.2, the Windows framework the game is written in. |
| Serialize | Save to or load from a file (worlds, creatures, objects). |
