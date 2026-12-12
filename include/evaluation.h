#ifndef EVALUATION_H
#define EVALUATION_H

#include "models.h"

/* ============================================================================
 * Module Owner : Member 4 - Pavan Sundhar (Evaluation and Result Module)
 * Description  : Answer checking, score calculation, and result reporting.
 * ============================================================================ */

/* Evaluates a student's response to a single question.
 * Returns: 1 = correct, 0 = incorrect, -1 = unanswered or not attempted. */
int evaluateAnswer(const Question *question, const Student *student);

/* Calculates total marks scored by the student across all questions. */
int calculateScore(const Question questions[], const Student *student, int count);

/* Builds a complete ExamResult summary for a student's attempt. */
ExamResult buildExamResult(const Question questions[], const Student *student, int count);

/* Displays a formatted examination result report to the console. */
void displayResult(const ExamResult *result);

/* Loads and displays all previously saved examination results. */
void viewSavedResultsMenu(void);

#endif /* EVALUATION_H */
