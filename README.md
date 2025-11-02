# 🧮 Weighted Grade Calculation Program

A **C console application** that allows users to calculate, manage, and analyze **weighted course grades** for one or more students.  
It supports input validation, letter-grade conversion, sorting, searching, and statistical summaries (average, median, highest score).

---

## 💡 Programming Concepts Demonstrated

This project showcases intermediate-to-advanced **C programming** skills and concepts, including:

- **Structures (`struct`)** for organizing related data (students and course components)
- **Dynamic memory allocation** (`malloc`, `realloc`, `free`)
- **Pointers and pointer arithmetic**
- **String handling** (`fgets`, `strcpy`, `strcmp`, `strcspn`)
- **Input validation and buffer clearing**
- **Mathematical operations** (`round`, `fabs`)
- **Modular program design** (multiple helper functions)
- **Data validation logic** (weight checks, numeric range checks)
- **Sorting algorithms** (bubble sort)
- **Menu-driven program structure**
- **Use of global variables** and cleanup via `atexit()`

This makes the project an excellent example of real-world C programming applied to a practical use case.

---

## 📋 Features

- **Single Student Mode:**  
  Enter grades for one student, including multiple weighted components (e.g., Assignments, Midterms, Finals).  
  The program calculates the student’s **final percentage and letter grade**.

- **Multiple Students Mode:**  
  Input a common grading scheme (same components/weights) and then record each student’s scores.  
  The program automatically computes and displays:
  - Each student’s weighted grade and letter grade  
  - Class **maximum**, **average**, and **median**

- **Sorting Students:**  
  View all students sorted by their final grades (highest to lowest).

- **Search Function:**  
  Search for a specific student by name to quickly display their results.

- **Validation & Memory Safety:**  
  - Ensures total component weights sum to **exactly 100%**  
  - Prevents invalid numeric inputs  
  - Cleans up all dynamically allocated memory on exit

---

## 🧠 Program Overview

### Data Structures

#### `CourseComponent`
Represents a grading component (e.g., Assignment, Exam):

```c
typedef struct {
    char name[MAX_COMPONENT_NAME];
    double weight;
    double maxPoints;
    double earnedPoints;
} CourseComponent;
```

#### `Student`
Represents a student and their grade record:

```c
typedef struct {
    char name[MAX_NAME_LENGTH];
    CourseComponent *components;
    int numComponents;
    double finalGrade;
    char letterGrade[MAX_LETTER_GRADE];
} Student;
```

---

## 🧰 Main Menu Options

| Option | Description |
|:------:|--------------|
| **1** | Enter and calculate grades for a single student |
| **2** | Enter multiple students and display class statistics |
| **3** | Sort and display students by their final grades |
| **4** | Search for a specific student by name |
| **5** | Exit the program |

---

## 🔢 Grading Scale

| Percentage | Letter Grade |
|-------------|---------------|
| 90–100 | A+ |
| 85–89 | A |
| 80–84 | A− |
| 75–79 | B+ |
| 70–74 | B |
| 65–69 | C+ |
| 60–64 | C |
| 50–59 | D |
| < 50 | F |

---

## 🧩 How to Compile and Run

### **Compile**
```bash
gcc weighted_grades.c -o weighted_grades -lm
```
> The `-lm` flag links the math library (used for rounding and fabs).

### **Run**
```bash
./weighted_grades
```

---

## 🖥️ Example Interaction

```
Weighted Grade Calculation Program
---------------------------------
1. Single Student Grades
2. Multiple Students Grades
3. Sort Students by Grade
4. Search for a Student
5. Exit
Enter your choice (1/2/3/4/5): 1

Enter student's full name: Alice Johnson
Enter number of course components: 3

Component 1:
    Name: Assignments
    Weight (as percentage): 40
    Max Allocated Points: 100
    Earned Points: 90

Component 2:
    Name: Midterm
    Weight (as percentage): 30
    Max Allocated Points: 50
    Earned Points: 40

Component 3:
    Name: Final Exam
    Weight (as percentage): 30
    Max Allocated Points: 100
    Earned Points: 85

-- Summary of Scores --
Final Weighted Grade: 85%
Letter Grade: A
```

---

## ⚙️ Error Handling & Validation

- Prevents invalid numeric input (e.g., letters or symbols)
- Ensures weights total **100%**
- Checks for valid point ranges (earned ≤ max)
- Frees all allocated memory safely on exit via `atexit(cleanup)`

---

## 🧼 Memory Management

The program dynamically allocates memory for:
- Student records (`students`)
- Course components (`componentsTemplate`)
- Individual component lists per student  

All memory is released before exit through the `cleanup()` function.

---

## 📚 Key Functions

| Function | Description |
|-----------|--------------|
| `calculateFinalGrade()` | Computes weighted total and letter grade |
| `determineLetterGrade()` | Assigns letter grade from numeric score |
| `inputSingleStudent()` | Handles single-student data entry |
| `inputMultipleStudents()` | Handles multiple students and class stats |
| `sortStudents()` | Sorts by descending final grade |
| `searchStudent()` | Finds a student by exact name |
| `validateWeights()` | Ensures all component weights total 100% |
| `cleanup()` | Frees all dynamically allocated memory |

---

## 🧾 Notes

- Input is **case-sensitive** for student name searches.  
- Weight values must add up to **100% exactly**, otherwise the program will prompt re-entry.
- All numeric grades are rounded to the nearest integer when displayed.

---

## 🏁 Exit Behavior

When option **5** is selected, the program:
1. Prints “Exiting program…”
2. Automatically calls the registered `cleanup()` function to free memory.

---

## 🧑‍💻 Author

**Tharunkaarthik Gopinath**  

Developed for demonstration and educational purposes in C programming (structs, dynamic memory, input validation, and file-free grade management).

---
