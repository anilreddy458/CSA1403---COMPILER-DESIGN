# Assignment 1 (CO1): Lexical Analyzer and Token Specification

**Name:** Yarramreddy Anil
**Register No:** 192424363

## Aim
To write a lexical analyzer in C that ignores spaces and comments, classifies each token and counts the tokens.

## Token specification

| Token | Pattern (regular expression) | Examples |
|---|---|---|
| Keyword | `int\|float\|char\|double\|void\|if\|else\|for\|while\|do\|return\|break\|continue` | `int`, `return` |
| Identifier | `[A-Za-z_][A-Za-z0-9_]*` (not a keyword) | `main`, `a` |
| Number | `[0-9][0-9.]*` | `10`, `3.14` |
| String | `"([^"\\]\|\\.)*"` | `"hello"` |
| Operator | `[+\-*/%=<>!]=?\|[&\|]\|\+\+\|--\|&&\|\\|\\|\|<<\|>>` | `+`, `<=`, `&&` |
| Delimiter | `[(){}\[\];,]` | `(`, `;` |

Ignored: whitespace, `//` line comments and `/* */` block comments.

## How to run
```
gcc lexer.c -o lexer
./lexer
```
The program reads `input.txt` from the same folder.

## Result
The sample input gives **30 tokens**.

## Limitations
Character constants, preprocessor lines and compound operators such as `<<=` are not handled as single tokens.
