#ifndef QUESTION_BANK_H
#define QUESTION_BANK_H

#include "models.h"

/* ============================================================================
 * Module Owner : Member 2 - Varshan Praakash (Question Bank & Admin Module)
 * Description  : Administrator menu, question creation, validation, and display.
 * ============================================================================ */

/* Displays the administrator menu and handles admin operations. */
void runAdminMenu(Question questions[], int *questionCount);

/* Prompts admin to add a new MCQ or True/False question. Returns 1 on success, 0 on failure. */
int addQuestion(Question questions[], int *questionCount);

/* Displays a single question and its available options using a pointer. */
void displayQuestion(const Question *question);

/* Displays all questions currently in the question bank. */
void displayAllQuestions(const Question questions[], int questionCount);

/* Deletes a question by its ID. Returns 1 if deleted, 0 if not found. */
int deleteQuestionById(Question questions[], int *questionCount, int id);

/* Allows the administrator to configure shared passing percentage and default marks. */
void adminConfigureExamSettings(void);

#endif /* QUESTION_BANK_H */
