/* ============================================================================
 * Module Owner : Member 3 - Dharani Dharan (Student Examination Module)
 * File         : src/exam.c
 * Description  : Collects student details, conducts the examination, captures
 *                responses, and triggers evaluation & storage.
 * ============================================================================ */

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "evaluation.h"
#include "exam.h"
#include "question_bank.h"
#include "storage.h"

/* [Concept: Storage class - static]
 * Tracks total examination attempts across the current program run. */
static int s_attemptCount = 0;

int getExamAttemptCount(void) {
    return s_attemptCount;
}

void collectStudentDetails(Student *student) {
    if (student == NULL) {
        return;
    }

    memset(student, 0, sizeof(*student));

    printf("\n--- Student Registration ---\n");
    while (1) {
        printf("Enter Student ID (e.g., CS101): ");
        readLineTrimmed(student->studentId, MAX_ID_LEN);
        if (strlen(student->studentId) > 0) {
            sanitizeDelimiter(student->studentId);
            break;
        }
        printf("Student ID cannot be empty.\n");
    }

    while (1) {
        printf("Enter Student Full Name: ");
        readLineTrimmed(student->name, MAX_NAME_LEN);
        if (strlen(student->name) > 0) {
            sanitizeDelimiter(student->name);
            break;
        }
        printf("Student name cannot be empty.\n");
    }
}

static char readStudentAnswerForQuestion(const Question *question) {
    char input[32];

    while (1) {
        char ch;

        if (question->type == QTYPE_MCQ) {
            printf("Your answer (A/B/C/D, or '-' / Enter to skip): ");
        } else {
            printf("Your answer (T/F, or '-' / Enter to skip): ");
        }

        readLineTrimmed(input, sizeof(input));
        if (strlen(input) == 0 || strcmp(input, "-") == 0 ||
            (strlen(input) == 1 && toupper((unsigned char)input[0]) == 'S')) {
            return '-';
        }

        if (strlen(input) == 1) {
            ch = (char)toupper((unsigned char)input[0]);
            if (question->type == QTYPE_MCQ && ch >= 'A' && ch <= 'D') {
                return ch;
            }
            if (question->type == QTYPE_TRUE_FALSE && (ch == 'T' || ch == 'F')) {
                return ch;
            }
        }

        printf("Invalid answer. Please enter a valid option or '-' to skip.\n");
    }
}

void conductExamination(const Question questions[], int questionCount, Student *student) {
    int i;

    if (questions == NULL || student == NULL || questionCount <= 0) {
        return;
    }

    student->questionCount = questionCount;

    printf("\n=============================================\n");
    printf("        EXAMINATION IN PROGRESS\n");
    printf("  Student: %s (%s) | Questions: %d\n",
           student->name, student->studentId, questionCount);
    printf("=============================================\n");

    for (i = 0; i < questionCount; i++) {
        printf("\nQuestion %d of %d", i + 1, questionCount);
        displayQuestion(&questions[i]);

        /* [Concept: Arrays & Pointers] Record question ID and student response. */
        student->questionIds[i] = questions[i].id;
        student->responses[i] = readStudentAnswerForQuestion(&questions[i]);
    }
}

void startStudentExam(const Question questions[], int questionCount) {
    Student student;
    ExamResult result;

    if (questionCount <= 0) {
        printf("\nNo questions are currently available in the question bank.\n");
        printf("Please ask an administrator to add questions first.\n");
        return;
    }

    s_attemptCount++;
    printf("\nStarting Examination Attempt #%d (Pass mark: %d%%)\n",
           s_attemptCount, g_passingPercentage);

    collectStudentDetails(&student);
    conductExamination(questions, questionCount, &student);

    if (saveStudentResponses(&student)) {
        printf("\nResponses saved to %s.\n", RESPONSES_FILE);
    }

    result = buildExamResult(questions, &student, questionCount);
    displayResult(&result);

    if (saveExamResult(&result)) {
        printf("Result saved to %s.\n", RESULTS_FILE);
    } else {
        printf("Warning: Unable to save result to %s.\n", RESULTS_FILE);
    }
}
