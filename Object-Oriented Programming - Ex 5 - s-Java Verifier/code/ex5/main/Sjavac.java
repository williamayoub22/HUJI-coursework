package ex5.main;

import ex5.code.ConditionBlock.*;
import ex5.code.methods.*;
import ex5.code.variables.*;
import ex5.util.Constants;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.util.regex.Matcher;
import java.util.regex.Pattern;


/**
 * The Sjavac class is responsible for parsing and validating a simplified Java-like code.
 * It handles variable declarations, method declarations, method calls, and condition blocks.
 * It ensures the code follows the defined syntax and semantic rules.
 */
public class Sjavac {

    private static final String RETURN_REGEX = "^return\\s*;$";
    private static final String EMPTY_LINE_REGEX = "^\\s*$";

    private int scope = Constants.GLOBAL_SCOPE_NUMBER;
    private final VarManager varManager = new VarManager();
    private final MethodManager methodManager = new MethodManager();
    private String prevLine = null;

    /* ================= handle while/if,methods,variables =================*/

    /**
     * Handles a line that declares a variable.
     *
     * @param varLineReader the VarLineReader object that reads the variable line
     * @throws GeneralVarException if there is a general variable error
     */
    private void handleVarLine(VarLineReader varLineReader) throws GeneralVarException,
            ChangingAFinalException {
        if (this.scope != Constants.GLOBAL_SCOPE_NUMBER) {
            this.varManager.addVarsToList(varLineReader.getVars(),
                    varLineReader.getCodeLineType());
        }
    }

    /**
     * Handles a line that declares a method.
     *
     * @param codeLine the line of code that declares the method
     * @throws GeneralVarException           if there is a general variable error
     * @throws DeclareMethodInLocalException if a method is declared in a local scope
     * @throws IllegalParamNameException     if a parameter name is illegal
     */
    private void handleMethodDec(String codeLine) throws GeneralVarException,
            DeclareMethodInLocalException, IllegalParamNameException, MethodAlreadyExistsException,
            WrongMethodNameException, ChangingAFinalException {
        if (this.scope != Constants.GLOBAL_SCOPE_NUMBER) {
            throw new DeclareMethodInLocalException();
        }

        this.increaseScope();
        this.methodManager.addDeclaredMethod(MethodLineReader.getMethod(codeLine),
                this.varManager);
    }

    /**
     * Handles a line that calls a method.
     *
     * @param codeLine the line of code that calls the method
     * @throws callMethodFromGlobalException if a method is called from the global scope
     * @throws ParameterNotFoundException    if a parameter is not found
     * @throws UninitializedParamException   if a parameter is uninitialized
     * @throws IllegalParamNameException     if a parameter name is illegal
     */
    private void handleMethodCall(String codeLine) throws callMethodFromGlobalException,
            ParameterNotFoundException, UninitializedParamException, IllegalParamNameException,
            WrongMethodNameException {
        if (this.scope == Constants.GLOBAL_SCOPE_NUMBER) {
            throw new callMethodFromGlobalException();
        }
        this.methodManager.addCalledMethod(MethodLineReader.getMethod(codeLine),
                this.varManager);
    }

    /* ================= return an bracket  =================*/

    /*closing brackets*/

    /**
     * Checks if a line is a closing bracket.
     *
     * @param codeLine the line of code to check
     * @return true if the line is a closing bracket, false otherwise
     */
    private boolean isClosingBracket(String codeLine) {
        return codeLine.trim().equals(Constants.CLOSING_BRACKET);
    }

    /**
     * Handles a closing bracket in the code.
     *
     * @throws WrongBracketNumberException if the number of brackets is incorrect
     */
    private void handleClosingBracket() throws WrongBracketNumberException,
            MethodEndReturnException {
        this.decreaseScope();
        if (this.scope == Constants.GLOBAL_SCOPE_NUMBER) {
            varManager.overWriteGlobalVars();
        }
        methodMustEndWithReturn();
    }

    /**
     * Checks if a line is a return statement.
     *
     * @param codeLine the line of code to check
     * @return true if the line is a return statement, false otherwise
     */
    private boolean isReturnStatement(String codeLine) {
        return codeLine.trim().matches(RETURN_REGEX);
    }

    /**
     * Handles a return statement.
     */
    private void handleReturn() throws ReturnAtGlobalScopeException {
        if (this.scope == Constants.GLOBAL_SCOPE_NUMBER) {
            throw new ReturnAtGlobalScopeException();
        }
    }

    /* ================= Manage scopes =================*/

    /**
     * Increases the scope level.
     */
    private void increaseScope() {
        this.scope++;
        this.varManager.addScope();
    }

    /**
     * Decreases the scope level.
     *
     * @throws WrongBracketNumberException if the number of brackets is incorrect
     */
    private void decreaseScope() throws WrongBracketNumberException {
        this.scope--;
        if (this.scope < 0) {
            throw new WrongBracketNumberException();
        }
        this.varManager.decreaseScope();
    }

    /**
     * Checks if the scope has returned to the global level.
     *
     * @throws WrongBracketNumberException if the number of brackets is incorrect
     */
    private void returnedToGlobalScope() throws WrongBracketNumberException {
        if (this.scope != 0) {
            throw new WrongBracketNumberException();
        }
    }

    /**
     * Ensures that a method ends with a return statement.
     */
    private void methodMustEndWithReturn() throws MethodEndReturnException {
        /* when a closing bracket is reached  in global scope
         * this means that we got out of a method declaration(no while/if in global scope)
         * and we need to check if the last line in the method was a return statement
         * this method is called from handle bracket closing
         * */
        if (!isReturnStatement(this.prevLine) && this.scope == Constants.GLOBAL_SCOPE_NUMBER) {
            throw new MethodEndReturnException();
        }
    }

    /**
     * Handles a condition block (if/while).
     *
     * @param line the line of code that contains the condition
     * @throws ConditionInGlobalException   if a condition is in the global scope
     * @throws ParameterNotFoundException   if a parameter is not found
     * @throws UninitializedParamException  if a parameter is uninitialized
     * @throws WrongVarInConditionException if a variable in the condition is wrong
     * @throws SeperatorConditionException  if there is a separator condition error
     * @throws VarNotFoundCondException     if a variable in the condition is not found
     */
    private void handleCondition(String line) throws ConditionInGlobalException,
            UninitializedParamException,
            WrongVarInConditionException, SeperatorConditionException,
            VarNotFoundCondException, UninitiedVarInCondException {
        if (this.scope == Constants.GLOBAL_SCOPE_NUMBER) {
            throw new ConditionInGlobalException();
        }

        this.increaseScope();
        ConditionBlockLineReader.checkVar(line, varManager);

    }

    /**
     * Checks if a line is a valid comment.
     *
     * @param line the line of code to check
     * @return true if the line is a valid comment, false otherwise
     */
    private boolean isValidComment(String line) {
        return line.startsWith(Constants.COMMENT);
    }

    /**
     * Handles a single line of code.
     *
     * @param line the line of code to handle
     * @throws GeneralVarException           if there is a general variable error
     * @throws ConditionInGlobalException    if a condition is in the global scope
     * @throws UnassignedFinalException      if a final variable is unassigned
     * @throws DeclareMethodInLocalException if a method is declared in a local scope
     * @throws callMethodFromGlobalException if a method is called from the global scope
     * @throws ParameterNotFoundException    if a parameter is not found
     * @throws UninitializedParamException   if a parameter is uninitialized
     * @throws WrongBracketNumberException   if the number of brackets is incorrect
     * @throws unrecognizedLinetException    if the line is unrecognized
     * @throws WrongVarInConditionException  if a variable in the condition is wrong
     * @throws SeperatorConditionException   if there is a separator condition error
     * @throws IllegalParamNameException     if a parameter name is illegal
     * @throws VarNotFoundCondException      if a variable in the condition is not found
     */
    private void handleSingleLine1(String line) throws GeneralVarException,
            ConditionInGlobalException, UnassignedFinalException,
            DeclareMethodInLocalException, callMethodFromGlobalException,
            ParameterNotFoundException, UninitializedParamException,
            WrongBracketNumberException, unrecognizedLinetException,
            WrongVarInConditionException, SeperatorConditionException, IllegalParamNameException,
            VarNotFoundCondException, UninitiedVarInCondException, MethodAlreadyExistsException,
            WrongMethodNameException, ChangingAFinalException, MethodEndReturnException,
            ReturnAtGlobalScopeException {

        Pattern pattern = Pattern.compile(EMPTY_LINE_REGEX);
        Matcher matcher = pattern.matcher(line);
        if (matcher.matches()) {
            return;
        }
        VarLineReader varLineReader = new VarLineReader(line);
        if (varLineReader.isAVarLine()) {
            this.handleVarLine(varLineReader);
        } else if (isValidComment(line)) {

        } else if (MethodLineReader.isValidMethodDeclaration(line)) {
            this.handleMethodDec(line);
        } else if (MethodLineReader.isValidMethodCall(line)) {
            this.handleMethodCall(line);
        } else if (ConditionBlockLineReader.isValidConditionLine(line)) {
            this.handleCondition(line);
        } else if (this.isClosingBracket(line)) {
            this.handleClosingBracket();
        } else if (this.isReturnStatement(line)) {
            handleReturn();
        } else {
            throw new unrecognizedLinetException();
        }
        this.prevLine = line;

    }

    /**
     * Handles a global variable declaration.
     *
     * @param line the line of code that declares the global variable
     * @throws GeneralVarException        if there is a general variable error
     * @throws UnassignedFinalException   if a final variable is unassigned
     * @throws unrecognizedLinetException if the line is unrecognized
     */
    private void handleGlobalVar(String line) throws GeneralVarException,
            UnassignedFinalException, unrecognizedLinetException, ChangingAFinalException {
        VarLineReader varLineReader = new VarLineReader(line);
        if (varLineReader.isAVarLine()) {
            this.handleVarLineGlobal(varLineReader);
        } else if (MethodLineReader.isValidMethodDeclaration(line)) {
            this.scope++;
        } else if (ConditionBlockLineReader.isValidConditionLine(line)) {
            this.scope++;
        } else if (this.isClosingBracket(line)) {
            this.scope--;
        }
    }

    /**
     * Handles a variable declaration in the global scope.
     *
     * @param varLineReader the VarLineReader object that reads the variable line
     * @throws GeneralVarException if there is a general variable error
     */
    private void handleVarLineGlobal(VarLineReader varLineReader) throws GeneralVarException,
            ChangingAFinalException {
        if (this.scope == Constants.GLOBAL_SCOPE_NUMBER) {
            this.varManager.addVarsToList(varLineReader.getVars(),
                    varLineReader.getCodeLineType());
        }
    }

    /**
     * Handles the full code file.
     *
     * @param args the command line arguments
     * @throws IOException if an I/O error occurs
     */
    private void handleFullCode(String[] args) throws IOException {
        if (args.length != 1) {
            throw new ParameterCountException();
        }
        if (!args[0].endsWith(Constants.FILE_FORMAT)) {
            throw new WrongFileFormatException();
        }
        try (FileReader fileReader = new FileReader(args[Constants.FILE_ARG_NUMBER]);
             BufferedReader bufferedReader = new BufferedReader(fileReader);
             FileReader fileReader1 = new FileReader(args[Constants.FILE_ARG_NUMBER]);
             BufferedReader bufferedReader1 = new BufferedReader(fileReader1)
        ) {
            String singleLine;

            while ((singleLine = bufferedReader.readLine()) != null) {
                handleGlobalVar(singleLine);
            }
            returnedToGlobalScope();
            varManager.setGlobalVars();

            while ((singleLine = bufferedReader1.readLine()) != null) {
                this.handleSingleLine1(singleLine);
            }

            this.methodManager.checkMethodCalls();
            //check if we got to a negative scope after each line
            returnedToGlobalScope();
            System.out.println(Constants.LEGAL_CODE_OUTPUT);
        } catch (InvalidVarNameException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.INVALID_VAR_NAME_EXCEPTION);
        } catch (InvalidVarValException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.INVALID_VAR_VAL_EXCEPTION);
        } catch (UnassignedFinalException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.UNASSIGNED_FINAL_EXCEPTION);
        } catch (UnassignedRightSideException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.UNASSIGNED_RIGHT_SIDE_EXCEPTION);
        } catch (ChangingAFinalException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.CHANGING_A_FINAL_EXCEPTION);
        } catch (UsedVarNameException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.USED_VAR_NAME_EXCEPTION);
        } catch (VarNotFoundException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.VAR_NOT_FOUND_EXCEPTION);
        } catch (VarTypeException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.VAR_TYPE_EXCEPTION);
        } catch (GeneralVarException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.GENERAL_VAR_EXCEPTION);
        } catch (callMethodFromGlobalException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.CALL_METHOD_FROM_GLOBAL_EXCEPTION);
        } catch (DeclareMethodInLocalException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.DECLARE_METHOD_IN_LOCAL_EXCEPTION);
        } catch (MethodMatchNotFoundException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.METHOD_MATCH_NOT_FOUND_EXCEPTION);
        } catch (ParameterNotFoundException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.PARAMETER_NOT_FOUND_EXCEPTION);
        } catch (MethodAlreadyExistsException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.METHOD_ALREADY_EXISTS_EXCEPTION);
        } catch (UninitializedParamException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.UNINITIALIZED_PARAM_EXCEPTION);
        } catch (WrongBracketNumberException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.WRONG_BRACKET_NUMBER_EXCEPTION);
        } catch (unrecognizedLinetException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.UNRECOGNIZED_LINE_EXCEPTION);
        } catch (MethodEndReturnException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.METHOD_END_RETURN_EXCEPTION);
        } catch (ConditionInGlobalException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.CONDITION_IN_GLOBAL_EXCEPTION);
        } catch (ReturnAtGlobalScopeException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.RETURN_AT_GLOBAL_SCOPE_EXCEPTION);
        } catch (WrongMethodNameException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.WRONG_METHOD_NAME_EXCEPTION);
        } catch (WrongVarInConditionException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.WRONG_VAR_IN_CONDITION_EXCEPTION);
        } catch (SeperatorConditionException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.SEPERATOR_CONDITION_EXCEPTION);
        } catch (MethodSeperatorException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.SEPERATOR_METHOD_EXCEPTION);
        } catch (IllegalParamNameException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.ILLEGAL_PARAM_NAME_EXCEPTION);
        } catch (UninitiedVarInCondException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.UNINITIED_VAR_INCOND_EXCEPTION);
        } catch (VarNotFoundCondException e) {
            System.out.println(Constants.ILLEGAL_CODE_OUTPUT);
            System.err.println(Constants.VAR_NOT_FOUND_COND_EXCEPTION);
        }
    }

    /**
     * The main method that starts the Sjavac program.
     *
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Sjavac comp = new Sjavac();

        try {
            comp.handleFullCode(args);
        } catch (ParameterCountException e) {
            System.out.println(Constants.IO_EXCEPTION_OUTPUT);
            System.err.println(Constants.ARG_COUNT_EXCEPTION);
        } catch (WrongFileFormatException e) {
            System.out.println(Constants.IO_EXCEPTION_OUTPUT);
            System.err.println(Constants.WRONG_FILE_FORMAT);
        } catch (IOException e) {
            System.out.println(Constants.IO_EXCEPTION_OUTPUT);
            System.err.println(Constants.WRONG_FILE_NAME);
        }

    }
}