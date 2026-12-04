# Day 9 - Count Characters and Words Without Counting Helpers

## Definition
Read one line. Count every character in it, including spaces and punctuation, but not the Enter/newline character. A word is a non-empty run of non-whitespace characters. Multiple spaces/tabs between words do not add words.

The programs read one character at a time and use a small custom whitespace check. They do not call `strlen`, `length`, `len`, or `split` to count the input.

## Example
Input:
```text
Hello, operating system!
```
Output:
```text
Characters: 24
Words: 3
```

## Complexity
For a line of `n` characters, the loop visits each character once.

- Time: `O(n)`
- Extra space: `O(1)`

This assumes ordinary ASCII text. Character encoding details can affect how non-ASCII symbols are counted across languages.
