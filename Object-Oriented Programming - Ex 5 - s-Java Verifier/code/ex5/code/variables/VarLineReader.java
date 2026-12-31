package ex5.code.variables;

import ex5.util.Constants;

import java.util.ArrayList;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * This class is responsible for reading and parsing lines of code that declare or assign variables.
 * It supports handling multiple declarations and assignments in a single line.
 */
public class VarLineReader {

    private static final String ALL_POSSIBLE_TYPES_REGEX = "(" +
            Constants.BOOLEAN_KEYWORD + "|" +
            Constants.STRING_KEYWORD + "|" +
            Constants.CHAR_KEYWORD + "|" +
            Constants.INT_KEYWORD + "|" +
            Constants.DOUBLE_KEYWORD + ")";
    private static final ArrayList<Variable> EMPTY_LIST = null;
    private static final int IS_FINAL_GROUP = 1;
    private static final int TYPE_GROUP = 2;
    private static final String VAR_DEC_REGEX = "^\\s*(final\\s+)?(" +
            ALL_POSSIBLE_TYPES_REGEX + ")" + "\\b[^;]+(;\\s*)+\\s*$";
    private static final String ASSIGNMENT_REGEX =
            "^\\s*(\\w+\\s*=\\s*[+-]?\\s*(\\w+|\"[^\"]*\"|'[^']*'|\\d+)" +
                    "\\s*(,\\s*\\w+\\s*=\\s*[+-]?\\s*" +
                    "(\\w+|\"[^\"]*\"|'[^']*'|\\d+)\\s*)*);\\s*(;\\s*)*\\s*$";
    private static final String COMMA = ",";
    private static final String FINA_AND_TYPES_REGEX =
            "^\\s*(final\\s+)?(" + ALL_POSSIBLE_TYPES_REGEX +
                    ")\\b\\s*";
    private static final String EMPTY_STRING = "";
    private static final String SINGLE_ASSIGNMENT_REGEX = "^\\s*(\\w+)\\s*[-+]" +
            "?\\s*(=\\s*([^,;=]+)\\s*)?;*\\s*$";
    private static final int NAME_GROUP = 1;
    private static final int VALUE_GROUP = 3;

    private Boolean isFinal = false; /* does code line start with final? */
    private String varType = Constants.DUMMY_TYPE; /*type of the variable*/
    /*list of added vars with name and value*/
    private ArrayList<Variable> newVars = new ArrayList<>();
    private int codeLineType = Constants.DECLARATION;
    private final String codeLine;

    /**
     * Constructor that initializes the VarLineReader with a line of code.
     * It processes the line to determine if it is a declaration or assignment.
     *
     * @param codeLine the line of code to be processed
     * @throws GeneralVarException if the code line is invalid
     * @throws UnassignedFinalException if a final variable is declared without an assignment
     */
    public VarLineReader(String codeLine) throws GeneralVarException,
            UnassignedFinalException {
        this.codeLine = codeLine;
        handleCodeLine();
    }

    /**
     * Returns the list of variables parsed from the code line.
     *
     * @return an ArrayList of Variable objects
     */
    public ArrayList<Variable> getVars() {
        return this.newVars;
    }

    /**
     * Returns the type of the code line (declaration or assignment).
     *
     * @return an integer representing the code line type
     */
    public int getCodeLineType() {
        return codeLineType;
    }

    /**
     * Checks if the code line represents a variable declaration or assignment.
     *
     * @return true if the code line is a variable line, false otherwise
     */
    public boolean isAVarLine() {
        return this.newVars != EMPTY_LIST;
    }

    /* ========================== Stage 1 - is it a dec line ==========================*/

    /**
     * Checks if the line represents a variable declaration.
     *
     * @param codeLine the line of code to be checked
     * @return true if the line is a variable declaration, false otherwise
     */
    private boolean isVarDec(String codeLine) {
        Pattern p = Pattern.compile(VAR_DEC_REGEX);
        Matcher m = p.matcher(codeLine);
        if (m.matches()) {
            String isFinal = m.group(IS_FINAL_GROUP);
            String type = m.group(TYPE_GROUP);
            setFinalAndType(isFinal, type);
        }
        return m.matches();
    }

    /**
     * Checks if the line represents a variable assignment.
     *
     * @param codeLine the line of code to be checked
     * @return true if the line is a variable assignment, false otherwise
     */
    private boolean isVarAssignment(String codeLine) {
        Pattern p = Pattern.compile(ASSIGNMENT_REGEX);
        Matcher m = p.matcher(codeLine);

        return m.matches();
    }

    /**
     * Sets the final and type properties based on the parsed code line.
     *
     * @param isFinal the final keyword if present
     * @param type the type of the variable
     */
    private void setFinalAndType(String isFinal, String type) {
        if (isFinal != null) { /* is final =? true*/
            this.isFinal = true;
        } else {
            this.isFinal = false;
        }
        /*set the type of the var*/
        this.varType = removeWhiteSpace(type);
    }

    /* ========================== Stage 2 - handle code ==========================*/

    /**
     * Processes the code line to determine its type and handle it accordingly.
     *
     * @throws GeneralVarException if the code line is invalid
     * @throws UnassignedFinalException if a final variable is declared without an assignment
     */
    private void handleCodeLine() throws GeneralVarException, UnassignedFinalException {
        if (isVarDec(codeLine)) {

            this.codeLineType = Constants.DECLARATION;
            handleMultiDec(codeLine);
            return;
        }
        if (isVarAssignment(codeLine)) {

            this.codeLineType = Constants.ASSIGNMENT;
            handleMultiDec(codeLine);
            return;
        }
        this.newVars = EMPTY_LIST;
    }

    /*split multi dec line and check them*/

    /**
     * Splits a line with multiple declarations and processes each declaration.
     *
     * @param codeLine the line of code to be processed
     * @throws GeneralVarException if the code line is invalid
     * @throws UnassignedFinalException if a final variable is declared without an assignment
     */
    private void handleMultiDec(String codeLine) throws
            GeneralVarException, UnassignedFinalException {
        codeLine = codeLine.replaceAll(FINA_AND_TYPES_REGEX, EMPTY_STRING);
        String[] splitLine = codeLine.split(COMMA);
        for (String s : splitLine) {
            handleSingleDec(s);
        }
    }

    /**
     * Processes a single variable declaration or assignment.
     *
     * @param codeLine the line of code to be processed
     * @throws GeneralVarException if the code line is invalid
     * @throws UnassignedFinalException if a final variable is declared without an assignment
     */
    private void handleSingleDec(String codeLine) throws
            GeneralVarException, UnassignedFinalException {
        checkUnassignedFinal(codeLine);
        Pattern p = Pattern.compile(SINGLE_ASSIGNMENT_REGEX);
        Matcher m = p.matcher(codeLine);
        if (m.matches()) {
            String varName = m.group(NAME_GROUP);
            String varValue = m.group(VALUE_GROUP);
            addVar(varName, varValue);
            return;
        }
        throw new GeneralVarException();
    }

    /**
     * Checks if a final variable is declared without an assignment.
     *
     * @param codeLine the line of code to be checked
     * @throws UnassignedFinalException if a final variable is declared without an assignment
     */
    private void checkUnassignedFinal(String codeLine) throws UnassignedFinalException {
        if (this.isFinal) {
            if (!codeLine.contains(Constants.EQ_SIGN)) {
                throw new UnassignedFinalException();
            }
        }
    }

    /**
     * Adds a variable to the list of parsed variables.
     *
     * @param name the name of the variable
     * @param value the value of the variable
     */
    private void addVar(String name, String value) {
        String varName = removeWhiteSpace(name);
        String varValue = null;
        /*if there was an assignment check if it is legal type*/
        if (value != null) {
            varValue = removeWhiteSpace(value);
        }
        Variable var = new Variable(this.isFinal, this.varType, varName, varValue);
        this.newVars.add(var);
    }

    /* ========================= helpers =========================*/

    /**
     * Removes whitespace from a given string.
     *
     * @param text the string from which whitespace is to be removed
     * @return the string without whitespace
     */
    private static String removeWhiteSpace(String text) {
        return text.trim();
    }


}
