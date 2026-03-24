import java.util.Hashtable;
import java.util.Scanner;

class Symbol {
    String type;

    Symbol(String type) {
        this.type = type;
    }

    public String toString() {
        return type;
    }
}

public class Enve {
    private Hashtable<String, Symbol> table;
    protected Enve prev;

    public Enve(Enve p) {
        table = new Hashtable<>();
        prev = p;
    }

    public void put(String s, Symbol sym) {
        table.put(s, sym);
    }

    public Symbol get(String s) {
        for (Enve e = this; e != null; e = e.prev) {
            Symbol found = e.table.get(s);
            if (found != null)
                return found;
        }
        return null;
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        Enve env = new Enve(null);
        StringBuilder output = new StringBuilder();

        System.out.println("Maharaja M 2303717710421027");
        System.out.println("Enter your entire program in one line:");
        String input = sc.nextLine().trim();

        // Add spaces around braces and semicolons for proper tokenization
        input = input.replace("{", " { ")
                     .replace("}", " } ")
                     .replace(";", " ; ");

        // Split input into tokens
        String[] tokens = input.split("\\s+");
        int i = 0;

        while (i < tokens.length) {
            String token = tokens[i].trim();

            if (token.isEmpty()) { // Skip empty tokens
                i++;
                continue;
            }

            if (token.equals("{")) {
                env = new Enve(env); // enter new scope
                output.append("{ ");
                i++;
            } else if (token.equals("}")) {
                env = env.prev; // exit scope
                output.append("} ");
                i++;
            } else if (token.equals(";")) {
                i++; // end of statement
            } else {
                // Check for declaration: type id ;
                if (i + 2 < tokens.length && tokens[i + 2].equals(";")) {
                    String type = token;
                    String id = tokens[i + 1];
                    env.put(id, new Symbol(type));
                    output.append(id + " : " + type + "; ");
                    i += 3;
                }
                // Check for usage: id ;
                else if (i + 1 < tokens.length && tokens[i + 1].equals(";")) {
                    String id = token;
                    Symbol sym = env.get(id);
                    if (sym != null) {
                        output.append(id + " : " + sym + "; ");
                    } else {
                        output.append(id + " : undefined; ");
                    }
                    i += 2;
                } else {
                    System.out.println("Invalid token sequence near: " + token);
                    i++; // move forward to prevent infinite loop
                }
            }
        }

        System.out.println("\nTranslated output:");
        System.out.println(output.toString());   sc.close();
    }
}