package ex5.code.methods;

import ex5.code.variables.Variable;

import java.util.regex.Matcher;
import java.util.regex.Pattern;
import java.util.List;

/**
 * Represents a method with a name, parameters, and a declaration status.
 */
public class Method {

    /* Constants */
    private static final String METHOD_NAME_REGEX = "^[a-zA-Z][a-zA-Z0-9_]*$";
    private static final Pattern PATTERN = Pattern.compile(METHOD_NAME_REGEX);

    private final String name;
    private final List<Variable> parameters;
    private final boolean isDeclaration;

    /**
     * Constructs a Method instance.
     *
     * @param name the name of the method
     * @param parameters the list of parameters for the method
     * @param isDeclaration whether the method is a declaration
     * @throws WrongMethodNameException if the method name is invalid
     */
    public Method(String name, List<Variable> parameters, boolean isDeclaration) throws
            WrongMethodNameException {
        if (!isValidMethodName(name)) {
            throw new WrongMethodNameException();
        }
        this.name = name;
        this.parameters = parameters;
        this.isDeclaration = isDeclaration;
    }

    /**
     * Gets the name of the method.
     *
     * @return the name of the method
     */
    public String getName() {
        return name;
    }

    /**
     * Gets the list of parameters for the method.
     *
     * @return the list of parameters
     */
    public List<Variable> getParameters() {
        return parameters;
    }

    /**
     * Checks if the method is a declaration.
     *
     * @return true if the method is a declaration, false otherwise
     */
    public boolean isDeclaration() {
        return isDeclaration;
    }

    /**
     * Validates the method name against the defined pattern.
     *
     * @param methodName the name of the method to validate
     * @return true if the method name is valid, false otherwise
     */
    public static boolean isValidMethodName(String methodName) {
        Matcher matcher = PATTERN.matcher(methodName);
        return matcher.matches();
    }
}