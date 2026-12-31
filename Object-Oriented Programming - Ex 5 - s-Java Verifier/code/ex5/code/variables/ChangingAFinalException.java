package ex5.code.variables;

/**
 * This exception is thrown when there is an attempt to change a final variable.
 * 
 * <p>Final variables are constants and cannot be modified once they are initialized.
 * Attempting to change their value will result in this exception being thrown.</p>
 */
public class ChangingAFinalException extends Exception {
}
