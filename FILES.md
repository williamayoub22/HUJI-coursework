# Coursework file guide

[Back to the project overview](README.md)

## [Memory Latency](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency)

<details>
<summary>Files explained (5)</summary>

**`code/`**

| File | What it does or shows |
|---|---|
| [Makefile](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/code/Makefile) | Gives the computer the steps to build this C++ project. |
| [memory_latency.cpp](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/code/memory_latency.cpp) | Times how long it takes to read data in order and in random order. |
| [technical-notes.txt](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/code/technical-notes.txt) | Explains why the two lines on the chart change as the data grows. |

**`results/`**

| File | What it does or shows |
|---|---|
| [page_size.png](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/results/page_size.png) | Marks the point where the address lookup table is expected to outgrow the processor’s fast memory. |
| [results.png](Operating%20Systems%20-%20Ex%201%20-%20Memory%20Latency/results/results.png) | Compares the two reading patterns across different amounts of data. |

</details>

## [User-Level Threads](Operating%20Systems%20-%20Ex%202%20-%20User-Level%20Threads)

<details>
<summary>Files explained (3)</summary>

**`code/`**

| File | What it does or shows |
|---|---|
| [Makefile](Operating%20Systems%20-%20Ex%202%20-%20User-Level%20Threads/code/Makefile) | Gives the computer the steps to build this C++ project. |
| [technical-notes.txt](Operating%20Systems%20-%20Ex%202%20-%20User-Level%20Threads/code/technical-notes.txt) | Explains how the program remembers where a task stopped. |
| [uthreads.cpp](Operating%20Systems%20-%20Ex%202%20-%20User-Level%20Threads/code/uthreads.cpp) | Starts tasks, switches between them and keeps track of which ones are ready or waiting. |

</details>

## [MapReduce](Operating%20Systems%20-%20Ex%203%20-%20MapReduce)

<details>
<summary>Files explained (2)</summary>

**`code/`**

| File | What it does or shows |
|---|---|
| [Makefile](Operating%20Systems%20-%20Ex%203%20-%20MapReduce/code/Makefile) | Gives the computer the steps to build this C++ project. |
| [MapReduceFramework.cpp](Operating%20Systems%20-%20Ex%203%20-%20MapReduce/code/MapReduceFramework.cpp) | Assigns work, collects related items and waits for each stage to finish before starting the next. |

</details>

## [Virtual Memory](Operating%20Systems%20-%20Ex%204%20-%20Virtual%20Memory)

<details>
<summary>Files explained (2)</summary>

**`code/`**

| File | What it does or shows |
|---|---|
| [Makefile](Operating%20Systems%20-%20Ex%204%20-%20Virtual%20Memory/code/Makefile) | Gives the computer the steps to build this C++ project. |
| [VirtualMemory.cpp](Operating%20Systems%20-%20Ex%204%20-%20Virtual%20Memory/code/VirtualMemory.cpp) | Finds the physical location behind an address and makes space for missing data. |

</details>

## [Generic Markov Chain](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain)

<details>
<summary>Files explained (5)</summary>

**`code/`**

| File | What it does or shows |
|---|---|
| [makefile](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain/code/makefile) | Builds either the board game or the text generator. |
| [markov_chain.c](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain/code/markov_chain.c) | Records possible next steps and picks one according to how likely it is. |
| [markov_chain.h](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain/code/markov_chain.h) | Lists the information and operations shared by both examples. |
| [snakes_and_ladders.c](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain/code/snakes_and_ladders.c) | Simulates a player moving around the board, including jumps up ladders and down snakes. |
| [tweets_generator.c](C%20and%20C%2B%2B%20Programming%20-%20Ex%203b%20-%20Generic%20Markov%20Chain/code/tweets_generator.c) | Reads example sentences and produces short messages one word at a time. |

</details>

## [s-Java Verifier](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier)

<details>
<summary>Files explained (41)</summary>

A **variable** is a name that holds a value. A **method** is a named set of instructions. Files ending in `Exception.java` describe individual errors that the checker can report.

**`code/ex5/code/ConditionBlock/`**

| File | What it does or shows |
|---|---|
| [ConditionBlockLineReader.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/ConditionBlock/ConditionBlockLineReader.java) | Checks the tests used in “if” and “while” statements. |
| [SeperatorConditionException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/ConditionBlock/SeperatorConditionException.java) | The parts of a condition are joined incorrectly. |
| [UninitiedVarInCondException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/ConditionBlock/UninitiedVarInCondException.java) | A condition uses a variable before it has a value. |
| [VarNotFoundCondException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/ConditionBlock/VarNotFoundCondException.java) | A condition refers to an unknown variable. |
| [WrongVarInConditionException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/ConditionBlock/WrongVarInConditionException.java) | A condition uses a kind of value that cannot be tested here. |

**`code/ex5/code/methods/`**

| File | What it does or shows |
|---|---|
| [IllegalParamNameException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/methods/IllegalParamNameException.java) | An input to a method has an invalid name. |
| [Method.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/methods/Method.java) | Stores a named set of instructions and the inputs it expects. |
| [MethodAlreadyExistsException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/methods/MethodAlreadyExistsException.java) | Two methods have the same name. |
| [MethodLineReader.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/methods/MethodLineReader.java) | Reads a line that defines or calls a method. |
| [MethodManager.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/methods/MethodManager.java) | Keeps a list of available methods and checks that calls match their definitions. |
| [MethodMatchNotFoundException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/methods/MethodMatchNotFoundException.java) | A call does not match any available method. |
| [MethodSeperatorException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/methods/MethodSeperatorException.java) | The inputs in a method definition are separated incorrectly. |
| [ParameterNotFoundException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/methods/ParameterNotFoundException.java) | A call refers to an input that cannot be found. |
| [UninitializedParamException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/methods/UninitializedParamException.java) | A method receives a variable that has no value yet. |
| [WrongMethodNameException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/methods/WrongMethodNameException.java) | A method name breaks the naming rules. |

**`code/ex5/code/variables/`**

| File | What it does or shows |
|---|---|
| [ChangingAFinalException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/ChangingAFinalException.java) | The program tries to change a value marked as fixed. |
| [GeneralVarException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/GeneralVarException.java) | A line about a variable breaks the language rules. |
| [InvalidVarNameException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/InvalidVarNameException.java) | A variable has an invalid name. |
| [InvalidVarValException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/InvalidVarValException.java) | The proposed value is invalid for this variable. |
| [UnassignedFinalException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/UnassignedFinalException.java) | A fixed variable is declared without a starting value. |
| [UnassignedRightSideException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/UnassignedRightSideException.java) | The program copies from a variable that has no value yet. |
| [UsedVarNameException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/UsedVarNameException.java) | A variable name is already taken in this part of the program. |
| [Variable.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/Variable.java) | Keeps the name, kind of value and assignment status of one variable. |
| [VarLineReader.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/VarLineReader.java) | Reads lines that introduce variables or give them values. |
| [VarManager.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/VarManager.java) | Checks whether a variable is visible here and whether its new value is allowed. |
| [VarNotFoundException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/VarNotFoundException.java) | The program refers to a variable it cannot find. |
| [VarTable.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/VarTable.java) | Stores the variables available in one part of the program. |
| [VarTypeException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/code/variables/VarTypeException.java) | The kinds of values do not match. |

**`code/ex5/main/`**

| File | What it does or shows |
|---|---|
| [callMethodFromGlobalException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/main/callMethodFromGlobalException.java) | A method is called outside a method body. |
| [ConditionInGlobalException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/main/ConditionInGlobalException.java) | An “if” or “while” statement appears outside a method. |
| [DeclareMethodInLocalException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/main/DeclareMethodInLocalException.java) | A method is defined inside another block of code. |
| [MethodEndReturnException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/main/MethodEndReturnException.java) | A method is missing its required final return statement. |
| [ParameterCountException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/main/ParameterCountException.java) | The checker was started with the wrong number of file arguments. |
| [ReturnAtGlobalScopeException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/main/ReturnAtGlobalScopeException.java) | A return statement appears outside a method. |
| [Sjavac.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/main/Sjavac.java) | Starts the checker, reads the file and reports whether the program follows the rules. |
| [unrecognizedLinetException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/main/unrecognizedLinetException.java) | A line does not match any supported instruction. |
| [WrongBracketNumberException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/main/WrongBracketNumberException.java) | Opening and closing braces do not match. |
| [WrongFileFormatException.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/main/WrongFileFormatException.java) | The file does not have the expected extension. |

**`code/ex5/util/`**

| File | What it does or shows |
|---|---|
| [Constants.java](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/ex5/util/Constants.java) | Keeps common rules, labels and result codes in one place. |

**`code/`**

| File | What it does or shows |
|---|---|
| [technical-notes.txt](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/code/technical-notes.txt) | Walks through the text patterns used to recognize valid instructions. |

**`pdf/`**

| File | What it does or shows |
|---|---|
| [Class diagram (PDF)](Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier/pdf/Object-Oriented%20Programming%20-%20Ex%205%20-%20s-Java%20Verifier.pdf) | Shows how the different parts of the checker work together. |

</details>

## [Digital Communications](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications)

<details>
<summary>Files explained (29)</summary>

The `reference` and `extended` folders contain two versions of the same experiments. The `audio` folder sends a message using sound. Some experiments need extra reference signals from the course.

**`code/audio/`**

| File | What it does or shows |
|---|---|
| [audioSim.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/audio/audioSim.m) | Sends a short example sentence through the audio system and reads it back. |
| [bitstream2text.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/audio/bitstream2text.m) | Converts the received groups of bits back into letters. |
| [ChannelTXRXAudio.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/audio/ChannelTXRXAudio.m) | Handles sound playback and recording for the communication experiment. |
| [config.mat](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/audio/config.mat) | Stores settings shared by the experiment scripts. |
| [q7.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/audio/q7.m) | Recovers a text message from the supplied sound signal. |
| [RefInputAudio.mat](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/audio/RefInputAudio.mat) | Contains a recorded example signal for the receiver to decode. |
| [RX.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/audio/RX.m) | Reads the incoming signal and estimates the original zeros and ones. |
| [text2bitstream.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/audio/text2bitstream.m) | Converts letters into groups of eight zeros and ones. |
| [TX.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/audio/TX.m) | Turns zeros and ones into a signal ready to send. |

**`code/extended/`**

| File | What it does or shows |
|---|---|
| [ChannelTXRX.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/extended/ChannelTXRX.m) | Simulates the journey between sender and receiver, including noise. |
| [config.mat](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/extended/config.mat) | Stores settings shared by the experiment scripts. |
| [q2.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/extended/q2.m) | Draws the shapes used to represent each bit. |
| [q3.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/extended/q3.m) | Shows a signal before and after adding different amounts of noise. |
| [q4.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/extended/q4.m) | Tests when to read the signal and counts mistakes for two pulse shapes. |
| [q5.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/extended/q5.m) | Tests how the receiver finds the start of the message. |
| [q6.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/extended/q6.m) | Tests a message carried on a wave and measures errors as noise changes. |
| [RX.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/extended/RX.m) | Reads the incoming signal and estimates the original zeros and ones. |
| [TX.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/extended/TX.m) | Turns zeros and ones into a signal ready to send. |

**`code/reference/`**

| File | What it does or shows |
|---|---|
| [ChannelTXRX.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/reference/ChannelTXRX.m) | Simulates the journey between sender and receiver, including noise. |
| [config.mat](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/reference/config.mat) | Stores settings shared by the experiment scripts. |
| [q2.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/reference/q2.m) | Draws the shapes used to represent each bit. |
| [q3.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/reference/q3.m) | Shows a signal before and after adding different amounts of noise. |
| [q4.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/reference/q4.m) | Tests when to read the signal and counts mistakes for two pulse shapes. |
| [q5.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/reference/q5.m) | Tests how the receiver finds the start of the message. |
| [q6.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/reference/q6.m) | Tests a message carried on a wave and measures errors as noise changes. |
| [RefInputMod.mat](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/reference/RefInputMod.mat) | Supplies a sample signal and its original bits to check the receiver. |
| [RX.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/reference/RX.m) | Reads the incoming signal and estimates the original zeros and ones. |
| [TX.m](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/code/reference/TX.m) | Turns zeros and ones into a signal ready to send. |

**`pdf/`**

| File | What it does or shows |
|---|---|
| [Report (PDF)](Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications/pdf/Advanced%20Signal%20Processing%20-%20Ex%203%20-%20Digital%20Communications.pdf) | Explains the experiment and compares the measurements in charts. |

</details>

## [Image Codec](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec)

<details>
<summary>Files explained (32)</summary>

**`code/`**

| File | What it does or shows |
|---|---|
| [blocking.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/blocking.m) | Splits a picture into squares of 8 × 8 pixels. |
| [calc_bpp.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/calc_bpp.m) | Calculates how many bits, on average, were needed for each pixel. |
| [calc_psnr.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/calc_psnr.m) | Measures how closely the restored pixels match the original ones. A higher score means less error. |
| [cat800x800.bmp](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/cat800x800.bmp) | Tests fine details in fur and a patterned background. |
| [dct.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/dct.m) | Describes a square using patterns from smooth shading to fine detail. |
| [dpcm.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/dpcm.m) | Stores the change in average brightness between adjacent squares. |
| [entropy.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/entropy.m) | Packs the ordered numbers into a shorter sequence of bits. |
| [flower800x800.bmp](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/flower800x800.bmp) | Tests repeating petals and edges against a dark background. |
| [golomb_dec.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/golomb_dec.m) | Reads a number and finds where the next code starts. |
| [golomb_enc.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/golomb_enc.m) | Writes small numbers using short codes. |
| [imageDecoder.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/imageDecoder.m) | Rebuilds a picture from the compressed bits. |
| [imageEncoder.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/imageEncoder.m) | Runs all the steps that turn a picture into a compact sequence of bits. |
| [inverse_blocking.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/inverse_blocking.m) | Puts the squares back in their original positions. |
| [inverse_dct.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/inverse_dct.m) | Combines the patterns to recreate the pixels in each square. |
| [inverse_dpcm.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/inverse_dpcm.m) | Recovers each square’s brightness from the saved changes. |
| [inverse_entropy.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/inverse_entropy.m) | Unpacks the numbers from the saved bits. |
| [inverse_quantize.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/inverse_quantize.m) | Estimates the pattern strengths from the rounded values. |
| [inverse_scaling.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/inverse_scaling.m) | Returns brightness values to the original scale. |
| [inverse_zigzag.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/inverse_zigzag.m) | Places the numbers back in the square. |
| [JPEGbenchmark.mat](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/JPEGbenchmark.mat) | Holds the JPEG size and quality measurements used for comparison. |
| [NoDcpmDecoder.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/NoDcpmDecoder.m) | Reads pictures saved with that comparison switched off. |
| [NoDcpmEncoder.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/NoDcpmEncoder.m) | Compresses the picture without comparing the brightness of neighboring squares. |
| [q1b.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/q1b.m) | Prints the size and quality scores for several compression settings. |
| [q1c.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/q1c.m) | Displays the original and rebuilt pictures side by side. |
| [q1d.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/q1d.m) | Plots the tradeoff between picture quality and size against JPEG. |
| [quantize.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/quantize.m) | Rounds the pattern strengths so they take less space to store. |
| [scaling.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/scaling.m) | Adjusts brightness values to a range suitable for calculation. |
| [shades800x800.bmp](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/shades800x800.bmp) | Tests smooth changes in brightness. |
| [zakir800x800.bmp](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/zakir800x800.bmp) | Tests a portrait with a mixture of smooth areas and fine detail. |
| [zigzag.m](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/zigzag.m) | Reads the numbers in each square in a zigzag order so many zeros end up together. |
| [ZigZagOrd.mat](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/code/ZigZagOrd.mat) | Stores the order for reading and restoring the numbers in each square. |

**`pdf/`**

| File | What it does or shows |
|---|---|
| [Report (PDF)](Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec/pdf/Advanced%20Signal%20Processing%20-%20Ex%204%20-%20Image%20Codec.pdf) | Explains the experiment and compares the measurements in charts. |

</details>

## [Stereo Mosaicing](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing)

<details>
<summary>Files explained (6)</summary>

**`code/`**

| File | What it does or shows |
|---|---|
| [ex4.py](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/code/ex4.py) | Finds matching points, lines up the frames and joins strips into panoramas. |
| [requirements.txt](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/code/requirements.txt) | Lists the Python packages needed to run the program. |

**`pdf/`**

| File | What it does or shows |
|---|---|
| [Report (PDF)](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/pdf/Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing.pdf) | Shows the method, example images and where the approach struggled. |

**`results/`**

| File | What it does or shows |
|---|---|
| [bad_result.mp4](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/results/bad_result.mp4) | Shows how alignment errors can bend a stretch of grass and pavement. |
| [good_result.mp4](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/results/good_result.mp4) | Shows a scene where the path and plants line up well. |
| [viewpoint_result.mp4](Image%20Processing%20-%20Ex%204%20-%20Stereo%20Mosaicing/results/viewpoint_result.mp4) | Shows how the view of a stone wall shifts across the panorama. |

</details>

## [Stable Diffusion Personalization](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization)

<details>
<summary>Files explained (2)</summary>

**`code/`**

| File | What it does or shows |
|---|---|
| [personalization.ipynb](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization/code/personalization.ipynb) | A notebook with the steps for training the model, changing the scene and comparing generated pictures. |

**`pdf/`**

| File | What it does or shows |
|---|---|
| [Report (PDF)](Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization/pdf/Image%20Processing%20-%20Ex%205%20-%20Stable%20Diffusion%20Personalization.pdf) | Shows the method, example images and where the approach struggled. |

</details>

## [RC, RL and RLC Circuit Measurements](Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements)

<details>
<summary>Files explained (1)</summary>

**`pdf/`**

| File | What it does or shows |
|---|---|
| [Report (PDF)](Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements/pdf/Physics%20Lab%20-%20Lab%20-%20RC%2C%20RL%20and%20RLC%20Circuit%20Measurements.pdf) | Includes the circuit diagrams, measured voltage curves and comparisons with theory. |

</details>

## Running the code

These are course submissions. Some rely on extra files supplied in class, including the C and C++ interfaces and the virtual memory simulator. The image generation notebook also needs training photos, a graphics processor and access to Google Drive. The reports and saved results can be viewed on their own.
