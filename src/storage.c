/* ============================================================================
 * Module Owner : Member 1 - Ani Rijo S J (File Storage & Input Helpers)
 * File         : src/storage.c
 * Description  : Implements FILE * persistence for questions, responses,
 *                and results, plus shared console input helpers.
 * ============================================================================ */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define MAKE_DIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MAKE_DIR(path) mkdir(path, 0755)
#endif

#include "storage.h"

/* Splits a mutable line by '|' into at most maxFields pointers. */
static int splitPipeFields(char *line, char *fields[], int maxFields) {
    int count = 0;
    char *cursor = line;

    if (line == NULL || fields == NULL || maxFields <= 0) {
        return 0;
    }

    fields[count++] = cursor;
    while (*cursor != '\0' && count < maxFields) {
        if (*cursor == '|') {
            *cursor = '\0';
            fields[count++] = cursor + 1;
        }
        cursor++;
    }
    return count;
}

/* Seeds default sample C-programming questions if questions.txt does not exist yet. */
static void seedDefaultQuestions(void) {
    Question samples[5];
    memset(samples, 0, sizeof(samples));

    samples[0].id = 1;
    samples[0].type = QTYPE_MCQ;
    snprintf(samples[0].text, MAX_TEXT_LEN,
             "Which keyword is used in C to define a constant variable that cannot be modified?");
    snprintf(samples[0].answerData.mcq.options[0], MAX_OPT_LEN, "static");
    snprintf(samples[0].answerData.mcq.options[1], MAX_OPT_LEN, "const");
    snprintf(samples[0].answerData.mcq.options[2], MAX_OPT_LEN, "volatile");
    snprintf(samples[0].answerData.mcq.options[3], MAX_OPT_LEN, "extern");
    samples[0].answerData.mcq.correctOption = 'B';
    samples[0].marks = 1;

    samples[1].id = 2;
    samples[1].type = QTYPE_MCQ;
    snprintf(samples[1].text, MAX_TEXT_LEN,
             "Which standard library header defines the FILE type and fopen()?");
    snprintf(samples[1].answerData.mcq.options[0], MAX_OPT_LEN, "<stdlib.h>");
    snprintf(samples[1].answerData.mcq.options[1], MAX_OPT_LEN, "<string.h>");
    snprintf(samples[1].answerData.mcq.options[2], MAX_OPT_LEN, "<stdio.h>");
    snprintf(samples[1].answerData.mcq.options[3], MAX_OPT_LEN, "<ctype.h>");
    samples[1].answerData.mcq.correctOption = 'C';
    samples[1].marks = 1;

    samples[2].id = 3;
    samples[2].type = QTYPE_TRUE_FALSE;
    snprintf(samples[2].text, MAX_TEXT_LEN,
             "In C, all members of a union share the same starting memory address.");
    snprintf(samples[2].answerData.tf.hint, MAX_OPT_LEN, "Memory layout of union");
    samples[2].answerData.tf.correctTF = 'T';
    samples[2].marks = 1;

    samples[3].id = 4;
    samples[3].type = QTYPE_MCQ;
    snprintf(samples[3].text, MAX_TEXT_LEN,
             "Which storage class preserves a local variable's value across function calls?");
    snprintf(samples[3].answerData.mcq.options[0], MAX_OPT_LEN, "auto");
    snprintf(samples[3].answerData.mcq.options[1], MAX_OPT_LEN, "register");
    snprintf(samples[3].answerData.mcq.options[2], MAX_OPT_LEN, "static");
    snprintf(samples[3].answerData.mcq.options[3], MAX_OPT_LEN, "typedef");
    samples[3].answerData.mcq.correctOption = 'C';
    samples[3].marks = 1;

    samples[4].id = 5;
    samples[4].type = QTYPE_TRUE_FALSE;
    snprintf(samples[4].text, MAX_TEXT_LEN,
             "Array indices in C start at 1 for character strings.");
    snprintf(samples[4].answerData.tf.hint, MAX_OPT_LEN, "Zero-based indexing");
    samples[4].answerData.tf.correctTF = 'F';
    samples[4].marks = 1;

    saveQuestions(samples, 5);
}

static void createEmptyFileIfMissing(const char *path) {
    /* [Concept: File pointers] Check existence using FILE * before creating. */
    FILE *fp = fopen(path, "r");
    if (fp != NULL) {
        fclose(fp);
        return;
    }
    fp = fopen(path, "w");
    if (fp != NULL) {
        fclose(fp);
    }
}

void ensureDataFilesExist(void) {
    FILE *fp = NULL;

    MAKE_DIR(DATA_DIR);

    /* Seed sample questions only on first run when questions.txt does not exist. */
    fp = fopen(QUESTIONS_FILE, "r");
    if (fp == NULL) {
        seedDefaultQuestions();
    } else {
        fclose(fp);
    }

    createEmptyFileIfMissing(RESPONSES_FILE);
    createEmptyFileIfMissing(RESULTS_FILE);
}

int saveQuestions(const Question questions[], int count) {
    /* [Concept: File pointers] Open questions file for writing via FILE *. */
    FILE *fp = fopen(QUESTIONS_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("Error: Unable to open %s for writing.\n", QUESTIONS_FILE);
        return 0;
    }

    for (i = 0; i < count; i++) {
        const Question *q = &questions[i];
        if (q->type == QTYPE_MCQ) {
            fprintf(fp, "%d|%d|%d|%c|%s|%s|%s|%s|%s\n",
                    q->id,
                    (int)q->type,
                    q->marks,
                    q->answerData.mcq.correctOption,
                    q->text,
                    q->answerData.mcq.options[0],
                    q->answerData.mcq.options[1],
                    q->answerData.mcq.options[2],
                    q->answerData.mcq.options[3]);
        } else {
            fprintf(fp, "%d|%d|%d|%c|%s|%s|||\n",
                    q->id,
                    (int)q->type,
                    q->marks,
                    q->answerData.tf.correctTF,
                    q->text,
                    q->answerData.tf.hint);
        }
    }

    fclose(fp);
    return 1;
}

int loadQuestions(Question questions[], int maxCount) {
    /* [Concept: File pointers] Read stored questions line-by-line via FILE *. */
    FILE *fp = fopen(QUESTIONS_FILE, "r");
    char line[1024];
    int count = 0;

    if (fp == NULL) {
        return 0;
    }

    while (count < maxCount && fgets(line, sizeof(line), fp) != NULL) {
        char *fields[9];
        int numFields;
        size_t len = strlen(line);
        Question q;

        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0) {
            continue;
        }

        numFields = splitPipeFields(line, fields, 9);
        if (numFields < 6) {
            continue;
        }

        memset(&q, 0, sizeof(q));
        q.id = atoi(fields[0]);
        q.type = (atoi(fields[1]) == QTYPE_TRUE_FALSE) ? QTYPE_TRUE_FALSE : QTYPE_MCQ;
        q.marks = atoi(fields[2]);
        if (q.marks <= 0) {
            q.marks = g_marksPerQuestion;
        }
        snprintf(q.text, MAX_TEXT_LEN, "%s", fields[4]);

        if (q.type == QTYPE_MCQ && numFields >= 9) {
            int optIdx;
            q.answerData.mcq.correctOption = (char)toupper((unsigned char)fields[3][0]);
            for (optIdx = 0; optIdx < MAX_OPTIONS; optIdx++) {
                snprintf(q.answerData.mcq.options[optIdx], MAX_OPT_LEN, "%s", fields[5 + optIdx]);
            }
        } else {
            q.answerData.tf.correctTF = (char)toupper((unsigned char)fields[3][0]);
            snprintf(q.answerData.tf.hint, MAX_OPT_LEN, "%s", fields[5]);
        }

        questions[count++] = q;
    }

    fclose(fp);
    return count;
}

int saveStudentResponses(const Student *student) {
    /* [Concept: File pointers] Append student response log using FILE *. */
    FILE *fp = fopen(RESPONSES_FILE, "a");
    int i;

    if (fp == NULL || student == NULL) {
        return 0;
    }

    fprintf(fp, "%s|%s|%d|", student->studentId, student->name, student->questionCount);
    for (i = 0; i < student->questionCount; i++) {
        fprintf(fp, "%d:%c%s",
                student->questionIds[i],
                student->responses[i],
                (i + 1 < student->questionCount) ? "," : "");
    }
    fprintf(fp, "\n");

    fclose(fp);
    return 1;
}

int saveExamResult(const ExamResult *result) {
    /* [Concept: File pointers] Append evaluated exam result using FILE *. */
    FILE *fp = fopen(RESULTS_FILE, "a");

    if (fp == NULL || result == NULL) {
        return 0;
    }

    fprintf(fp, "%s|%s|%d|%d|%d|%d|%d|%d|%d|%.2f|%d\n",
            result->studentId,
            result->studentName,
            result->totalQuestions,
            result->attemptedCount,
            result->correctCount,
            result->incorrectCount,
            result->unansweredCount,
            result->score,
            result->maxScore,
            result->percentage,
            result->passed);

    fclose(fp);
    return 1;
}

int loadExamResults(ExamResult results[], int maxCount) {
    /* [Concept: File pointers] Read saved examination results via FILE *. */
    FILE *fp = fopen(RESULTS_FILE, "r");
    char line[512];
    int count = 0;

    if (fp == NULL) {
        return 0;
    }

    while (count < maxCount && fgets(line, sizeof(line), fp) != NULL) {
        char *fields[11];
        size_t len = strlen(line);
        ExamResult res;

        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0) {
            continue;
        }

        if (splitPipeFields(line, fields, 11) < 11) {
            continue;
        }

        memset(&res, 0, sizeof(res));
        snprintf(res.studentId, MAX_ID_LEN, "%s", fields[0]);
        snprintf(res.studentName, MAX_NAME_LEN, "%s", fields[1]);
        res.totalQuestions = atoi(fields[2]);
        res.attemptedCount = atoi(fields[3]);
        res.correctCount = atoi(fields[4]);
        res.incorrectCount = atoi(fields[5]);
        res.unansweredCount = atoi(fields[6]);
        res.score = atoi(fields[7]);
        res.maxScore = atoi(fields[8]);
        res.percentage = atof(fields[9]);
        res.passed = atoi(fields[10]);

        results[count++] = res;
    }

    fclose(fp);
    return count;
}

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void readLineTrimmed(char *buffer, int size) {
    size_t len;
    size_t start = 0;

    if (buffer == NULL || size <= 0) {
        return;
    }

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    len = strlen(buffer);
    while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r' ||
                       isspace((unsigned char)buffer[len - 1]))) {
        buffer[--len] = '\0';
    }

    while (buffer[start] != '\0' && isspace((unsigned char)buffer[start])) {
        start++;
    }

    if (start > 0) {
        memmove(buffer, buffer + start, strlen(buffer + start) + 1);
    }
}

int readIntInRange(const char *prompt, int minVal, int maxVal) {
    char line[64];

    while (1) {
        char *endPtr = NULL;
        long val;

        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return minVal;
        }

        /* Strip trailing newline/spaces */
        size_t len = strlen(line);
        while (len > 0 && isspace((unsigned char)line[len - 1])) {
            line[--len] = '\0';
        }

        if (len == 0) {
            printf("Invalid input. Please enter a number between %d and %d.\n", minVal, maxVal);
            continue;
        }

        val = strtol(line, &endPtr, 10);
        if (*endPtr != '\0' || val < minVal || val > maxVal) {
            printf("Invalid choice. Please enter a number between %d and %d.\n", minVal, maxVal);
            continue;
        }

        return (int)val;
    }
}

void sanitizeDelimiter(char *text) {
    if (text == NULL) {
        return;
    }
    while (*text != '\0') {
        if (*text == '|') {
            *text = '/';
        }
        text++;
    }
}
