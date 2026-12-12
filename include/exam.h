#ifndef EXAM_H
#define EXAM_H

#include "models.h"

/* ============================================================================
 * Module Owner : Member 3 - Dharani Dharan (Student Examination Module)
 * Description  : Student details collection, exam navigation, answer capture.
 * ============================================================================ */

/* Entry point for a student to attend an examination session. */
void startStudentExam(const Question questions[], int questionCount);

/* Collects and validates student ID and full name. */
void collectStudentDetails(Student *student);

/* Presents each question to the student and records responses safely. */
void conductExamination(const Question questions[], int questionCount, Student *student);

/* Returns the number of examination attempts started in the current run. */
int getExamAttemptCount(void);

#endif /* EXAM_H */
