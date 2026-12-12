# Online Examination and Quiz Management System

A modular **C project** providing a command-line quiz and examination
management system. Administrators can add, view, and delete questions as
well as configure exam settings; students can register and attend
examinations (supporting both Multiple-Choice and True/False questions);
answers are evaluated automatically; scores and percentages are calculated;
and questions, responses, and results are persisted using text files.

> **Project status:** Implemented (ready for module PRs & final review)  
> **Repository:** <https://github.com/anirijosj7-11/Online-Exam-and-Quiz-Management-system>  
> **Language:** C (`-std=c11`)  
> **Course requirement:** Demonstrate arrays, functions, pointers,
> structures, unions, file pointers, and storage classes.

---

## 1. Project objectives

- Allow an administrator to add, view, and delete quiz questions (`MCQ` and `True/False`) and configure passing percentage / default marks.
- Display questions and answer options clearly to students.
- Accept student responses (including safe skipping for unanswered questions) and evaluate them automatically.
- Calculate and display detailed student scores, breakdowns, and `PASS`/`FAIL` status.
- Persist questions, student responses, and examination results using `FILE *` operations.
- Clearly demonstrate every mandatory C concept listed in the project brief.

---

## 2. Team members and responsibilities

Each module lives in its own header and source file so team members can
commit and open Pull Requests independently without merge conflicts.

| Team member | Assigned module | Main responsibilities & owned files |
| :--- | :--- | :--- |
| **1. Ani Rijo S J** (`@anirijosj7-11`) | Project integration, data structures, and file management | Shared headers & data structures (`Question`, `Student`, `ExamResult`, `AnswerFormat` union); `main.c` entry menu & `extern` config; `FILE *` storage for questions, responses, and results; `build.bat`, `README.md`, and `.gitignore`.<br>**Files:** `include/models.h`, `include/storage.h`, `src/main.c`, `src/storage.c`, `build.bat` |
| **2. Varshan Praakash** (`@Varshan17k`) | Question bank and administrator module | Administrator menu; add, view, and delete questions; store question text, options, and answers in arrays; configure shared exam settings; input validation.<br>**Files:** `include/question_bank.h`, `src/question_bank.c` |
| **3. Dharani Dharan** (`@dharani-0228`) | Student examination module | Student registration (`studentId`, `name`); question presentation flow; response capture with safe skip (`-`); `static` session attempt counter; trigger evaluation and persistence.<br>**Files:** `include/exam.h`, `src/exam.c` |
| **4. \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_** | Evaluation and result module | Answer checking (`evaluateAnswer`), score calculation (`calculateScore`), `ExamResult` builder, formatted scorecard display (`displayResult`), and saved-results table viewer.<br>**Files:** `include/evaluation.h`, `src/evaluation.c` |

> **Note:** The fourth member's name is intentionally left blank until confirmed. Update Section 2 and Section 10 once finalized.

---

## 3. Module breakdown

| Module & files | Purpose | Key functions & contents |
| :--- | :--- | :--- |
| **Shared data definitions**<br>`include/models.h` | Common structures, union, constants, and `extern` declarations used across all modules. | `Question`, `Student`, `ExamResult`, `QuestionType`, `AnswerFormat` (`union`), `g_passingPercentage`, `g_marksPerQuestion` |
| **Main menu & integration**<br>`src/main.c` | Defines shared `extern` settings, initializes data files, loads questions, and routes menu actions. | `main()`, `g_passingPercentage` (`50`), `g_marksPerQuestion` (`1`) |
| **Question bank (Admin)**<br>`include/question_bank.h`<br>`src/question_bank.c` | Allows the administrator to manage questions and exam settings. | `runAdminMenu()`, `addQuestion()`, `displayQuestion()`, `displayAllQuestions()`, `deleteQuestionById()`, `adminConfigureExamSettings()` |
| **Examination (Student)**<br>`include/exam.h`<br>`src/exam.c` | Conducts the student exam and tracks session attempts. | `startStudentExam()`, `collectStudentDetails()`, `conductExamination()`, `getExamAttemptCount()` |
| **Evaluation & results**<br>`include/evaluation.h`<br>`src/evaluation.c` | Evaluates responses, computes scores, and displays individual or saved results. | `evaluateAnswer()`, `calculateScore()`, `buildExamResult()`, `displayResult()`, `viewSavedResultsMenu()` |
| **File storage & input helpers**<br>`include/storage.h`<br>`src/storage.c` | Handles `FILE *` persistence and safe console input parsing/sanitization. | `ensureDataFilesExist()`, `saveQuestions()`, `loadQuestions()`, `saveStudentResponses()`, `saveExamResult()`, `loadExamResults()`, `readLineTrimmed()`, `readIntInRange()` |

### Application flow

1. At startup, `main()` calls `ensureDataFilesExist()` (which creates `data/` and seeds 5 sample C questions if `data/questions.txt` does not exist yet) and loads questions into memory.
2. The main menu lets users choose **Administrator Menu**, **Student Examination**, **View Saved Examination Results**, **View Session Attempt Count**, or **Exit**.
3. In the **Administrator Menu**, an admin can add `MCQ` or `True/False` questions, list all questions, delete a question by ID, or update the passing percentage and default marks.
4. In **Student Examination**, the student enters their ID and name, answers (or skips with `-` / Enter) each question, and immediately receives an evaluated scorecard.
5. Responses are appended to `data/responses.txt` and evaluated results are appended to `data/results.txt`.

---

## 4. Mandatory C concepts demonstrated

Each mandatory C concept is implemented and marked with `[Concept: ...]` comments in the source code:

| C concept | Implementation in this project |
| :--- | :--- |
| **Arrays** | `Question questions[MAX_QUESTIONS]` in `src/main.c`; `char options[MAX_OPTIONS][MAX_OPT_LEN]`, `text[MAX_TEXT_LEN]`, `questionIds[MAX_QUESTIONS]`, and `responses[MAX_QUESTIONS]` in `include/models.h`. |
| **Functions** | Modular functions across all 4 modules, including `displayQuestion()`, `evaluateAnswer()`, `calculateScore()`, and `displayResult()`. |
| **Pointers** | Passing `Question *`, `Student *`, `ExamResult *`, and `int *questionCount`; pointer arithmetic (`const Question *qPtr = questions`) in `calculateScore()` in `src/evaluation.c`. |
| **Structures** | `Question`, `Student`, and `ExamResult` structs defined in `include/models.h`. |
| **Union** | `AnswerFormat` union in `include/models.h` sharing memory between Multiple-Choice (`mcq` options + `correctOption`) and True/False (`tf` hint + `correctTF`) representations. |
| **File pointers** | `FILE *` operations (`fopen`, `fgets`, `fprintf`, `fclose`) in `src/storage.c` for `data/questions.txt`, `data/responses.txt`, and `data/results.txt`. |
| **Storage classes** | `extern` (`g_passingPercentage`, `g_marksPerQuestion` in `include/models.h` & `src/main.c`); `static` (`s_attemptCount` in `src/exam.c` & internal helpers); `auto` (`auto int tempScore = 0;` in `src/evaluation.c`); `register` (`register int i;` loop counters in `src/evaluation.c`). |

---

## 5. Project folder structure

```text
online-examination-quiz-system/
│
├── README.md
├── .gitignore
├── build.bat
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
│   ├── .gitkeep
│   ├── questions.txt      (ignored by git; auto-created/seeded on first run)
│   ├── responses.txt      (ignored by git; auto-created on first run)
│   └── results.txt        (ignored by git; auto-created on first run)
│
└── docs/
    └── screenshots/
        └── .gitkeep
```

> **Privacy note:** `data/*.txt` and compiled binaries (`quiz.exe`) are ignored in `.gitignore` so student records and build artifacts are never accidentally committed.

---

## 6. Core function interfaces

Key shared interfaces defined in `include/`:

```c
void displayQuestion(const Question *question);
int evaluateAnswer(const Question *question, const Student *student);
int calculateScore(const Question questions[], const Student *student, int count);
void displayResult(const ExamResult *result);
```

- `evaluateAnswer()` returns `1` for correct, `0` for incorrect, and `-1` for unanswered (`'-'`).
- Both `MCQ` (`A`–`D`) and `True/False` (`T`/`F`) question types are supported uniformly via `QuestionType` and `AnswerFormat`.

---

## 7. Build and run

### Option A: Single-click build on Windows (`build.bat`)

Double-click `build.bat` in File Explorer to compile all modules into `quiz.exe` and launch the program interactively, or run from Command Prompt / PowerShell:

```bat
build.bat --build-only
quiz.exe
```

### Option B: Manual compilation with GCC

Compile all source files using C11 (`-std=c11` is required so the `auto` storage class compiles cleanly on modern GCC versions):

```bash
gcc -std=c11 -Wall -Wextra -Iinclude src/main.c src/question_bank.c src/exam.c src/evaluation.c src/storage.c -o quiz
```

Run on Linux or macOS:

```bash
./quiz
```

Run on Windows Command Prompt:

```bat
quiz.exe
```

---

## 8. GitHub collaboration workflow

1. Clone the repository:
   ```bash
   git clone https://github.com/anirijosj7-11/Online-Exam-and-Quiz-Management-system.git
   ```
2. Create a separate branch for your assigned module (for example, `feature/question-bank`, `feature/student-exam`, or `feature/evaluation`).
3. Modify or add only the files assigned to your module.
4. Compile and test your changes before pushing (`build.bat --build-only`).
5. Commit with a clear message, push your branch, and open a Pull Request into `main`.
6. Review and merge once all modules build cleanly together.

---

## 9. Testing checklist

- [x] Administrator can add a question and its options.
- [x] Questions can be displayed correctly.
- [x] Student details and answers are recorded.
- [x] Correct answers receive marks.
- [x] Incorrect answers are evaluated correctly.
- [x] Unanswered questions are handled safely (`-`).
- [x] The final score is calculated correctly.
- [x] Results are displayed and saved.
- [x] Saved questions and results can be read back.
- [ ] Invalid menu choices and invalid answer inputs are handled (implemented; run manual edge-case test after merging all PRs).
- [x] All mandatory C concepts are demonstrated in the source code.

---

## 10. Contribution record

| Member | Contribution / files | Status |
| :--- | :--- | :--- |
| Ani Rijo S J | `include/models.h`, `include/storage.h`, `src/main.c`, `src/storage.c`, `build.bat`, `README.md` | Pushed to `main` |
| Varshan Praakash | `include/question_bank.h`, `src/question_bank.c` | Pushed to `main` |
| Dharani Dharan | `include/exam.h`, `src/exam.c` | Implemented (pending branch/PR) |
| \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_ | `include/evaluation.h`, `src/evaluation.c` | Implemented (pending branch/PR) |

---

## 11. License

Add a license only if your team or instructor requires one. Otherwise,
leave this section unchanged until the team decides.
