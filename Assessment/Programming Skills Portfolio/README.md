# Programming Skills Portfolio

This folder contains three independent C++17 console programs. The supplied
portfolio brief describes the overall deliverables but does not include detailed
specifications for the three challenges, so the implementations below follow the
challenge names and supplied data files.

## Challenges

1. **CO2 Calculator** (`CO2 Calculator/CO2 Calculator.cpp`): calculates annual
   CO2-equivalent emissions for up to ten user-defined activities. Enter an
   activity amount and its matching emission factor in kg CO2e per unit. Factors
   are entered rather than assumed because they vary by location, year, and
   methodology.
2. **Alexa Make a Joke** (`Alexa Make a Joke/Alexa Make a Joke.cpp`): reads
   `randomJokes.txt`, separates each setup from its punchline at the first
   question mark, and presents jokes in a shuffled order without repeats until
   the list cycles. Request a joke with N or `Alexa, tell me a joke`; P reveals
   its punchline.
3. **Book Manager** (`Book Manager/Book Manager.cpp`): reads and updates the
   supplied `bookData.txt`; supports listing, ID lookup, adding, updating, and
   deleting books, changing availability, and sorting by title.

## Build and run

Use a C++17 compiler such as GCC or Clang. Build each program from its own
challenge folder so its relative data-file path resolves:

```powershell
Set-Location "CO2 Calculator"
g++ -std=c++17 -Wall -Wextra -pedantic "CO2 Calculator.cpp" -o CO2Calculator
.\CO2Calculator.exe

Set-Location "..\Alexa Make a Joke"
g++ -std=c++17 -Wall -Wextra -pedantic "Alexa Make a Joke.cpp" -o JokeAssistant
.\JokeAssistant.exe

Set-Location "..\Book Manager"
g++ -std=c++17 -Wall -Wextra -pedantic "Book Manager.cpp" -o BookManager
.\BookManager.exe
```

The joke and book programs must be launched from the same directory as their
respective `.txt` data files. With GCC installed through MSYS2, use the UCRT64
terminal (or add its `ucrt64/bin` folder to `PATH`) so the runtime libraries can
be found. The Book Manager saves updates to `bookData.txt`; make a backup before
trying the add, delete, or availability options.

## Documentation and remaining assessment work

The supplied walkthrough shows an earlier example with a BMI calculator, rather
than this archive's CO2 calculator. Its joke and book examples specify maximum
lengths of 100 and 200 lines respectively. These implementations exceed those
limits; confirm the current challenge instructions and line limits with your
tutor before submission. The current archive does not contain those instructions.

`Programming Skills Portfolio Documentation.docx` contains AI-generated draft
explanations and an acknowledgement. The brief requires the majority of the
written content to be the student's own. Substantially rewrite the explanations
in your own words and verify them against your understanding and the detailed
challenge prompts; maintain 200-250 words per challenge (600-750 total).
Replace the repository URL placeholder and review the acknowledgement and
references before submission. The five Moodle quizzes are not included in this
workspace and must be completed on Moodle. This project must be pushed to your
assigned CodeLab II GitHub repository before submitting the documentation.
