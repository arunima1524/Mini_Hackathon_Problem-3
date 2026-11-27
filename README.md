# Student Result Processing Program (C Language)

A robust, modular, and high-performance **Result Processing System** developed in **C (ISO C99 / C11)** to calculate, evaluate, and report academic performance across five subjects for multiple students.

Repository: [https://github.com/arunima1524/Mini_Hackathon_Problem-3](https://github.com/arunima1524/Mini_Hackathon_Problem-3)

---

## 📌 Problem Statement & Requirements

Develop a result-processing program that calculates student performance across multiple subjects using C language:
- ✅ **Accept marks for five subjects** for multiple students.
- ✅ **Calculate total marks, percentage, and grade**.
- ✅ **Identify pass/fail status** using a specified minimum passing mark in each subject.
- ✅ **Display the class topper(s)** and **class average** metrics.
- ✅ **Expected Output**:
  1. Detailed **Student-wise Result Summary** table.
  2. Comprehensive **Class Performance Report**.

---

## 🌟 Key Features

1. **Flexible Student & Subject Scale**:
   - Supports up to 100 students (configurable via `#define MAX_STUDENTS 100`).
   - Evaluates 5 standard academic subjects (out of 100 marks each, 500 total).
2. **Subject-Level Pass/Fail Identification**:
   - User specifies the minimum passing mark threshold per subject (e.g., `40.0`).
   - If a student scores below the threshold in **any** subject, their status is set to `FAIL`, and individual subject backlogs are reported.
3. **Standard Academic Grading Scale**:
   - Grades are calculated based on overall percentage, provided the student passed all individual subjects:
     - **A+ (Outstanding)**: $\ge 90\%$
     - **A (Excellent)**: $80\% - 89.99\%$
     - **B+ (Very Good)**: $70\% - 79.99\%$
     - **B (Good)**: $60\% - 69.99\%$
     - **C (Average)**: $50\% - 59.99\%$
     - **D (Pass)**: $40\% - 49.99\%$
     - **F (Fail)**: $< 40\%$ or failed in $\ge 1$ subject
4. **Comprehensive Class Performance Analysis**:
   - Class average total marks and class average percentage.
   - Overall pass percentage of the batch.
   - Class topper identification with tie-handling (supports joint toppers).
   - Subject-wise performance breakdown (class average and highest score per subject).
   - Grade distribution breakdown with count and percentage representation.
5. **Robust Input Handling**:
   - Bounds-checking for marks (`0.0` to `100.0`).
   - Roll number and name validation with support for spaces.
   - Safe input buffer management preventing trailing character corruption.

---

## 📐 Formulas Used

$$\text{Total Marks} = \sum_{i=1}^{5} \text{Marks}_i$$

$$\text{Percentage} = \left( \frac{\text{Total Marks}}{5 \times 100} \right) \times 100 = \frac{\text{Total Marks}}{5.0}$$

$$\text{Pass Status} = \begin{cases} \text{PASS}, & \text{if } \text{Marks}_i \ge \text{Pass Mark} \quad \forall i \in \{1, 2, 3, 4, 5\} \\ \text{FAIL}, & \text{otherwise} \end{cases}$$

$$\text{Class Average Total} = \frac{1}{N} \sum_{k=1}^{N} \text{Total Marks}_k$$

$$\text{Class Pass Percentage} = \left( \frac{\text{Number of Passed Students}}{N} \right) \times 100$$

---

## 📂 Project Structure

```
Mini_Hackathon_Problem-3/
├── result_processing.c    # Primary source code with modular architecture
├── main.c                 # Standard entry point (alias)
├── sample_input.txt       # Sample input data for batch testing
├── Makefile               # Build script for GCC/Clang
├── .gitignore             # Ignores build artifacts and executables
└── README.md              # Project documentation and guide
```

---

## 🛠️ How to Compile & Run

### Prerequisites
- GCC / MinGW or Clang compiler installed.

### Compilation
Using standard GCC:
```bash
gcc -Wall -Wextra -std=c99 -pedantic result_processing.c -o result_processing
```
Or using `make`:
```bash
make
```

### Execution

#### 1. Interactive Mode:
```bash
# On Windows:
result_processing.exe

# On Linux / macOS:
./result_processing
```

#### 2. Automated Run using `sample_input.txt`:
```bash
# On Windows:
result_processing.exe < sample_input.txt

# On Linux / macOS:
./result_processing < sample_input.txt
```

---

## 📋 Sample Run & Output

### Input (`sample_input.txt`)
```text
5
40.0
101
Aarav Sharma
92.5
88.0
95.0
91.0
89.5
102
Diya Patel
78.0
82.5
75.0
80.0
85.0
103
Rohan Verma
65.0
58.5
72.0
68.0
61.5
104
Sneha Reddy
82.0
76.0
34.5
88.0
79.0
105
Kabir Singh
45.0
42.0
48.0
52.0
41.0
```

### Generated Output
```
================================================================================
       ACADEMIC STUDENT RESULT PROCESSING SYSTEM - C LANGUAGE
================================================================================
Enter total number of students (1 to 100): 
Enter minimum passing mark per subject (e.g., 40.0, range 0-100): 

[i] Subject Configuration: Using 5 standard subjects:
    Subject 1: Subject 1 (Max: 100, Pass: 40.0)
    Subject 2: Subject 2 (Max: 100, Pass: 40.0)
    Subject 3: Subject 3 (Max: 100, Pass: 40.0)
    Subject 4: Subject 4 (Max: 100, Pass: 40.0)
    Subject 5: Subject 5 (Max: 100, Pass: 40.0)

====================================================================================================================
                                STUDENT-WISE RESULT SUMMARY
====================================================================================================================
Roll No  | Student Name       | Sub 1   | Sub 2   | Sub 3   | Sub 4   | Sub 5   | Total   | Percent | Grade | Status
--------------------------------------------------------------------------------------------------------------------
101      | Aarav Sharma       |   92.50 |   88.00 |   95.00 |   91.00 |   89.50 |  456.00 |  91.20% | A+    | PASS  
102      | Diya Patel         |   78.00 |   82.50 |   75.00 |   80.00 |   85.00 |  400.50 |  80.10% | A     | PASS  
103      | Rohan Verma        |   65.00 |   58.50 |   72.00 |   68.00 |   61.50 |  325.00 |  65.00% | B     | PASS  
104      | Sneha Reddy        |   82.00 |   76.00 |   34.50 |   88.00 |   79.00 |  359.50 |  71.90% | F     | FAIL  
105      | Kabir Singh        |   45.00 |   42.00 |   48.00 |   52.00 |   41.00 |  228.00 |  45.60% | D     | PASS  
====================================================================================================================

[!] Individual Subject Failure Notes (Minimum passing mark: 40.0):
  * Roll 104      (Sneha Reddy) failed in 1 subject(s): Subject 3 (scored: 34.50)

================================================================================
                          CLASS PERFORMANCE REPORT
================================================================================
Minimum Passing Mark per Subject : 40.00 / 100.00
Total Students Evaluated         : 5
Number of Students Passed        : 4
Number of Students Failed        : 1
Class Overall Pass Percentage    : 80.00%
--------------------------------------------------------------------------------
Class Average Total Marks        : 353.80 / 500.00
Class Average Percentage         : 70.76%
--------------------------------------------------------------------------------
>>> CLASS TOPPER INFORMATION <<<
  * Topper Name       : Aarav Sharma
  * Roll Number       : 101
  * Total Marks       : 456.00 / 500.00
  * Percentage        : 91.20%
  * Grade Obtained    : A+
  * Academic Status   : PASSED
--------------------------------------------------------------------------------
>>> SUBJECT-WISE PERFORMANCE ANALYSIS <<<
Subject Name       | Class Average    | Highest Score   
--------------------------------------------------------------------------------
Subject 1          |         72.50/100 |         92.50/100
Subject 2          |         69.40/100 |         88.00/100
Subject 3          |         64.90/100 |         95.00/100
Subject 4          |         75.80/100 |         91.00/100
Subject 5          |         71.20/100 |         89.50/100
--------------------------------------------------------------------------------
>>> GRADE DISTRIBUTION SUMMARY <<<
  A+ (Outstanding >= 90%)   :  1 student(s)  [ 20.0%]
  A  (Excellent   80-89%)   :  1 student(s)  [ 20.0%]
  B+ (Very Good   70-79%)   :  0 student(s)  [  0.0%]
  B  (Good        60-69%)   :  1 student(s)  [ 20.0%]
  C  (Average     50-59%)   :  0 student(s)  [  0.0%]
  D  (Pass        40-49%)   :  1 student(s)  [ 20.0%]
  F  (Fail / Backlog     )  :  1 student(s)  [ 20.0%]
================================================================================
```

---

## 👩‍💻 Author
- **GitHub**: [@arunima1524](https://github.com/arunima1524)
