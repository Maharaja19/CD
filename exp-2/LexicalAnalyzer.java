import java.util.*;
import java.util.regex.*;

public class LexicalAnalyzer {

    // Keywords set
    static Set<String> keywords = new HashSet<>(Arrays.asList(
            "int", "float", "if", "else", "while", "return"
    ));

    public static void main(String[] args) {
        System.out.println("Maharaja M - 2303717710421027");
        System.out.println("Give the program (press ENTER twice to finish):");

        Scanner sc = new Scanner(System.in);
        StringBuilder program = new StringBuilder();

        while (true) {
            String line = sc.nextLine();
            if (line.isEmpty()) break;   // stop input
            program.append(line).append("\n");
        }

        analyze(program.toString());
    }


    static void analyze(String input) {

        // Remove single-line comments
        input = input.replaceAll("//.*", "");

        // Remove multi-line comments
        input = input.replaceAll("/\\*(.|\\R)*?\\*/", "");

        // Token patterns
        String tokenPattern =
                "(?<KEYWORD>\\b(int|float|if|else|while|return)\\b)"
                        + "|(?<IDENTIFIER>\\b[a-zA-Z][a-zA-Z0-9]*\\b)"
                        + "|(?<NUMBER>\\b[0-9]+\\b)"
                        + "|(?<OPERATOR>==|<=|>=|=|\\+|-|\\*|/|<|>)"
                        + "|(?<SEPARATOR>[;(),{}])";

        Pattern pattern = Pattern.compile(tokenPattern);
        Matcher matcher = pattern.matcher(input);

        System.out.println("TOKENS:\n");

        while (matcher.find()) {
            if (matcher.group("KEYWORD") != null)
                System.out.println("<KEYWORD , " + matcher.group() + ">");
            else if (matcher.group("IDENTIFIER") != null)
                System.out.println("<IDENTIFIER , " + matcher.group() + ">");
            else if (matcher.group("NUMBER") != null)
                System.out.println("<NUMBER , " + matcher.group() + ">");
            else if (matcher.group("OPERATOR") != null)
                System.out.println("<OPERATOR , " + matcher.group() + ">");
            else if (matcher.group("SEPARATOR") != null)
                System.out.println("<SEPARATOR , " + matcher.group() + ">");
        }
    }
}
