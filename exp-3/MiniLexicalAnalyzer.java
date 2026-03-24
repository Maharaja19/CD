import java.util.Scanner;
import java.util.StringTokenizer;

public class MiniLexicalAnalyzer {

    // Keywords list
    static String[] keywords = {
        "int", "float", "double", "char",
        "if", "else", "while", "for", "return"
    };


    // Check Keyword
    static boolean isKeyword(String token) {
        for (String kw : keywords) {
            if (kw.equals(token)) {
                return true;
            }
        }
        return false;
    }

    // NFA for Identifier
    static boolean isIdentifier(String token) {
        int state = 0;

        for (int i = 0; i < token.length(); i++) {
            char ch = token.charAt(i);

            switch (state) {
                case 0:
                    if (Character.isLetter(ch)) {
                        state = 1;
                    } else {
                        return false;
                    }
                    break;

                case 1:
                    if (Character.isLetterOrDigit(ch)) {
                        state = 1;
                    } else {
                        return false;
                    }
                    break;
            }
        }
        return state == 1;
    }

    // NFA for Constant
    static boolean isConstant(String token) {
        int state = 0;

        for (int i = 0; i < token.length(); i++) {
            char ch = token.charAt(i);

            switch (state) {
                case 0:
                    if (Character.isDigit(ch)) {
                        state = 1;
                    } else {
                        return false;
                    }
                    break;

                case 1:
                    if (Character.isDigit(ch)) {
                        state = 1;
                    } else {
                        return false;
                    }
                    break;
            }
        }
        return state == 1;
    }

    // Operators
    static boolean isOperator(String token) {
        return token.equals("+") || token.equals("-") ||
               token.equals("*") || token.equals("/") ||
               token.equals("=") || token.equals(">") ||
               token.equals("<");
    }

    public static void main(String[] args) {
        System.out.println("Muthu Pavithra M - 230371771042032");

        Scanner sc = new Scanner(System.in);
        System.out.println("Enter your program:");
        String input = sc.nextLine();

        // Remove special symbols
        input = input.replace(";", "")
                     .replace("(", "")
                     .replace(")", "");

        StringTokenizer st = new StringTokenizer(input);

        while (st.hasMoreTokens()) {
            String token = st.nextToken();

            if (isKeyword(token)) {
                System.out.println("KEYWORD(" + token + ")");
            }
            else if (isIdentifier(token)) {
                System.out.println("IDENTIFIER(" + token + ")");
            }
            else if (isConstant(token)) {
                System.out.println("CONSTANT(" + token + ")");
            }
            else if (isOperator(token)) {
                System.out.println("OPERATOR(" + token + ")");
            }
        }

        sc.close();
    }
}
