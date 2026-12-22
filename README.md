# Word Scramble Challenge

A timed word game written in C. Unscramble as many words as you can in 60 seconds.

## Features

- Four categories: Animals, Technology, Sports, Countries
- Three difficulty levels: Easy, Medium, Hard
- 300 words (25 per category at each level)
- Live countdown while you type
- Results saved to `scores.txt`

## Scoring

| Level | Attempts per word | Correct | Wrong |
|---|---|---|---|
| Easy | 2 | +10 | 0 |
| Medium | 1 | +10 | 0 |
| Hard | 1 | +10 | -5 |

## How to run

The game needs Windows because it uses `conio.h` and `windows.h`.

1. Download `wordScramble.c`.
2. Open it in Dev-C++ and press F11 (Compile & Run).

Or with GCC on Windows:

```
gcc wordScramble.c -o wordScramble
wordScramble
```

Type answers in small letters.

## Team

- Saman Zehra (20261-41178)
- Preeti Kumari (20261-43065)
- Ayan Shamnani (20261-41034)
- Umaima Waseem (20261-40806)

Programming Fundamentals Lab, Institute of Business Management, Fall 2026
