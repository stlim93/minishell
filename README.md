*This project has been created as part of the 42 curriculum by cltan, stelim.*

# minishell
Minishell working GitHub

## Task-List
1. [ ] - Architecture of minishell
2. [ ] - Role in charge of

### Functions
1. Lexer/Tokenisation
2. Parser
3. Command table (Linked List)
4. Execution  
4a. env list  
4b. Command execution

# Resources
Brandon's test cases: https://gist.github.com/bralee42/6d410a01951ab6011e4e722cc40f5d89

Bash Manual: https://www.gnu.org/software/bash/manual/bash.html

Brandon's strategy:

Think very, very hard on the process flow of how you want to structure your program for minishell
1a. Use test cases to determine behaviour - lookup Tokenization/Lexing, Parsing (syntax error checks), <stuff in between>, Expansions, Execution

1b. For stuff in-between, try it out on your own - when does heredoc collection take place? Before expansion, before execution, before redirects...?
--- For everything above, think - when one fails, do I proceed to next stage, etc.

2. Signal handling, forking for child/parent processes - this is high-level architecture. Decide on this earlier rather than later - you don't want to build an entire program then have to change the decision-point where you decide to fork/implement a signal handler and then have to modify tons of code

3. TEST TEST TEST TEST TEST - make sure to run on Bash instead of any other shell

4. Decide on data structure also - lookup Abstract Syntax Tree, or the shunting yard algorithm / Reverse Polish Notation

