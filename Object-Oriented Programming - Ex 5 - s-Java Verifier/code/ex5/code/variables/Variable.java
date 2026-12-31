package ex5.code.variables;

import ex5.util.Constants;

import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * Represents a variable with a type, name, value, and finality.
 */
public class Variable {
    // ================= VALID VALUES =================
    private static final String VALID_VAR_NAME_REGEX = "^(?!\\d)(?!__)(?!_$)[a-zA-Z_][\\w]*$";
    private static final String CHAR_VALUE_REGEX = "^'[^']'$";
    private static final String INT_VALUE_REGEX = "^[+-]?\\d+$";
    private static final String DOUBLE_VALUE_REGEX = "^[+-]?(\\d*\\.\\d+|\\d+\\.\\d*|\\d+)$";
    private static final String STRING_VALUE_REGEX = "^\"[^\\\\'\",]*\"$";
    private static final String BOOLEAN_SIMPLE_VALUE_REGEX = "true|false";
    private static final String BOOLEAN_VALUE_REGEX = "^((" + BOOLEAN_SIMPLE_VALUE_REGEX +
            ")|(" + INT_VALUE_REGEX + ")|(" + DOUBLE_VALUE_REGEX + "))$";

    private final String type;
    private final String name;
    private String value;
    private final boolean isFinal;

    /**
     * Constructs a new Variable.
     *
     * @param isFinal whether the variable is final
     * @param type the type of the variable
     * @param name the name of the variable
     * @param value the value of the variable
     */
    public Variable(boolean isFinal, String type, String name, String value) {
        this.type = type;
        this.value = value;
        this.name = name;
        this.isFinal = isFinal;
    }

    /**
     * Sets the value of the variable.
     *
     * @param value the new value of the variable
     * @throws ChangingAFinalException if the variable is final
     */
    public void setValue(String value) throws ChangingAFinalException {
        if (isFinal) {
            throw new ChangingAFinalException();
        }
        this.value = value;
    }

    /**
     * Gets the name of the variable.
     *
     * @return the name of the variable
     */
    public String getName() {
        return name;
    }

    /**
     * Gets the type of the variable.
     *
     * @return the type of the variable
     */
    public String getType() {
        return type;
    }

    /**
     * Gets the value of the variable.
     *
     * @return the value of the variable
     */
    public String getValue() {
        return value;
    }

    /**
     * Checks if the variable is final.
     *
     * @return true if the variable is final, false otherwise
     */
    public boolean getIsFinal() {
        return this.isFinal;
    }

    /**
     * Validates if the given name is a valid variable name.
     *
     * @param s the name to validate
     * @return true if the name is valid, false otherwise
     */
    public static boolean isValidName(String s) {
        Pattern p = Pattern.compile(VALID_VAR_NAME_REGEX);
        Matcher m = p.matcher(s);

        return m.matches();
    }

    /**
     * Validates if the given value is a valid simple value for the specified variable type.
     *
     * @param value the value to validate
     * @param varType the type of the variable
     * @return true if the value is valid, false otherwise
     */
    public static boolean isValidSimpleValue(String value, String varType) {
        String regex = null;
        if(value ==null){
            return true;
        }
        if (varType.equals(Constants.BOOLEAN_KEYWORD)) {
            regex = BOOLEAN_VALUE_REGEX;
        } else if (varType.equals(Constants.STRING_KEYWORD)) {
            regex = STRING_VALUE_REGEX;
        } else if (varType.equals(Constants.CHAR_KEYWORD)) {
            regex = CHAR_VALUE_REGEX;
        } else if (varType.equals(Constants.INT_KEYWORD)) {
            regex = INT_VALUE_REGEX;
        } else if (varType.equals(Constants.DOUBLE_KEYWORD)) {
            regex = DOUBLE_VALUE_REGEX;
        }else if(varType.equals(Constants.DUMMY_TYPE)){
            return true;
        }

        Pattern p = Pattern.compile(regex);
        Matcher m = p.matcher(value);

        return m.matches();
    }

}
