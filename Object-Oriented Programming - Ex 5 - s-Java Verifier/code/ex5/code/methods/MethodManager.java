package ex5.code.methods;

import ex5.code.variables.ChangingAFinalException;
import ex5.code.variables.GeneralVarException;
import ex5.code.variables.VarManager;
import ex5.code.variables.Variable;
import ex5.util.Constants;

import java.util.ArrayList;
import java.util.List;

/**
 * Manages the methods declared and called within a program.
 */
public class MethodManager {

    private static final String[] ALL_VAR_TYPES = {Constants.STRING_KEYWORD,
            Constants.CHAR_KEYWORD, Constants.INT_KEYWORD, Constants.DOUBLE_KEYWORD,
            Constants.BOOLEAN_KEYWORD,};

    private static final String CODE_LOGIC_ERROR = "logic error in code";

    private final List<Method> declaredMethods;
    private final List<Method> calledMethods;

    /**
     * Constructs a new MethodManager with empty lists of declared and called methods.
     */
    public MethodManager() {
        this.declaredMethods = new ArrayList<>();
        this.calledMethods = new ArrayList<>();
    }

    /**
     * Checks if a method name is already used in the declared methods.
     * 
     * @param methodName the name of the method to check
     * @throws MethodAlreadyExistsException if the method name is already used
     */
    private void IsMethodNameUsed(String methodName) throws MethodAlreadyExistsException {
        for (Method method : this.declaredMethods) {
            if (methodName.equals(method.getName())) {
                throw new MethodAlreadyExistsException();
            }
        }
    }

    /**
     * Adds a declared method to the list of declared methods.
     * 
     * @param method the method to add
     * @param varManager the variable manager to manage the method's parameters
     * @throws GeneralVarException if there is an error with the variables
     */
    public void addDeclaredMethod(Method method, VarManager varManager)
            throws GeneralVarException, MethodAlreadyExistsException, ChangingAFinalException {
        if (method.isDeclaration()) {
            IsMethodNameUsed(method.getName());
            declaredMethods.add(method);
            varManager.addVarsToList(method.getParameters(), Constants.DECLARATION);
        }
    }

    /**
     * Adds a called method to the list of called methods.
     * 
     * @param method the method to add
     * @param varManager the variable manager to manage the method's parameters
     * @throws ParameterNotFoundException if a parameter is not found
     * @throws UninitializedParamException if a parameter is uninitialized
     */
    public void addCalledMethod(Method method, VarManager varManager) throws
            ParameterNotFoundException, UninitializedParamException, WrongMethodNameException {
        if (!method.isDeclaration()) {
            Method newMethod = findVarTypes(method, varManager);
            calledMethods.add(newMethod);
        }
    }

    /*given a call method the var types are dummy types
     * meaning they are unknown, but later we want to check
     * if the parameters passed are of the same type
     * so we need to find the reference of the parameters
     * in order to know their types*/
    /*keep in this order don't change!!!!!*/

    /**
     * Finds the type of a single variable.
     * 
     * @param var the variable to find the type for
     * @param varManager the variable manager to search for the variable
     * @return the variable with the correct type
     * @throws ParameterNotFoundException if the variable is not found
     * @throws UninitializedParamException if the variable is uninitialized
     */
    private Variable findSingleVarType(Variable var, VarManager varManager) throws
            ParameterNotFoundException, UninitializedParamException {
        for (String type : ALL_VAR_TYPES) {
            if (Variable.isValidSimpleValue(var.getName(), type)) {
                return new Variable(false, type, null, var.getName());
            }
        }

        /*in case if myMethod(var1,var2)*/
        Variable found = varManager.findVarInUpperScope(var.getName());
        if (found == Constants.VAR_NOT_FOUND) {
            throw new ParameterNotFoundException();
        }
        if (found.getValue() == Constants.UNINITIALIZED_VALUE) {
            throw new UninitializedParamException();
        }

        return found;
    }

    /**
     * Finds the types of the variables in a method.
     * 
     * @param method the method to find the variable types for
     * @param varManager the variable manager to search for the variables
     * @return a new method with the correct variable types
     * @throws ParameterNotFoundException if a parameter is not found
     * @throws UninitializedParamException if a parameter is uninitialized
     */
    private Method findVarTypes(Method method, VarManager varManager) throws
            ParameterNotFoundException, UninitializedParamException, WrongMethodNameException {
        List<Variable> params = method.getParameters();
        List<Variable> newParams = new ArrayList<Variable>();
        for (Variable var : params) {

            Variable varWithCorrectType = findSingleVarType(var, varManager);
            newParams.add(varWithCorrectType);
        }
        return new Method(method.getName(), newParams, false);
    }

    /**
     * Checks if all called methods match a declared method.
     * 
     * @throws MethodMatchNotFoundException if a called method does not match any declared method
     */
    public void checkMethodCalls() throws MethodMatchNotFoundException {
        for (Method calledMethod : calledMethods) {
            if (!isMethodCallValid(calledMethod)) {

                throw new MethodMatchNotFoundException();
            }
        }
    }

    /**
     * Checks if a called method is valid by matching it with a declared method.
     * 
     * @param calledMethod the called method to check
     * @return true if the called method is valid, false otherwise
     */
    private boolean isMethodCallValid(Method calledMethod) {
        for (Method declaredMethod : declaredMethods) {
            if (isMethodMatch(calledMethod, declaredMethod)) {
                return true;
            }
        }
        return false;
    }

    /**
     * Checks if a called method matches a declared method.
     * 
     * @param calledMethod the called method to check
     * @param declaredMethod the declared method to match against
     * @return true if the methods match, false otherwise
     */
    private boolean isMethodMatch(Method calledMethod, Method declaredMethod) {
        if (!calledMethod.getName().equals(declaredMethod.getName())) {

            return false;
        }
        if (calledMethod.getParameters().size() != declaredMethod.getParameters().size()) {
            return false;
        }
        return areParametersMatching(calledMethod.getParameters(), declaredMethod.getParameters());
    }

    /**
     * Checks if the parameters of a called method match the parameters of a declared method.
     * 
     * @param calledParams the parameters of the called method
     * @param declaredParams the parameters of the declared method
     * @return true if the parameters match, false otherwise
     */
    private boolean areParametersMatching(List<Variable> calledParams, List<Variable>
            declaredParams) {
        for (int i = 0; i < calledParams.size(); i++) {
            if (!isValidParameter(declaredParams.get(i), calledParams.get(i))) {
                return false;
            }
        }
        return true;
    }

    /**
     * Checks if a parameter is valid by comparing it with the main variable.
     * 
     * @param mainVar the main variable to compare against
     * @param param the parameter to check
     * @return true if the parameter is valid, false otherwise
     */
    private boolean isValidParameter(Variable mainVar, Variable param) {
        if (mainVar.getType().equals(Constants.BOOLEAN_KEYWORD)) {
            Boolean isBoolType = param.getType().equals(Constants.BOOLEAN_KEYWORD);
            Boolean isIntType = param.getType().equals(Constants.INT_KEYWORD);
            Boolean isDoubleType = param.getType().equals(Constants.DOUBLE_KEYWORD);

            return isBoolType || isIntType || isDoubleType;
        } else if (mainVar.getType().equals(Constants.DOUBLE_KEYWORD)) {
            Boolean isIntType = param.getType().equals(Constants.INT_KEYWORD);
            Boolean isDoubleType = param.getType().equals(Constants.DOUBLE_KEYWORD);

            return isIntType || isDoubleType;
        } else if (mainVar.getType().equals(Constants.INT_KEYWORD)) {
            return param.getType().equals(Constants.INT_KEYWORD);
        } else if (mainVar.getType().equals(Constants.STRING_KEYWORD)) {
            return param.getType().equals(Constants.STRING_KEYWORD);
        } else if (mainVar.getType().equals(Constants.CHAR_KEYWORD)) {
            return param.getType().equals(Constants.CHAR_KEYWORD);
        } else {
            throw new IllegalArgumentException(CODE_LOGIC_ERROR);
        }
    }


}