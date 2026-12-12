# Online Examination and Quiz Management System

A team-based **C project** that provides a simple command-line quiz and
examination system. Administrators can maintain questions, students can
attend an examination, answers are evaluated automatically, scores are
calculated, and examination results are saved for later review.

> **Project status:** Planning / development\
> **Language:** C\
> **Course requirement:** Demonstrate arrays, functions, pointers,
> structures, unions, file pointers, and storage classes.

## 1. Project objectives

-   Allow an administrator to enter and manage quiz questions.
-   Display questions and answer options to students.
-   Accept student responses and evaluate them automatically.
-   Calculate and display the student's score.
-   Save questions, responses, and examination results using files.
-   Demonstrate the mandatory C concepts listed in the project brief.

## 2. Team members and responsibilities

The responsibilities below are a proposed division of work. Each member
should implement their module, test it independently, and help with
integration and documentation.

  --------------------------------------------------------------------------------------------
  Team member                                  Assigned module         Main responsibilities
  -------------------------------------------- ----------------------- -----------------------
  **1. Ani Rijo S J**                          Project integration,    Maintain shared headers
                                               data structures, and    and structures; define
                                               file management         `Question`, `Student`,
                                                                       and `ExamResult`;
                                                                       coordinate module
                                                                       integration; implement
                                                                       or review file storage
                                                                       for questions,
                                                                       responses, and results;
                                                                       maintain the README and
                                                                       GitHub project.

  **2. Varshan Praakash**                      Question bank and       Build the administrator
                                               administrator module    menu; add and display
                                                                       questions; store
                                                                       question text, options,
                                                                       and correct answers in
                                                                       arrays; implement
                                                                       question input and
                                                                       validation.

  **3. Dharani Dharan**                        Student examination     Build the student flow;
                                               module                  collect student
                                                                       details; display
                                                                       questions; accept and
                                                                       store student answers;
                                                                       manage the examination
                                                                       attempt flow.

  **4.                                         Evaluation and result   Implement answer
  \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_**   module                  checking, score
                                                                       calculation, result
                                                                       display, and
                                                                       result-report
                                                                       generation; test
                                                                       correct, incorrect, and
                                                                       unanswered response
                                                                       cases.
  --------------------------------------------------------------------------------------------

**Note:** The fourth member's name is intentionally left blank. Update
this row when the member is confirmed. The team can adjust
responsibilities together if workload changes.

## 3. Module breakdown

The project can be organized into the following modules. The exact file
names can be adjusted during implementation, but keep the interfaces
consistent.

  -----------------------------------------------------------------------
  Module / suggested      Purpose                 Main functions /
  files                                           contents
  ----------------------- ----------------------- -----------------------
  **Shared data           Common structures and   `Question`, `Student`,
  definitions**           constants used by all   `ExamResult`,
  `models.h`              modules.                answer-format `union`,
                                                  constants, and function
                                                  declarations.

  **Main menu** `main.c`  Starts the application  Main menu, menu
                          and directs users to    validation, calls to
                          administrator or        other modules.
                          student functions.      

  **Question bank**       Allows the              Question arrays,
  `question_bank.c`,      administrator to add    `addQuestion()`,
  `question_bank.h`       and display questions.  `displayQuestion()`,
                                                  question input and
                                                  validation.

  **Examination**         Runs the student        Student details,
  `exam.c`, `exam.h`      examination.            question navigation,
                                                  response arrays,
                                                  `displayQuestion()`,
                                                  answer collection.

  **Evaluation and        Checks responses and    `evaluateAnswer()`,
  results**               produces scores and     `calculateScore()`,
  `evaluation.c`,         reports.                `displayResult()`,
  `evaluation.h`                                  result summary.

  **File storage**        Saves and loads project File-pointer operations
  `storage.c`,            data.                   for question data,
  `storage.h`                                     student responses, and
                                                  examination results.
  -----------------------------------------------------------------------

### Suggested application flow

1.  The application displays the main menu.
2.  The administrator adds questions to the question bank.
3.  The student enters their details and starts the examination.
4.  The system displays each question and records the selected answer.
5.  The evaluation module compares responses with the correct answers.
6.  The score is calculated and the result is displayed.
7.  Questions and examination records are stored in files.

## 4. Mandatory C concepts

The implementation must visibly demonstrate each concept below. Add a
short code comment where each concept is used so it is easy to identify
during evaluation.

  -----------------------------------------------------------------------
  C concept                           Planned use in this project
  ----------------------------------- -----------------------------------
  **Arrays**                          Store question text, options,
                                      correct answers, student responses,
                                      and scores.

  **Functions**                       Implement `displayQuestion()`,
                                      `evaluateAnswer()`,
                                      `calculateScore()`, and
                                      `displayResult()`.

  **Pointers**                        Pass question and answer arrays to
                                      evaluation functions; use pointers
                                      for shared data and file operations
                                      where appropriate.

  **Structures**                      Define `Question`, `Student`, and
                                      `ExamResult` structures.

  **Union**                           Store alternative answer formats,
                                      such as multiple-choice data or
                                      true/false data, in a shared answer
                                      representation.

  **File pointers**                   Use `FILE *` and file operations to
                                      store and retrieve questions,
                                      student responses, and examination
                                      results.

  **Storage classes**                 Demonstrate `static` for the
                                      examination attempt count,
                                      `register` for a suitable iteration
                                      variable, `auto` for a temporary
                                      score variable, and `extern` for a
                                      shared examination setting.
  -----------------------------------------------------------------------

## 5. Suggested folder structure

``` text
online-examination-quiz-system/
│
├── README.md
├── .gitignore
├── include/
│   ├── models.h
│   ├── question_bank.h
│   ├── exam.h
│   ├── evaluation.h
│   └── storage.h
│
├── src/
│   ├── main.c
│   ├── question_bank.c
│   ├── exam.c
│   ├── evaluation.c
│   └── storage.c
│
├── data/
│   ├── questions.txt
│   ├── responses.txt
│   └── results.txt
│
└── docs/
    └── screenshots/
```

The `data/` files may be created by the program when it runs. Do not
commit real student personal information or private examination data. If
sample data is needed, use fictional records.

## 6. Function interface plan

Agree on function signatures before everyone starts coding. This reduces
merge conflicts and integration problems.

Example starting point (the team may refine parameter types after
agreeing on the structures):

``` c
void displayQuestion(const Question *question);
int evaluateAnswer(const Question *question, const Student *student);
int calculateScore(const Question questions[], const Student *student, int count);
void displayResult(const ExamResult *result);
```

The team should also agree on how answers are represented, how many
options a question can have, and how unanswered questions are stored.

## 7. Build and run

A compiler such as GCC can be used. Once all source files are
implemented, compile them together. For example:

``` bash
gcc src/main.c src/question_bank.c src/exam.c src/evaluation.c src/storage.c -Iinclude -o quiz
```

Run on Linux or macOS:

``` bash
./quiz
```

Run on Windows Command Prompt:

``` bat
quiz.exe
```

The build command assumes the source files and function definitions
match the suggested structure. Update it if the team changes file names.

## 8. GitHub collaboration workflow

1.  Clone the repository to your computer.
2.  Create a separate branch for your module, for example
    `feature/question-bank`.
3.  Make changes only to the files assigned to you.
4.  Compile and test your module before pushing.
5.  Commit with a clear message, such as
    `Add question input and display`.
6.  Push your branch and open a Pull Request.
7.  Ask another team member to review the changes.
8.  Merge into `main` only after the code builds and the team agrees.

Avoid having multiple members edit the same source file at the same
time. Coordinate shared header changes before making them.

## 9. Testing checklist

-   [ ] Administrator can add a question and its options.
-   [ ] Questions can be displayed correctly.
-   [ ] Student details and answers are recorded.
-   [ ] Correct answers receive marks.
-   [ ] Incorrect answers are evaluated correctly.
-   [ ] Unanswered questions are handled safely.
-   [ ] The final score is calculated correctly.
-   [ ] Results are displayed and saved.
-   [ ] Saved questions and results can be read back.
-   [ ] Invalid menu choices and invalid answer inputs are handled.
-   [ ] All mandatory C concepts are demonstrated in the source code.

## 10. Contribution record

Update this section as work is completed.

  Member                                     Contribution / files   Status
  ------------------------------------------ ---------------------- -------------
  Ani Rijo S J                               To be updated          Not started
  Varshan Praakash                           To be updated          Not started
  Dharani Dharan                             To be updated          Not started
  \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_   To be updated          Not started

## 11. License

Add a license only if your team or instructor requires one. Otherwise,
leave this section unchanged until the team decides.
