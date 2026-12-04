import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;

public class CountCharactersWords {
    private static boolean isWhitespace(int ch) {
        return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
               ch == '\f' || ch == 0x0B;
    }

    public static void main(String[] args) throws IOException {
        BufferedReader reader = new BufferedReader(new InputStreamReader(System.in));
        long characters = 0;
        long words = 0;
        boolean inWord = false;

        System.out.print("Enter a line: ");
        int ch;
        while ((ch = reader.read()) != -1 && ch != '\n' && ch != '\r') {
            characters++;
            if (isWhitespace(ch)) {
                inWord = false;
            } else if (!inWord) {
                words++;
                inWord = true;
            }
        }

        System.out.println("Characters: " + characters);
        System.out.println("Words: " + words);
    }
}
