# minishell
Minishell working GitHub

## Task-List
[ ] - Architecture of minishell
[ ] - Role in charge of

# Resources
https://gist.github.com/bralee42/6d410a01951ab6011e4e722cc40f5d89

Use these test cases on bash (NOT zsh, NOT fish) - study the outputs, make sense of it.

Read GNU Reference Bash Manual: https://www.gnu.org/software/bash/manual/bash.html
No need to use everything, but they provide good explanations on the behaviours

My personal strategy:

Think very, very hard on the process flow of how you want to structure your program for minishell
1a. Use test cases to determine behaviour - lookup Tokenization/Lexing, Parsing (syntax error checks), <stuff in between>, Expansions, Execution
1b. For stuff in-between, try it out on your own - when does heredoc collection take place? Before expansion, before execution, before redirects...?
--- For everything above, think - when one fails, do I proceed to next stage, etc.
2. Signal handling, forking for child/parent processes - this is high-level architecture. Decide on this earlier rather than later - you don't want to build an entire program then have to change the decision-point where you decide to fork/implement a signal handler and then have to modify tons of code
3. TEST TEST TEST TEST TEST - make sure to run on Bash instead of any other shell
4. Decide on data structure also - lookup Abstract Syntax Tree, or the shunting yard algorithm / Reverse Polish Notation

