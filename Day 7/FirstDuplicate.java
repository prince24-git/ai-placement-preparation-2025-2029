import java.util.HashSet;
import java.util.Scanner;
import java.util.Set;

public class FirstDuplicate {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        if (!scanner.hasNextInt()) {
            System.err.println("Enter a non-negative array size.");
            return;
        }
        int n = scanner.nextInt();
        if (n < 0) {
            System.err.println("Enter a non-negative array size.");
            return;
        }

        Set<Integer> seen = new HashSet<>();
        for (int i = 0; i < n; i++) {
            if (!scanner.hasNextInt()) {
                System.err.println("Could not read array element " + (i + 1) + ".");
                return;
            }
            int value = scanner.nextInt();
            if (!seen.add(value)) {
                System.out.println("First duplicate: " + value);
                scanner.close();
                return;
            }
        }

        System.out.println("No duplicate found");
        scanner.close();
    }
}
