/* ============================================================================
 * Module Owner : Member 2 - Varshan Praakash (Question Bank & Admin Module)
 * File         : src/question_bank.c
 * Description  : Administrator menu, question input/validation, display, and
 *                deletion operations.
 * ============================================================================ */

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "question_bank.h"
#include "storage.h"

/* Reads a non-empty string and replaces the file delimiter '|' if present. */
static void readRequiredText(const char *prompt, char *dest, int maxLen) {
    while (1) {
        printf("%s", prompt);
        readLineTrimmed(dest, maxLen);
        if (strlen(dest) > 0) {
            sanitizeDelimiter(dest);
            return;
        }
        printf("Input cannot be empty. Please try again.\n");
    }
}

/* [Concept: Functions & Pointers] Displays a single question via const Question *. */
void displayQuestion(const Question *question) {
    int i;

    if (question == NULL) {
        return;
    }

    printf("\n[Q%d] (%d mark%s) %s\n",
           question->id,
           question->marks,
           (question->marks == 1) ? "" : "s",
           question->text);

    if (question->type == QTYPE_MCQ) {
        for (i = 0; i < MAX_OPTIONS; i++) {
            printf("   %c) %s\n", 'A' + i, question->answerData.mcq.options[i]);
        }
    } else {
        printf("   T) True\n");
        printf("   F) False\n");
        if (strlen(question->answerData.tf.hint) > 0) {
            printf("   (Topic/Hint: %s)\n", question->answerData.tf.hint);
        }
    }
}

void displayAllQuestions(const Question questions[], int questionCount) {
    int i;

    printf("\n================ QUESTION BANK (%d question%s) ================\n",
           questionCount,
           (questionCount == 1) ? "" : "s");

    if (questionCount <= 0) {
        printf("No questions found. Use 'Add Question' to create one.\n");
        return;
    }

    for (i = 0; i < questionCount; i++) {
        displayQuestion(&questions[i]);
        if (questions[i].type == QTYPE_MCQ) {
            printf("   -> Correct Answer: %c\n", questions[i].answerData.mcq.correctOption);
        } else {
            printf("   -> Correct Answer: %c\n", questions[i].answerData.tf.correctTF);
        }
    }
}

int addQuestion(Question questions[], int *questionCount) {
    Question newQ;
    int typeChoice;
    int maxId = 0;
    int i;
    char ansLine[16];

    if (questionCount == NULL || *questionCount >= MAX_QUESTIONS) {
        printf("Question bank is full (maximum %d questions).\n", MAX_QUESTIONS);
        return 0;
    }

    memset(&newQ, 0, sizeof(newQ));

    for (i = 0; i < *questionCount; i++) {
        if (questions[i].id > maxId) {
            maxId = questions[i].id;
        }
    }
    newQ.id = maxId + 1;

    printf("\n--- Add New Question (ID: %d) ---\n", newQ.id);
    printf("Select Question Type:\n");
    printf("  1. Multiple Choice (A, B, C, D)\n");
    printf("  2. True / False\n");
    typeChoice = readIntInRange("Choice (1-2): ", 1, 2);
    newQ.type = (typeChoice == 2) ? QTYPE_TRUE_FALSE : QTYPE_MCQ;

    readRequiredText("Enter question text: ", newQ.text, MAX_TEXT_LEN);

    if (newQ.type == QTYPE_MCQ) {
        for (i = 0; i < MAX_OPTIONS; i++) {
            char optPrompt[32];
            snprintf(optPrompt, sizeof(optPrompt), "Option %c: ", 'A' + i);
            readRequiredText(optPrompt, newQ.answerData.mcq.options[i], MAX_OPT_LEN);
        }

        while (1) {
            char ch;
            printf("Correct option (A/B/C/D): ");
            readLineTrimmed(ansLine, sizeof(ansLine));
            ch = (char)toupper((unsigned char)ansLine[0]);
            if (strlen(ansLine) == 1 && ch >= 'A' && ch <= 'D') {
                newQ.answerData.mcq.correctOption = ch;
                break;
            }
            printf("Invalid option. Enter A, B, C, or D.\n");
        }
    } else {
        printf("Optional short hint/topic (press Enter to skip): ");
        readLineTrimmed(newQ.answerData.tf.hint, MAX_OPT_LEN);
        sanitizeDelimiter(newQ.answerData.tf.hint);

        while (1) {
            char ch;
            printf("Correct answer (T for True / F for False): ");
            readLineTrimmed(ansLine, sizeof(ansLine));
            ch = (char)toupper((unsigned char)ansLine[0]);
            if (strlen(ansLine) == 1 && (ch == 'T' || ch == 'F')) {
                newQ.answerData.tf.correctTF = ch;
                break;
            }
            printf("Invalid answer. Enter T or F.\n");
        }
    }

    printf("Default marks per question is currently %d.\n", g_marksPerQuestion);
    newQ.marks = readIntInRange("Enter marks for this question (1-100): ", 1, 100);

    questions[*questionCount] = newQ;
    (*questionCount)++;

    if (saveQuestions(questions, *questionCount)) {
        printf("Question ID %d added and saved successfully.\n", newQ.id);
    } else {
        printf("Question ID %d added in memory, but failed to save to file.\n", newQ.id);
    }

    return 1;
}

int deleteQuestionById(Question questions[], int *questionCount, int id) {
    int i;
    int foundIdx = -1;

    if (questionCount == NULL || *questionCount <= 0) {
        return 0;
    }

    for (i = 0; i < *questionCount; i++) {
        if (questions[i].id == id) {
            foundIdx = i;
            break;
        }
    }

    if (foundIdx == -1) {
        return 0;
    }

    for (i = foundIdx; i < *questionCount - 1; i++) {
        questions[i] = questions[i + 1];
    }
    (*questionCount)--;

    saveQuestions(questions, *questionCount);
    return 1;
}

void adminConfigureExamSettings(void) {
    /* [Concept: Storage class - extern] Updates shared exam configuration. */
    printf("\n--- Configure Shared Examination Settings ---\n");
    printf("Current Passing Percentage : %d%%\n", g_passingPercentage);
    printf("Current Default Marks/Q    : %d\n", g_marksPerQuestion);

    g_passingPercentage = readIntInRange("New Passing Percentage (1-100): ", 1, 100);
    g_marksPerQuestion = readIntInRange("New Default Marks per Question (1-100): ", 1, 100);

    printf("Settings updated: Pass >= %d%%, Default Marks = %d.\n",
           g_passingPercentage, g_marksPerQuestion);
}

void runAdminMenu(Question questions[], int *questionCount) {
    int choice;

    do {
        printf("\n=============================================\n");
        printf("           ADMINISTRATOR MENU\n");
        printf("=============================================\n");
        printf("  1. Add New Question\n");
        printf("  2. View All Questions (%d)\n", *questionCount);
        printf("  3. Delete Question by ID\n");
        printf("  4. Configure Exam Settings (Pass %% / Marks)\n");
        printf("  0. Back to Main Menu\n");
        printf("---------------------------------------------\n");

        choice = readIntInRange("Select an option (0-4): ", 0, 4);

        switch (choice) {
            case 1:
                addQuestion(questions, questionCount);
                break;
            case 2:
                displayAllQuestions(questions, *questionCount);
                break;
            case 3: {
                int id;
                if (*questionCount == 0) {
                    printf("Question bank is empty.\n");
                    break;
                }
                id = readIntInRange("Enter Question ID to delete: ", 1, 100000);
                if (deleteQuestionById(questions, questionCount, id)) {
                    printf("Question ID %d deleted successfully.\n", id);
                } else {
                    printf("Question ID %d not found.\n", id);
                }
                break;
            }
            case 4:
                adminConfigureExamSettings();
                break;
            case 0:
                break;
            default:
                break;
        }
    } while (choice != 0);
}
