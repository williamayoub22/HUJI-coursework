package ex5.code.methods;

/**
 * Exception thrown when an illegal parameter name is encountered.
 */
public class IllegalParamNameException extends Exception {

    /**
     * Constructs a new IllegalParamNameException with {@code null} as its detail message.
     */
    public IllegalParamNameException() {
        super();
    }

    /**
     * Constructs a new IllegalParamNameException with the specified detail message.
     *
     * @param message the detail message.
     */
    public IllegalParamNameException(String message) {
        super(message);
    }
}
