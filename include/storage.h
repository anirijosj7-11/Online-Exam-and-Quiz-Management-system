#ifndef STORAGE_H
#define STORAGE_H

#include "models.h"

/* ============================================================================
 * Module Owner : Member 1 - Ani Rijo S J (File Storage & Input Helpers)
 * Description  : File-pointer persistence for questions, responses, and results.
 * ============================================================================ */

/* Ensures the data directory and storage files exist before read/write operations. */
void ensureDataFilesExist(void);

/* Saves all questions to QUESTIONS_FILE. Returns 1 on success, 0 on failure. */
int saveQuestions(const Question questions[], int count);

/* Loads questions from QUESTIONS_FILE into questions[]. Returns number loaded. */
int loadQuestions(Question questions[], int maxCount);

/* Appends a student's recorded responses to RESPONSES_FILE. Returns 1 on success. */
int saveStudentResponses(const Student *student);

/* Appends a student's evaluated ExamResult to RESULTS_FILE. Returns 1 on success. */
int saveExamResult(const ExamResult *result);

/* Loads saved ExamResult records from RESULTS_FILE. Returns number loaded. */
int loadExamResults(ExamResult results[], int maxCount);

/* Shared safe console input utilities used across modules. */
void clearInputBuffer(void);
void readLineTrimmed(char *buffer, int size);
int readIntInRange(const char *prompt, int minVal, int maxVal);
void sanitizeDelimiter(char *text);

#endif /* STORAGE_H */
