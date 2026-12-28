# console-wordle

A simple Wordle clone for the terminal, in C++.

**Created:** 18 August 2025  
**Last changed:** 19 August 2025

## About

The game picks a random five-letter word, and you have six guesses to find it. After each guess, the letters are coloured to show how close you were. Only words from the list are accepted.

## Tools and libraries

- G++ or MinGW
- C++ standard library

## Building

```
g++ main.cpp -o main
```

## Usage

Run it from the project folder, because it loads its words from `assets/`:

```
$ ./main
```

| Colour | Meaning |
|---|---|
| Green | The letter is in the right place |
| Grey | The letter isn't in the right place |

There is also a Romanian word list. To use it, set `USING_ENGLISH` to `false` in `main.cpp` and build again.

## To do

- Choosing the language in the game.

## Known bugs

- Letters that are in the word but in the wrong place should be yellow, but they are shown in grey.
- If you win with your last guess, the game ends without a message.
- Romanian letters such as `ș` count as two characters, so words with them have the wrong length.
- The screen is cleared with `cls`, which only exists on Windows. On Linux it prints an error and the game continues.

## Credits

- English words: [english-words](https://github.com/dwyl/english-words) by dwyl, in the public domain.
- Romanian words: based on [FrequencyWords](https://github.com/hermitdave/FrequencyWords) by Hermit Dave, under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/).

## License

MIT, see [LICENSE](LICENSE). This doesn't cover the word lists.
