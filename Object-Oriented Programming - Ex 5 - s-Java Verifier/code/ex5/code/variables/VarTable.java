package ex5.code.variables;

import ex5.util.Constants;

import java.util.ArrayList;
import java.util.HashSet;

/**
 * The VarTable class manages variables in different scopes.
 * It supports operations to add, find, and manage variables
 * across multiple scope levels.
 */
public class VarTable {
    private ArrayList<HashSet<Variable>> vars;
    private HashSet<Variable> globalVar = new HashSet<>();
    private int curScope = Constants.GLOBAL_SCOPE_NUMBER;

    /**
     * Overwrites the global variables with the current global scope variables.
     */
    public void overWriteGlobalVars() {
        vars.set(Constants.GLOBAL_SCOPE_NUMBER, new HashSet<Variable>());
        for (Variable var : globalVar) {
            vars.get(Constants.GLOBAL_SCOPE_NUMBER).add(copyVar(var));
        }
    }

    /**
     * Sets the global variables from the current global scope.
     */
    public void setGlobalVars() {
        for (Variable var : vars.get(Constants.GLOBAL_SCOPE_NUMBER)) {
            globalVar.add(copyVar(var));
        }
    }

    /**
     * Creates a copy of the given variable.
     *
     * @param varToCopy the variable to copy
     * @return a new Variable object that is a copy of varToCopy
     */
    private Variable copyVar(Variable varToCopy) {
        return new Variable(varToCopy.getIsFinal(), varToCopy.getType(),
                varToCopy.getName(), varToCopy.getValue());
    }

    /**
     * Constructs a new VarTable with an initial global scope.
     */
    public VarTable() {
        this.vars = new ArrayList<HashSet<Variable>>();
        this.vars.add(new HashSet<Variable>());
    }

    /**
     * Increases the scope level by adding a new scope.
     */
    public void increaseScopeLevel() {
        this.curScope++;
        this.vars.add(new HashSet<Variable>());
    }

    /**
     * Decreases the scope level by removing the current scope.
     */
    public void decreaseScopeLevel() {
        this.vars.remove(this.vars.size() - 1);
        this.curScope--;
    }

    /**
     * Adds a variable to the current scope.
     *
     * @param var the variable to add
     */
    public void addVarToCurScope(Variable var) {
        HashSet<Variable> curSet = this.vars.get(curScope);
        curSet.add(var);
    }

    /**
     * Finds a variable in the current scope by name.
     *
     * @param name the name of the variable to find
     * @return the variable if found, otherwise Constants.VAR_NOT_FOUND
     */
    public Variable findInCurScope(String name) {
        return findInKScope(name, curScope);
    }

    /**
     * Finds a variable in the current or any upper scope by name.
     *
     * @param name the name of the variable to find
     * @return the variable if found, otherwise Constants.VAR_NOT_FOUND
     */
    public Variable findInUpperScope(String name) {
        for (int i = curScope; i >= Constants.GLOBAL_SCOPE_NUMBER; --i) {
            Variable found = findInKScope(name, i);
            if (found != Constants.VAR_NOT_FOUND) {
                return found;
            }
        }
        return Constants.VAR_NOT_FOUND;
    }

    /**
     * Finds a variable in a specific scope by name.
     *
     * @param name the name of the variable to find
     * @param K    the scope level to search in
     * @return the variable if found, otherwise Constants.VAR_NOT_FOUND
     */
    private Variable findInKScope(String name, int K) {
        HashSet<Variable> curSet = this.vars.get(K);
        for (Variable cur : curSet) {
            if (cur.getName().equals(name)) {
                return cur;
            }
        }
        return Constants.VAR_NOT_FOUND;
    }
}
