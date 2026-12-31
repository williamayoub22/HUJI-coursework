package ex5.util;

import ex5.code.variables.Variable;

public class Constants {
    /*____________________variables____________________*/
    public static final String CHAR_KEYWORD = "char";
    public static final String STRING_KEYWORD = "String";
    public static final String BOOLEAN_KEYWORD = "boolean";
    public static final String INT_KEYWORD = "int";
    public static final String DOUBLE_KEYWORD = "double";
    public static final String FINAL_KEYWORD = "final";
    public static final String VOID_KEYWORD = "void";
    public static final String IF_KEYWORD = "if";
    public static final String WHILE_KEYWORD = "while";
    /*____________________signs____________________*/
    public static final String EQ_SIGN = "=";
    public static final String CLOSING_BRACKET = "}";
    public static final String COMMENT = "//";
    public static final String FILE_FORMAT = ".sjava";
    /*var code line types*/
    public static final int DECLARATION = 0;
    public static final int ASSIGNMENT = 1;

    public static final String UNINITIALIZED_VALUE=null;
    public static final String DUMMY_TYPE="dummyType";

    public static final int LEGAL_CODE_OUTPUT = 0;
    public static final int ILLEGAL_CODE_OUTPUT = 1;
    public static final int IO_EXCEPTION_OUTPUT = 2;

    /*____________________signs____________________*/
    public static final int GLOBAL_SCOPE_NUMBER = 0;

    /* ================================== MESSAGES ==================================*/
    public static final Variable VAR_NOT_FOUND = null;

    /* ================================== MESSAGES ==================================*/
    public static final String INVALID_VAR_NAME_EXCEPTION = "Invalid variable name.";
    public static final String INVALID_VAR_VAL_EXCEPTION = "Invalid variable value.";
    public static final String UNASSIGNED_FINAL_EXCEPTION = "Final variable is unassigned.";
    public static final String UNASSIGNED_RIGHT_SIDE_EXCEPTION = "Right side of assignment" +
            " is unassigned.";
    public static final String CHANGING_A_FINAL_EXCEPTION = "Cannot change a final variable.";
    public static final String USED_VAR_NAME_EXCEPTION = "Variable name already used.";
    public static final String VAR_NOT_FOUND_EXCEPTION = "Variable not found.";
    public static final String VAR_TYPE_EXCEPTION = "Variable type mismatch.";
    public static final String GENERAL_VAR_EXCEPTION = "General variable error.";
    public static final String CALL_METHOD_FROM_GLOBAL_EXCEPTION = "Cannot call method" +
            " from global scope.";
    public static final String DECLARE_METHOD_IN_LOCAL_EXCEPTION = "Cannot declare method" +
            " in local scope.";
    public static final String METHOD_MATCH_NOT_FOUND_EXCEPTION = "No matching method for the " +
            "called method" +
            " found.";
    public static final String PARAMETER_NOT_FOUND_EXCEPTION = "Parameter not found.";
    public static final String METHOD_ALREADY_EXISTS_EXCEPTION = "Method already exists.";
    public static final String UNINITIALIZED_PARAM_EXCEPTION = "Parameter is uninitialized.";
    public static final String WRONG_BRACKET_NUMBER_EXCEPTION = "Incorrect number of brackets.";
    public static final String UNRECOGNIZED_LINE_EXCEPTION = "Unrecognized line.";
    public static final String METHOD_END_RETURN_EXCEPTION = "Method must end with a" +
            " return statement.";
    public static final String CONDITION_IN_GLOBAL_EXCEPTION = "Condition cannot be at global" +
            " scope.";
    public static final String RETURN_AT_GLOBAL_SCOPE_EXCEPTION = "Return statement cannot be at " +
            "global scope.";
    public static final String WRONG_METHOD_NAME_EXCEPTION = "Incorrect method name.";
    public static final String WRONG_VAR_IN_CONDITION_EXCEPTION = "Incorrect variable in" +
            " condition.";
    public static final String SEPERATOR_CONDITION_EXCEPTION = "wrong number of && or || in " +
            "condition";

    public static final String SEPERATOR_METHOD_EXCEPTION = "wrong number of ','" +
            "  in method call";
    public static final String ILLEGAL_PARAM_NAME_EXCEPTION = "method name is wrong in method " +
            "declaration";

    public static final String UNINITIED_VAR_INCOND_EXCEPTION = "used a var in a while/if that " +
            "wasn't initialized";

    public static final String VAR_NOT_FOUND_COND_EXCEPTION = "used a reference to in if/while a " +
            "var that " + "wasn't found";



    public static final String ARG_COUNT_EXCEPTION = "Condition cannot be at global scope.";
    public static final String WRONG_FILE_FORMAT = "wrong file format";
    public static final String WRONG_FILE_NAME = "wrong file name";
    public static final int FILE_ARG_NUMBER = 0;

}
