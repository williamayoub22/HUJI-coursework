package ex5.code.ConditionBlock;

import ex5.code.methods.ParameterNotFoundException;
import ex5.code.methods.UninitializedParamException;
import ex5.code.variables.VarManager;
import ex5.code.variables.Variable;
import ex5.util.Constants;

import java.util.ArrayList;
import java.util.List;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * This class is responsible for reading and validating condition block lines
 * in the source code. It checks if the condition line is valid and verifies
 * the variables used in the condition.
 */
public class ConditionBlockLineReader {

    private static final String CONDITION_KEYWORDS = "(" + Constants.IF_KEYWORD + "|"
            + Constants.WHILE_KEYWORD + ")";
    private static final String CONDITION_REGEX = "\\s*" + CONDITION_KEYWORDS +
            "\\s*\\(([^\\)]+)\\)\\s*\\{";
    private static final Pattern PATTERN_CONDITION = Pattern.compile(CONDITION_REGEX);

    /**
     * Checks if the given line is a valid condition line (if or while).
     *
     * @param line the line to check
     * @return true if the line is a valid condition line, false otherwise
     */
    public static boolean isValidConditionLine(String line) {
        Matcher matcher = PATTERN_CONDITION.matcher(line);
        return matcher.matches();
    }

    /**
     * Checks the variables used in the condition line.
     *
     * @param line the condition line
     * @param varManager the variable manager to find variables
     * @throws UninitializedParamException if a variable is uninitialized
     * @throws WrongVarInConditionException if a variable is of wrong type
     * @throws SeperatorConditionException if there is a separator issue
     * @throws VarNotFoundCondException if a variable is not found
     * @throws UninitiedVarInCondException if a variable is uninitialized in condition
     */
    public static void checkVar(String line, VarManager varManager) throws
            UninitializedParamException, WrongVarInConditionException, SeperatorConditionException,
            VarNotFoundCondException, UninitiedVarInCondException {
        List<Variable> parameters = extractParameters(PATTERN_CONDITION.matcher(line));
        for (Variable var : parameters) {
            Variable found = varManager.findVarInUpperScope(var.getName());
            if (found == Constants.VAR_NOT_FOUND) {
                throw new VarNotFoundCondException();
            }
            if (found.getValue() == Constants.UNINITIALIZED_VALUE) {
                throw new UninitiedVarInCondException();
            }
            if (found.getType().equals(Constants.STRING_KEYWORD) ||
                    found.getType().equals(Constants.CHAR_KEYWORD)) {
                throw new WrongVarInConditionException();
            }
        }
    }

    private static final String[] ALL_VAR_TYPES = {
            Constants.INT_KEYWORD,
            Constants.DOUBLE_KEYWORD,
            Constants.BOOLEAN_KEYWORD,
    };

    /**
     * Checks if the given parameter is a valid boolean value.
     *
     * @param param the parameter to check
     * @return true if the parameter is a valid boolean, false otherwise
     */
    private static boolean isValidBoolean(String param) {
        for (String type : ALL_VAR_TYPES) {
            if (Variable.isValidSimpleValue(param, type)) {
                return true;
            }
        }
        return false;
    }

    private static final int PARAMS_GROUP = 2;

    /**
     * Extracts the parameters from the condition line.
     *
     * @param matcher the matcher for the condition line
     * @return a list of variables extracted from the condition line
     * @throws SeperatorConditionException if there is a separator issue
     */
    private static List<Variable> extractParameters(Matcher matcher) throws SeperatorConditionException {

        List<Variable> parameters = new ArrayList<>();
        matcher.matches();
        String params = matcher.group(PARAMS_GROUP);
        if (params != null && !params.trim().isEmpty()) {
            CheckAmountOfOrAnd(params);
            String[] paramArray = params.trim().split(SPLIT_REGEX);
            for (String param : paramArray) {
                if (!isValidBoolean(param)) {
                    parameters.add(new Variable(false, Constants.DUMMY_TYPE,
                            param, null));
                }
            }
        }
        return parameters;
    }


    private static final char OR_CHAR = '|';
    private static final char AND_CHAR = '&';
    private static final String SPLIT_REGEX = "\\s*(\\|\\||&&)\\s*";

    /**
     * Checks the amount of '&&' and '||' in the condition parameters.
     *
     * @param params the condition parameters
     * @throws SeperatorConditionException if there is a separator issue
     */
    private static void CheckAmountOfOrAnd(String params) throws SeperatorConditionException {
        int paramCount = params.trim().split(SPLIT_REGEX).length;

        int count = 0;
        for (int i = 0; i < params.length() - 1; i++) {
            if (params.charAt(i) == AND_CHAR && params.charAt(i + 1) == AND_CHAR) {
                count++;
            }
            if (params.charAt(i) == OR_CHAR && params.charAt(i + 1) == OR_CHAR) {
                count++;
            }
        }
        if (count != paramCount - 1) {
            throw new SeperatorConditionException();
        }
    }
}
