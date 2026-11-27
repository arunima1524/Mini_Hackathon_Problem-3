/**
 * ============================================================================
 * Mini Hackathon Problem 3: Student Result Processing Program
 * Language: C (ISO C99 / C11)
 *
 * Description:
 *   A robust, interactive C program that calculates student academic
 *   performance across five subjects for multiple students.
 *
 * Requirements Met:
 *   1. Accepts marks for 5 subjects for multiple students.
 *   2. Calculates total marks, percentage, and grade.
 *   3. Identifies pass/fail status using a specified minimum mark in each subject.
 *   4. Determines and displays class topper(s) and class averages.
 *   5. Outputs student-wise result summary and class performance report.
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NUM_SUBJECTS 5
#define MAX_STUDENTS 100
#define MAX_NAME_LEN 64
#define MAX_ROLL_LEN 32
#define MAX_MARK_PER_SUBJECT 100.0f
#define TOTAL_MAX_MARKS (NUM_SUBJECTS * MAX_MARK_PER_SUBJECT)

/* Subject names */
static const char *DEFAULT_SUBJECT_NAMES[NUM_SUBJECTS] = {
    "Subject 1",
    "Subject 2",
    "Subject 3",
    "Subject 4",
    "Subject 5"
};

/* Student Data Structure */
typedef struct {
    char roll_no[MAX_ROLL_LEN];
    char name[MAX_NAME_LEN];
    float marks[NUM_SUBJECTS];
    float total_marks;
    float percentage;
    char grade[5];              /* e.g., "A+", "A", "B+", "B", "C", "D", "F" */
    int is_passed;              /* 1 = Passed, 0 = Failed */
    int failed_subject_count;   /* Number of subjects with marks < pass_mark */
} Student;

/* Class Performance Statistics Structure */
typedef struct {
    int total_students;
    int passed_students;
    int failed_students;
    float pass_percentage;
    float class_avg_total;
    float class_avg_percentage;
    float subject_avg[NUM_SUBJECTS];
    float subject_highest[NUM_SUBJECTS];
    float highest_total;
    int topper_indices[MAX_STUDENTS];
    int topper_count;
    int grade_distribution[7];  /* Index: 0=A+, 1=A, 2=B+, 3=B, 4=C, 5=D, 6=F */
} ClassStatistics;

/* Utility function to clean trailing whitespace / newlines */
static void trim_trailing_whitespace(char *str) {
    if (str == NULL) return;
    int len = (int)strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r' || isspace((unsigned char)str[len - 1]))) {
        str[len - 1] = '\0';
        len--;
    }
}

/* Clear input buffer until newline or EOF */
static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard characters */
    }
}

/* Safe line reading for strings */
static int read_line(char *buffer, size_t size) {
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0; /* EOF or error */
    }
    trim_trailing_whitespace(buffer);
    return 1;
}

/* Print repeated divider line */
static void print_divider(char ch, int length) {
    for (int i = 0; i < length; i++) {
        putchar(ch);
    }
    putchar('\n');
}

/**
 * Determine letter grade based on percentage and pass status.
 *
 * Grading Scale:
 *   >= 90.0% : A+ (Outstanding)
 *   >= 80.0% : A  (Excellent)
 *   >= 70.0% : B+ (Very Good)
 *   >= 60.0% : B  (Good)
 *   >= 50.0% : C  (Average)
 *   >= 40.0% : D  (Pass)
 *   <  40.0% : F  (Fail)
 *
 * Note: If a student fails in any individual subject, grade is marked as 'F'.
 */
static void assign_grade(Student *s) {
    if (!s->is_passed) {
        strcpy(s->grade, "F");
        return;
    }

    if (s->percentage >= 90.0f) {
        strcpy(s->grade, "A+");
    } else if (s->percentage >= 80.0f) {
        strcpy(s->grade, "A");
    } else if (s->percentage >= 70.0f) {
        strcpy(s->grade, "B+");
    } else if (s->percentage >= 60.0f) {
        strcpy(s->grade, "B");
    } else if (s->percentage >= 50.0f) {
        strcpy(s->grade, "C");
    } else if (s->percentage >= 40.0f) {
        strcpy(s->grade, "D");
    } else {
        strcpy(s->grade, "F");
    }
}

/* Map grade string to index for distribution summary */
static int get_grade_index(const char *grade) {
    if (strcmp(grade, "A+") == 0) return 0;
    if (strcmp(grade, "A")  == 0) return 1;
    if (strcmp(grade, "B+") == 0) return 2;
    if (strcmp(grade, "B")  == 0) return 3;
    if (strcmp(grade, "C")  == 0) return 4;
    if (strcmp(grade, "D")  == 0) return 5;
    return 6; /* F */
}

/**
 * Calculate total marks, percentage, pass/fail status, and grade
 * for an individual student.
 */
static void calculate_student_results(Student *s, float min_pass_mark) {
    s->total_marks = 0.0f;
    s->failed_subject_count = 0;

    for (int i = 0; i < NUM_SUBJECTS; i++) {
        s->total_marks += s->marks[i];
        if (s->marks[i] < min_pass_mark) {
            s->failed_subject_count++;
        }
    }

    s->percentage = (s->total_marks / TOTAL_MAX_MARKS) * 100.0f;
    s->is_passed = (s->failed_subject_count == 0) ? 1 : 0;
    assign_grade(s);
}

/**
 * Compute overall class performance statistics:
 * - Pass/Fail counts and pass percentage
 * - Class average total marks and average percentage
 * - Subject-wise averages and highest scores
 * - Class topper(s)
 * - Grade distribution
 */
static void compute_class_statistics(const Student students[], int n, ClassStatistics *stats) {
    memset(stats, 0, sizeof(ClassStatistics));
    stats->total_students = n;
    stats->highest_total = -1.0f;

    for (int j = 0; j < NUM_SUBJECTS; j++) {
        stats->subject_highest[j] = -1.0f;
    }

    float total_class_marks = 0.0f;
    float total_class_percentage = 0.0f;

    for (int i = 0; i < n; i++) {
        const Student *s = &students[i];
        total_class_marks += s->total_marks;
        total_class_percentage += s->percentage;

        if (s->is_passed) {
            stats->passed_students++;
        } else {
            stats->failed_students++;
        }

        /* Grade distribution count */
        int g_idx = get_grade_index(s->grade);
        stats->grade_distribution[g_idx]++;

        /* Track subject-wise totals and highest marks */
        for (int j = 0; j < NUM_SUBJECTS; j++) {
            stats->subject_avg[j] += s->marks[j];
            if (s->marks[j] > stats->subject_highest[j]) {
                stats->subject_highest[j] = s->marks[j];
            }
        }

        /* Track class topper(s) by highest total marks */
        if (s->total_marks > stats->highest_total) {
            stats->highest_total = s->total_marks;
            stats->topper_count = 1;
            stats->topper_indices[0] = i;
        } else if (s->total_marks == stats->highest_total && stats->highest_total >= 0.0f) {
            /* Handle ties */
            stats->topper_indices[stats->topper_count++] = i;
        }
    }

    if (n > 0) {
        stats->pass_percentage = ((float)stats->passed_students / (float)n) * 100.0f;
        stats->class_avg_total = total_class_marks / (float)n;
        stats->class_avg_percentage = total_class_percentage / (float)n;

        for (int j = 0; j < NUM_SUBJECTS; j++) {
            stats->subject_avg[j] /= (float)n;
        }
    }
}

/**
 * Display formatted student-wise result summary table.
 */
static void display_student_summary(const Student students[], int n, const char *subject_names[], float min_pass_mark) {
    printf("\n");
    print_divider('=', 116);
    printf("                                STUDENT-WISE RESULT SUMMARY\n");
    print_divider('=', 116);
    printf("%-8s | %-18s | %-7s | %-7s | %-7s | %-7s | %-7s | %-7s | %-7s | %-5s | %-6s\n",
           "Roll No", "Student Name",
           "Sub 1", "Sub 2", "Sub 3", "Sub 4", "Sub 5",
           "Total", "Percent", "Grade", "Status");
    print_divider('-', 116);

    for (int i = 0; i < n; i++) {
        const Student *s = &students[i];
        printf("%-8s | %-18.18s | %7.2f | %7.2f | %7.2f | %7.2f | %7.2f | %7.2f | %6.2f%% | %-5s | %-6s\n",
               s->roll_no,
               s->name,
               s->marks[0],
               s->marks[1],
               s->marks[2],
               s->marks[3],
               s->marks[4],
               s->total_marks,
               s->percentage,
               s->grade,
               s->is_passed ? "PASS" : "FAIL");
    }
    print_divider('=', 116);

    /* Detailed failure breakdown if any student failed */
    int any_failed = 0;
    for (int i = 0; i < n; i++) {
        if (!students[i].is_passed) {
            any_failed = 1;
            break;
        }
    }

    if (any_failed) {
        printf("\n[!] Individual Subject Failure Notes (Minimum passing mark: %.1f):\n", min_pass_mark);
        for (int i = 0; i < n; i++) {
            const Student *s = &students[i];
            if (!s->is_passed) {
                printf("  * Roll %-8s (%s) failed in %d subject(s): ",
                       s->roll_no, s->name, s->failed_subject_count);
                int first = 1;
                for (int j = 0; j < NUM_SUBJECTS; j++) {
                    if (s->marks[j] < min_pass_mark) {
                        if (!first) printf(", ");
                        printf("%s (scored: %.2f)", subject_names[j], s->marks[j]);
                        first = 0;
                    }
                }
                printf("\n");
            }
        }
    }
}

/**
 * Display formatted class performance report.
 */
static void display_class_report(const Student students[],
                                 int n,
                                 const ClassStatistics *stats,
                                 const char *subject_names[],
                                 float min_pass_mark) {
    (void)students;
    printf("\n");
    print_divider('=', 80);
    printf("                          CLASS PERFORMANCE REPORT\n");
    print_divider('=', 80);

    printf("Minimum Passing Mark per Subject : %.2f / %.2f\n", min_pass_mark, MAX_MARK_PER_SUBJECT);
    printf("Total Students Evaluated         : %d\n", stats->total_students);
    printf("Number of Students Passed        : %d\n", stats->passed_students);
    printf("Number of Students Failed        : %d\n", stats->failed_students);
    printf("Class Overall Pass Percentage    : %.2f%%\n", stats->pass_percentage);
    print_divider('-', 80);

    printf("Class Average Total Marks        : %.2f / %.2f\n", stats->class_avg_total, TOTAL_MAX_MARKS);
    printf("Class Average Percentage         : %.2f%%\n", stats->class_avg_percentage);
    print_divider('-', 80);

    /* Class Topper Section */
    printf(">>> CLASS TOPPER INFORMATION <<<\n");
    if (stats->topper_count == 1) {
        const Student *top = &students[stats->topper_indices[0]];
        printf("  * Topper Name       : %s\n", top->name);
        printf("  * Roll Number       : %s\n", top->roll_no);
        printf("  * Total Marks       : %.2f / %.2f\n", top->total_marks, TOTAL_MAX_MARKS);
        printf("  * Percentage        : %.2f%%\n", top->percentage);
        printf("  * Grade Obtained    : %s\n", top->grade);
        printf("  * Academic Status   : %s\n", top->is_passed ? "PASSED" : "FAILED (Subject criteria not met)");
    } else if (stats->topper_count > 1) {
        printf("  * Joint Toppers     : %d students tied for 1st place!\n", stats->topper_count);
        for (int t = 0; t < stats->topper_count; t++) {
            const Student *top = &students[stats->topper_indices[t]];
            printf("    [%d] %s (Roll: %s) - Total: %.2f (%.2f%%) | Grade: %s | Status: %s\n",
                   t + 1, top->name, top->roll_no, top->total_marks, top->percentage,
                   top->grade, top->is_passed ? "PASSED" : "FAILED");
        }
    }
    print_divider('-', 80);

    /* Subject-wise Performance Breakdown */
    printf(">>> SUBJECT-WISE PERFORMANCE ANALYSIS <<<\n");
    printf("%-18s | %-16s | %-16s\n", "Subject Name", "Class Average", "Highest Score");
    print_divider('-', 80);
    for (int j = 0; j < NUM_SUBJECTS; j++) {
        printf("%-18s | %13.2f/%-2.0f | %13.2f/%-2.0f\n",
               subject_names[j],
               stats->subject_avg[j], MAX_MARK_PER_SUBJECT,
               stats->subject_highest[j], MAX_MARK_PER_SUBJECT);
    }
    print_divider('-', 80);

    /* Grade Distribution Breakdown */
    printf(">>> GRADE DISTRIBUTION SUMMARY <<<\n");
    const char *grade_labels[7] = {
        "A+ (Outstanding >= 90%)",
        "A  (Excellent   80-89%)",
        "B+ (Very Good   70-79%)",
        "B  (Good        60-69%)",
        "C  (Average     50-59%)",
        "D  (Pass        40-49%)",
        "F  (Fail / Backlog     )"
    };
    for (int g = 0; g < 7; g++) {
        float pct = (n > 0) ? ((float)stats->grade_distribution[g] / (float)n) * 100.0f : 0.0f;
        printf("  %-25s : %2d student(s)  [%5.1f%%]\n",
               grade_labels[g], stats->grade_distribution[g], pct);
    }
    print_divider('=', 80);
    printf("\n");
}

/* Helper to safely read a bounded float from standard input */
static float read_float_bounded(const char *prompt, float min_val, float max_val) {
    float val;
    int items;
    while (1) {
        printf("%s", prompt);
        items = scanf("%f", &val);
        if (items == 1 && val >= min_val && val <= max_val) {
            clear_input_buffer();
            return val;
        }
        if (items == EOF) {
            fprintf(stderr, "\n[!] Input terminated prematurely.\n");
            exit(EXIT_FAILURE);
        }
        printf("  [!] Invalid input! Please enter a numerical value between %.1f and %.1f.\n",
               min_val, max_val);
        clear_input_buffer();
    }
}

/* Helper to safely read a positive integer from standard input */
static int read_int_bounded(const char *prompt, int min_val, int max_val) {
    int val;
    int items;
    while (1) {
        printf("%s", prompt);
        items = scanf("%d", &val);
        if (items == 1 && val >= min_val && val <= max_val) {
            clear_input_buffer();
            return val;
        }
        if (items == EOF) {
            fprintf(stderr, "\n[!] Input terminated prematurely.\n");
            exit(EXIT_FAILURE);
        }
        printf("  [!] Invalid input! Please enter an integer between %d and %d.\n",
               min_val, max_val);
        clear_input_buffer();
    }
}

/* Main Function */
int main(void) {
    Student students[MAX_STUDENTS];
    ClassStatistics stats;
    int num_students;
    float min_pass_mark;

    print_divider('=', 80);
    printf("       ACADEMIC STUDENT RESULT PROCESSING SYSTEM - C LANGUAGE\n");
    print_divider('=', 80);

    /* Step 1: Input Number of Students */
    num_students = read_int_bounded(
        "Enter total number of students (1 to 100): ",
        1,
        MAX_STUDENTS
    );

    /* Step 2: Input Specified Minimum Passing Mark */
    min_pass_mark = read_float_bounded(
        "Enter minimum passing mark per subject (e.g., 40.0, range 0-100): ",
        0.0f,
        MAX_MARK_PER_SUBJECT
    );

    printf("\n[i] Subject Configuration: Using 5 standard subjects:\n");
    for (int j = 0; j < NUM_SUBJECTS; j++) {
        printf("    Subject %d: %s (Max: %.0f, Pass: %.1f)\n",
               j + 1, DEFAULT_SUBJECT_NAMES[j], MAX_MARK_PER_SUBJECT, min_pass_mark);
    }
    printf("\n");

    /* Step 3: Input Details and Marks for Each Student */
    for (int i = 0; i < num_students; i++) {
        printf("--- Enter Details for Student %d of %d ---\n", i + 1, num_students);

        /* Roll Number */
        while (1) {
            printf("Enter Roll Number / Student ID: ");
            if (!read_line(students[i].roll_no, sizeof(students[i].roll_no)) || strlen(students[i].roll_no) == 0) {
                printf("  [!] Roll number cannot be blank. Please try again.\n");
                continue;
            }
            break;
        }

        /* Student Name */
        while (1) {
            printf("Enter Student Full Name       : ");
            if (!read_line(students[i].name, sizeof(students[i].name)) || strlen(students[i].name) == 0) {
                printf("  [!] Name cannot be blank. Please try again.\n");
                continue;
            }
            break;
        }

        /* Marks for 5 subjects */
        for (int j = 0; j < NUM_SUBJECTS; j++) {
            char prompt[80];
            snprintf(prompt, sizeof(prompt), "  * Marks for %s [0.0 - 100.0]: ", DEFAULT_SUBJECT_NAMES[j]);
            students[i].marks[j] = read_float_bounded(prompt, 0.0f, MAX_MARK_PER_SUBJECT);
        }

        /* Compute results for current student */
        calculate_student_results(&students[i], min_pass_mark);
        printf("  => Registered successfully. Total: %.1f/%.0f (%.2f%%) | Status: %s | Grade: %s\n\n",
               students[i].total_marks, TOTAL_MAX_MARKS, students[i].percentage,
               students[i].is_passed ? "PASS" : "FAIL", students[i].grade);
    }

    /* Step 4: Compute Class Performance Statistics */
    compute_class_statistics(students, num_students, &stats);

    /* Step 5: Display Outputs */
    /* 5a. Student-wise Result Summary */
    display_student_summary(students, num_students, DEFAULT_SUBJECT_NAMES, min_pass_mark);

    /* 5b. Class Performance Report */
    display_class_report(students, num_students, &stats, DEFAULT_SUBJECT_NAMES, min_pass_mark);

    return 0;
}
