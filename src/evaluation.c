/* ============================================================================
 * Module Owner : Member 4 - Pavan Sundhar (Evaluation and Result Module)
 * File         : src/evaluation.c
 * Description  : Answer evaluation, score calculation, result generation, and
 *                scorecard / report display.
 * ============================================================================ */

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "evaluation.h"
#include "storage.h"

/* [Concept: Functions & Pointers]
 * Evaluates a student's response to the given question.
 * Returns: 1 = correct, 0 = incorrect, -1 = unanswered / not found. */
int evaluateAnswer(const Question *question, const Student *student) {
    /* [Concept: Storage class - register] Loop index kept in register hint. */
    register int i;
    char recorded = '-';

    if (question == NULL || student == NULL) {
        return -1;
    }

    for (i = 0; i < student->questionCount; i++) {
        if (student->questionIds[i] == question->id) {
            recorded = (char)toupper((unsigned char)student->responses[i]);
            break;
        }
    }

    if (recorded == '-' || recorded == '\0') {
        return -1;
    }

    if (question->type == QTYPE_MCQ) {
        return (recorded == (char)toupper((unsigned char)question->answerData.mcq.correctOption))
                   ? 1
                   : 0;
    }

    return (recorded == (char)toupper((unsigned char)question->answerData.tf.correctTF))
               ? 1
               : 0;
}

/* [Concept: Functions, Arrays, Pointers]
 * Calculates the total marks obtained by the student across `count` questions. */
int calculateScore(const Question questions[], const Student *student, int count) {
    /* [Concept: Storage class - auto] Automatic local accumulator for score. */
    auto int tempScore = 0;
    /* [Concept: Storage class - register] Fast loop counter for evaluation. */
    register int i;
    /* [Concept: Pointers] Traverse the questions array via pointer arithmetic. */
    const Question *qPtr = questions;

    if (questions == NULL || student == NULL || count <= 0) {
        return 0;
    }

    for (i = 0; i < count; i++, qPtr++) {
        if (evaluateAnswer(qPtr, student) == 1) {
            int qMarks = (qPtr->marks > 0) ? qPtr->marks : g_marksPerQuestion;
            tempScore += qMarks;
        }
    }

    return tempScore;
}

ExamResult buildExamResult(const Question questions[], const Student *student, int count) {
    ExamResult result;
    register int i;

    memset(&result, 0, sizeof(result));
    if (student != NULL) {
        snprintf(result.studentId, MAX_ID_LEN, "%s", student->studentId);
        snprintf(result.studentName, MAX_NAME_LEN, "%s", student->name);
    }

    result.totalQuestions = count;
    result.score = calculateScore(questions, student, count);

    for (i = 0; i < count; i++) {
        int qMarks = (questions[i].marks > 0) ? questions[i].marks : g_marksPerQuestion;
        int status = evaluateAnswer(&questions[i], student);

        result.maxScore += qMarks;
        if (status == 1) {
            result.correctCount++;
            result.attemptedCount++;
        } else if (status == 0) {
            result.incorrectCount++;
            result.attemptedCount++;
        } else {
            result.unansweredCount++;
        }
    }

    if (result.maxScore > 0) {
        result.percentage = ((double)result.score / (double)result.maxScore) * 100.0;
    } else {
        result.percentage = 0.0;
    }

    /* [Concept: Storage class - extern] Compare against shared g_passingPercentage. */
    result.passed = (result.percentage >= (double)g_passingPercentage) ? 1 : 0;

    return result;
}

void displayResult(const ExamResult *result) {
    if (result == NULL) {
        return;
    }

    printf("\n=============================================\n");
    printf("            EXAMINATION RESULT\n");
    printf("=============================================\n");
    printf("  Student ID       : %s\n", result->studentId);
    printf("  Student Name     : %s\n", result->studentName);
    printf("  Total Questions  : %d\n", result->totalQuestions);
    printf("  Attempted        : %d\n", result->attemptedCount);
    printf("  Correct          : %d\n", result->correctCount);
    printf("  Incorrect        : %d\n", result->incorrectCount);
    printf("  Unanswered       : %d\n", result->unansweredCount);
    printf("  Score            : %d / %d\n", result->score, result->maxScore);
    printf("  Percentage       : %.2f%%\n", result->percentage);
    printf("  Passing Threshold: %d%%\n", g_passingPercentage);
    printf("  Status           : %s\n", result->passed ? "PASS" : "FAIL");
    printf("=============================================\n");
}

void viewSavedResultsMenu(void) {
    ExamResult results[MAX_RESULTS];
    int count = loadExamResults(results, MAX_RESULTS);
    int i;

    printf("\n================ SAVED EXAMINATION RESULTS (%d) ================\n", count);
    if (count == 0) {
        printf("No saved results found yet.\n");
        return;
    }

    printf("%-12s %-20s %-10s %-10s %-8s\n",
           "Student ID", "Name", "Score", "Percent", "Status");
    printf("------------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-12s %-20s %3d/%-6d %6.2f%%   %-8s\n",
               results[i].studentId,
               results[i].studentName,
               results[i].score,
               results[i].maxScore,
               results[i].percentage,
               results[i].passed ? "PASS" : "FAIL");
    }
}
