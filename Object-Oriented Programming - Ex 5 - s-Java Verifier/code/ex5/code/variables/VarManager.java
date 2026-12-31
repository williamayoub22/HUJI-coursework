package ex5.code.variables;

import ex5.util.Constants;
import java.util.ArrayList;
import java.util.List;

/**
 * Manages variable declarations and assignments within different scopes.
 */
public class VarManager {

    private final VarTable allVars = new VarTable();

    /**
     * Adds a new scope level.
     */
    public void addScope() {
        this.allVars.increaseScopeLevel();
    }

    /**
     * Decreases the current scope level.
     */
    public void decreaseScope() {
        this.allVars.decreaseScopeLevel();
    }

    /**
     * Adds a list of variables to the current scope.
     *
     * @param potentialVars List of variables to be added.
     * @param codeLineType  Type of the code line (declaration or assignment).
     * @throws GeneralVarException if there is an error adding the variables.
     */
    public void addVarsToList(List<Variable> potentialVars, int codeLineType)
            throws GeneralVarException, ChangingAFinalException {
        for (Variable var : potentialVars) {
            addVar(var, codeLineType);
        }
    }

    /* ############## check line type  ##############*/
    private boolean isVarToVarDecLine(Variable var, int codeLineType) {
        boolean cond1 = codeLineType == Constants.DECLARATION;
        boolean cond2 = Variable.isValidName(var.getValue());
        return cond1 && cond2;
    }

    private boolean isVarToSimpleDecLine(Variable var, int codeLineType) {
        boolean cond1 = codeLineType == Constants.DECLARATION;
        boolean cond2 = Variable.isValidSimpleValue(var.getValue(), var.getType());
        return cond1 && cond2;
    }

    private boolean isVarToVarAssignLine(Variable var, int codeLineType) {
        boolean cond1 = codeLineType == Constants.ASSIGNMENT;
        boolean cond2 = Variable.isValidName(var.getValue());
        return cond1 && cond2;
    }

    private boolean isVarToSimpleAssignLine(Variable var, int codeLineType)
            throws VarNotFoundException {

        boolean cond1 = codeLineType == Constants.ASSIGNMENT;
        if (!cond1) {
            return false;
        }

        Variable varWeWantToChange = findVarInUpperScope(var.getName());
        if(varWeWantToChange == Constants.VAR_NOT_FOUND){
            throw new VarNotFoundException();
        }

        boolean cond2 = Variable.isValidSimpleValue(var.getValue(),
                varWeWantToChange.getType());
        return cond2;
    }


    /* ############## add var ##############*/

    /**
     * Adds a variable to the current scope based on the code line type.
     *
     * @param var          The variable to be added.
     * @param codeLineType Type of the code line (declaration or assignment).
     * @throws GeneralVarException if there is an error adding the variable.
     */
    private void addVar(Variable var, int codeLineType) throws GeneralVarException, ChangingAFinalException {

        if (!Variable.isValidName(var.getName())) {
            throw new InvalidVarNameException();
        }
        if (!Variable.isValidSimpleValue(var.getValue(), var.getType())
                && !Variable.isValidName(var.getValue())) {
            throw new InvalidVarValException();
        }
        if (isVarToSimpleDecLine(var, codeLineType)) {
            declareVarToSimpleValue(var);
        } else if (isVarToVarDecLine(var, codeLineType)) {
            declareVarToVar(var);
        } else if (isVarToSimpleAssignLine(var, codeLineType)) {
            assignVarToSimpleValue(var);
        } else if (isVarToVarAssignLine(var, codeLineType)) {
            assignVarToVar(var);
        } else {
            throw new GeneralVarException();
        }
    }

    /**
     * Declares a variable with another variable's value.
     *
     * @param var The variable to be declared.
     * @throws UsedVarNameException        if the variable name is already used.
     * @throws VarNotFoundException        if the right-hand side variable is not found.
     * @throws VarTypeException            if the types do not match.
     * @throws UnassignedRightSideException if the right-hand side variable is unassigned.
     */
    private void declareVarToVar(Variable var) throws UsedVarNameException,
            VarNotFoundException, VarTypeException, UnassignedRightSideException {

        if (findVarInScope(var.getName()) != null) {
            throw new UsedVarNameException();
        }
        if (findVarInUpperScope(var.getValue()) == null) {
            throw new VarNotFoundException();

        }
        Variable rightHandSideType = findVarInUpperScope(var.getValue());
        if (!isAValidType(var, rightHandSideType)) {
            throw new VarTypeException();
        }
        Variable rightHandSide = findVarInUpperScope(var.getValue());
        String rightHandSideValue = rightHandSide.getValue();
        if (rightHandSideValue == null) {
            throw new UnassignedRightSideException();
        }
        this.allVars.addVarToCurScope(var);
    }

    /**
     * Declares a variable with a simple value.
     *
     * @param var The variable to be declared.
     * @throws UsedVarNameException if the variable name is already used.
     */
    private void declareVarToSimpleValue(Variable var) throws UsedVarNameException {

        if (findVarInScope(var.getName()) != null) {
            throw new UsedVarNameException();
        }
        this.allVars.addVarToCurScope(var);
    }

    /**
     * Assigns a variable with another variable's value.
     *
     * @param var The variable to be assigned.
     * @throws VarNotFoundException        if the variable is not found.
     * @throws UnassignedRightSideException if the right-hand side variable is unassigned.
     * @throws VarTypeException            if the types do not match.
     */
    private void assignVarToVar(Variable var) throws
            VarNotFoundException, UnassignedRightSideException, VarTypeException, ChangingAFinalException {

        if (findVarInUpperScope(var.getName()) == null) {
            throw new VarNotFoundException();
        }
        if (findVarInUpperScope(var.getValue()) == null) {
            throw new UnassignedRightSideException();
        }
        Variable leftHandSideType = findVarInUpperScope(var.getName());
        Variable rightHandSide = findVarInUpperScope(var.getValue());
        if (!isAValidType(leftHandSideType, rightHandSide)) {
            throw new VarTypeException();
        }
        String rightHandSideValue = rightHandSide.getValue();
        if (rightHandSideValue == null) {
            throw new UnassignedRightSideException();
        }
        Variable varWeWantToChange = findVarInUpperScope(var.getName());
        varWeWantToChange.setValue(var.getValue());
    }

    /**
     * Assigns a variable with a simple value.
     *
     * @param var The variable to be assigned.
     * @throws VarNotFoundException if the variable is not found.
     */
    private void assignVarToSimpleValue(Variable var) throws VarNotFoundException,
            ChangingAFinalException {
        Variable varWeWantToChange = findVarInUpperScope(var.getName());
        if (varWeWantToChange == null) {
            throw new VarNotFoundException();
        }

        varWeWantToChange.setValue(var.getValue());
    }
    /* ############## find ##############*/

    /**
     * Finds a variable in the current scope.
     *
     * @param varName The name of the variable.
     * @return The variable if found, otherwise null.
     */
    private Variable findVarInScope(String varName) {
        return this.allVars.findInCurScope(varName);
    }

    /**
     * Finds a variable in the upper scope.
     *
     * @param varName The name of the variable.
     * @return The variable if found, otherwise null.
     */
    public Variable findVarInUpperScope(String varName) {
        return   this.allVars.findInUpperScope(varName);
    }

    /**
     * Overwrites global variables.
     */
    public void overWriteGlobalVars(){
        this.allVars.overWriteGlobalVars();
    }

    /**
     * Sets global variables.
     */
    public void setGlobalVars(){
        this.allVars.setGlobalVars();
    }

    /**
     * Checks if the types of two variables are compatible.
     *
     * @param a The first variable.
     * @param b The second variable.
     * @return True if the types are compatible, otherwise false.
     */
    private boolean isAValidType(Variable a, Variable b) {
        String typeA = a.getType();
        String typeB = b.getType();

        boolean aIsBool = typeA.equals(Constants.BOOLEAN_KEYWORD);
        boolean aIsDouble = typeA.equals(Constants.DOUBLE_KEYWORD);

        boolean bIsBool = typeB.equals(Constants.BOOLEAN_KEYWORD);
        boolean bIsDouble = typeB.equals(Constants.DOUBLE_KEYWORD);
        boolean bIsInt = typeB.equals(Constants.INT_KEYWORD);

        boolean sameType = typeA.equals(typeB);
        boolean possibility1 = aIsBool && (bIsBool || bIsDouble || bIsInt);
        boolean possibility2 = aIsDouble && (bIsDouble || bIsInt);


        return (sameType || possibility1 || possibility2);
    }


}
