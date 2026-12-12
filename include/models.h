#ifndef MODELS_H
#define MODELS_H

/* ============================================================================
 * Module Owner : Member 1 - Ani Rijo S J (Data Structures & Integration)
 * Description  : Shared constants, structures, unions, and extern config.
 * ============================================================================ */

#define MAX_QUESTIONS 100
#define MAX_TEXT_LEN 256
#define MAX_OPT_LEN 128
#define MAX_OPTIONS 4
#define MAX_NAME_LEN 64
#define MAX_ID_LEN 32
#define MAX_RESULTS 200

#define DATA_DIR "data"
#define QUESTIONS_FILE "data/questions.txt"
#define RESPONSES_FILE "data/responses.txt"
#define RESULTS_FILE "data/results.txt"

/* [Concept: Storage class - extern]
 * Shared examination settings defined in src/main.c and accessible across modules. */
extern int g_passingPercentage;
extern int g_marksPerQuestion;

typedef enum {
    QTYPE_MCQ = 1,
    QTYPE_TRUE_FALSE = 2
} QuestionType;

/* [Concept: Union]
 * Stores alternative answer formats (Multiple-Choice vs True/False)
 * in a shared memory representation. */
typedef union {
    struct {
        /* [Concept: Arrays] Stores the four option strings for MCQ questions. */
        char options[MAX_OPTIONS][MAX_OPT_LEN];
        char correctOption; /* 'A', 'B', 'C', or 'D' */
    } mcq;
    struct {
        char hint[MAX_OPT_LEN];
        char correctTF; /* 'T' or 'F' */
    } tf;
} AnswerFormat;

/* [Concept: Structures]
 * Represents a single quiz or examination question. */
typedef struct {
    int id;
    QuestionType type;
    char text[MAX_TEXT_LEN]; /* [Concept: Arrays] */
    AnswerFormat answerData;
    int marks;
} Question;

/* [Concept: Structures]
 * Represents a student and their recorded answers for an examination attempt. */
typedef struct {
    char studentId[MAX_ID_LEN];
    char name[MAX_NAME_LEN];
    int questionIds[MAX_QUESTIONS]; /* [Concept: Arrays] */
    char responses[MAX_QUESTIONS];  /* [Concept: Arrays] 'A'-'D', 'T'/'F', or '-' */
    int questionCount;
} Student;

/* [Concept: Structures]
 * Represents the evaluated score and summary report for one student attempt. */
typedef struct {
    char studentId[MAX_ID_LEN];
    char studentName[MAX_NAME_LEN];
    int totalQuestions;
    int attemptedCount;
    int correctCount;
    int incorrectCount;
    int unansweredCount;
    int score;
    int maxScore;
    double percentage;
    int passed; /* 1 = PASS, 0 = FAIL */
} ExamResult;

#endif /* MODELS_H */
