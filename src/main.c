/* ============================================================================
 * Module Owner : Member 1 - Ani Rijo S J (Main Menu & System Integration)
 * File         : src/main.c
 * Description  : Application entry point, shared extern definitions, and
 *                main navigation menu linking all modules.
 * ============================================================================ */

#include <stdio.h>

#include "evaluation.h"
#include "exam.h"
#include "models.h"
#include "question_bank.h"
#include "storage.h"

/* [Concept: Storage class - extern]
 * Definitions of shared examination settings declared in include/models.h. */
int g_passingPercentage = 50;
int g_marksPerQuestion = 1;

int main(void) {
    /* [Concept: Arrays] Holds all loaded quiz/exam questions in memory. */
    Question questions[MAX_QUESTIONS];
    int questionCount = 0;
    int choice;

    ensureDataFilesExist();
    questionCount = loadQuestions(questions, MAX_QUESTIONS);

    printf("=============================================================\n");
    printf("     ONLINE EXAMINATION AND QUIZ MANAGEMENT SYSTEM (C)\n");
    printf("=============================================================\n");
    printf("Loaded %d question(s) from %s.\n", questionCount, QUESTIONS_FILE);

    do {
        printf("\n=============================================\n");
        printf("                 MAIN MENU\n");
        printf("=============================================\n");
        printf("  1. Administrator Menu (Manage Questions)\n");
        printf("  2. Student Examination (Take Exam)\n");
        printf("  3. View Saved Examination Results\n");
        printf("  4. View Session Attempt Count\n");
        printf("  0. Exit\n");
        printf("---------------------------------------------\n");

        choice = readIntInRange("Enter your choice (0-4): ", 0, 4);

        switch (choice) {
            case 1:
                runAdminMenu(questions, &questionCount);
                break;
            case 2:
                startStudentExam(questions, questionCount);
                break;
            case 3:
                viewSavedResultsMenu();
                break;
            case 4:
                printf("\nTotal examination attempts in this session: %d\n",
                       getExamAttemptCount());
                break;
            case 0:
                printf("\nThank you for using the Online Examination and Quiz Management System. Goodbye!\n");
                break;
            default:
                break;
        }
    } while (choice != 0);

    return 0;
}
