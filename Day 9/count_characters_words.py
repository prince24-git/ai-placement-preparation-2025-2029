import sys


def is_whitespace(character: str) -> bool:
    return character == " " or character == "\t" or character == "\n" or character == "\r" or character == "\f" or character == "\v"


def main() -> None:
    characters = 0
    words = 0
    in_word = False

    sys.stdout.write("Enter a line: ")
    while True:
        character = sys.stdin.read(1)
        if character == "" or character == "\n" or character == "\r":
            break

        characters += 1
        if is_whitespace(character):
            in_word = False
        elif not in_word:
            words += 1
            in_word = True

    print(f"\nCharacters: {characters}")
    print(f"Words: {words}")


if __name__ == "__main__":
    main()
