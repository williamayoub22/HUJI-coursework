package ex5.code.methods;

import ex5.code.variables.Variable;
import ex5.util.Constants;

import java.util.regex.*;
import java.util.ArrayList;
import java.util.List;

/**
 * This class provides methods to read and validate method declarations and calls from strings.
 */
public class MethodLineReader {
    private static final String ALL_POSSIBLE_TYPES_REGEX = "(" +
            Constants.BOOLEAN_KEYWORD + "|" +
            Constants.STRING_KEYWORD + "|" +
            Constants.CHAR_KEYWORD + "|" +
            Constants.INT_KEYWORD + "|" +
            Constants.DOUBLE_KEYWORD + ")";

    private static final String METHOD_DECLARATION_REGEX = "^\\s*" + Constants.VOID_KEYWORD +
            "\\s+(\\w+)\\s*\\(\\s*(" +
            "(\\s*" + Constants.FINAL_KEYWORD + "\\s+)?" + ALL_POSSIBLE_TYPES_REGEX +
            "\\s+\\w+(\\s*,\\s*(" + Constants.FINAL_KEYWORD + "\\s+)?" +
            ALL_POSSIBLE_TYPES_REGEX + "\\s+\\w+)*" +
            ")?\\s*\\)\\s*\\{\\s*$";

    private static final String METHOD_CALL_REGEX = "^\\s*(\\w+)\\s*\\(\\s*([^)]*)" +
            "\\s*\\)\\s*;+\\s*$";

    private static final Pattern PATTERN_DECLARATION = Pattern.compile(
            METHOD_DECLARATION_REGEX);
    private static final Pattern PATTERN_CALL = Pattern.compile(METHOD_CALL_REGEX);

    private static final String IS_FINAL_REGEX= "^\\s*" + Constants.FINAL_KEYWORD
            + "\\b.*";
    private static final String SPLIT_REGEX1 = "\\s*,\\s*";
    private static final String SPLIT_REGEX2 = "\\s+";

    private static final int PARAMS_GROUP = 2;
    private static final int TYPE_NOT_FINAL_GROUP = 0;
    private static final int TYPE_FINAL_GROUP = 1;
    private static final int NAME_NOT_FINAL_GROUP = 1;
    private static final int NAME_FINAL_GROUP = 2;

    private static final String SPLIT_REGEX = "\\s*,\\s*";
    private static final char COMMA = ',';

    private static final String DUMMY_VALUE_STRING = "\"gg\"";
    private static final String DUMMY_VALUE_CHAR = "'c'";
    private static final String DUMMY_VALUE_INT = "5";
    private static final String DUMMY_VALUE_DOUBLE = "5.2";
    private static final String DUMMY_VALUE_BOOLEAN = "false";
    private static final String CODE_LOGIC_ERROR = "CODE logic ERROR";

    /**
     * Checks if the given string is a valid method declaration.
     *
     * @param value the string to check
     * @return true if the string is a valid method declaration, false otherwise
     */
    public static boolean isValidMethodDeclaration(String value) {
        Matcher matcher = PATTERN_DECLARATION.matcher(value);
        return matcher.matches();
    }

    /**
     * Checks if the given string is a valid method call.
     *
     * @param value the string to check
     * @return true if the string is a valid method call, false otherwise
     */
    public static boolean isValidMethodCall(String value) {
        Matcher matcher = PATTERN_CALL.matcher(value);
        return matcher.matches();
    }

    /**
     * Extracts a Method object from the given string.
     *
     * @param value the string to extract the method from
     * @return a Method object if the string is a valid method declaration or call, null otherwise
     * @throws IllegalParamNameException if the parameter name is invalid
     */
    public static Method getMethod(String value) throws IllegalParamNameException,
            WrongMethodNameException {
        Matcher matcher = PATTERN_DECLARATION.matcher(value);
        if (matcher.matches()) {
            String methodName = extractMethodName(matcher);
            List<Variable> parameters = extractParameters(matcher, true);
            return new Method(methodName, parameters, true);
        }

        matcher = PATTERN_CALL.matcher(value);
        if (matcher.matches()) {
            String methodName = extractMethodName(matcher);
            List<Variable> parameters = extractParameters(matcher, false);
            return new Method(methodName, parameters, false);
        }
        return null;
    }

    /**
     * Extracts the method name from the given matcher.
     *
     * @param matcher the matcher to extract the method name from
     * @return the method name
     */
    private static String extractMethodName(Matcher matcher) {
        return matcher.group(1);
    }

    /**
     * Extracts the parameters from the given matcher.
     *
     * @param matcher the matcher to extract the parameters from
     * @param isDeclaration true if the matcher is for a method declaration, false if it is for a method call
     * @return a list of Variable objects representing the parameters
     * @throws IllegalParamNameException if a parameter name is invalid
     */
    private static List<Variable> extractParameters(Matcher matcher, boolean isDeclaration) throws
            IllegalParamNameException {
        List<Variable> parameters = new ArrayList<>();
        String params = matcher.group(PARAMS_GROUP);
        if (params != null && !params.trim().isEmpty()) {
            CheckAmountOfCommas(params);
            String[] paramArray = params.trim().split(SPLIT_REGEX1);
            for (String param : paramArray) {
                if (isDeclaration) {
                    Pattern pattern = Pattern.compile(IS_FINAL_REGEX);
                    Matcher matcher1 =  pattern.matcher(param);
                    boolean isFinal = matcher1.matches();
                    String[] parts = param.split(SPLIT_REGEX2);
                    String type = parts[isFinal ? TYPE_FINAL_GROUP : TYPE_NOT_FINAL_GROUP];
                    String name = parts[isFinal ? NAME_FINAL_GROUP : NAME_NOT_FINAL_GROUP];
                    if (Variable.isValidName(name)) {
                        parameters.add(new Variable(isFinal, type, name,
                                generateDummyValue(type)));
                    } else {
                        //System.err.println("Invalid variable name: " + name);
                        throw new IllegalParamNameException();
                    }
                } else {
                    parameters.add(new Variable(false, Constants.DUMMY_TYPE,
                            param, null));
                }
            }
        }
        return parameters;
    }

    /**
     * Checks the amount of commas in the parameter string.
     *
     * @param params the parameter string to check
     * @throws MethodSeperatorException if the number of commas is incorrect
     */
    private static void CheckAmountOfCommas(String params){
        int paramCount = params.trim().split(SPLIT_REGEX).length;

        int count = 0;
        for (int i = 0; i < params.length(); i++) {
            if (params.charAt(i) == COMMA) {
                count++;
            }
        }
        if (count!=paramCount-1){
            throw new MethodSeperatorException();
        }
    }

    /**
     * Generates a dummy value for the given type.
     *
     * @param type the type to generate a dummy value for
     * @return a dummy value for the given type
     */
    private static String generateDummyValue(String type) {
        switch (type) {
            case Constants.STRING_KEYWORD:
                return DUMMY_VALUE_STRING;
            case Constants.CHAR_KEYWORD:
                return DUMMY_VALUE_CHAR;
            case Constants.INT_KEYWORD:
                return DUMMY_VALUE_INT;
            case Constants.DOUBLE_KEYWORD:
                return DUMMY_VALUE_DOUBLE;
            case Constants.BOOLEAN_KEYWORD:
                return DUMMY_VALUE_BOOLEAN;
            default:
                throw new RuntimeException(CODE_LOGIC_ERROR);
        }
    }

}