#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NAME_LENGTH 50
#define MAX_COMPONENT_NAME 50
#define MAX_LETTER_GRADE 3

typedef struct { //CourseComponent structure that represents a course component with its name, weight, max points, and earned points
    char name[MAX_COMPONENT_NAME];
    double weight;
    double maxPoints;
    double earnedPoints;
} CourseComponent;

typedef struct { //Student structure that represents a student with their name, components, final grade, and letter grade
    char name[MAX_NAME_LENGTH];
    CourseComponent *components;
    int numComponents;
    double finalGrade;
    char letterGrade[MAX_LETTER_GRADE];
} Student;

//global variables
Student *students = NULL;
int studentCount = 0;
CourseComponent *componentsTemplate = NULL;
int numComponents = 0;

//function prototypes
void calculateFinalGrade(Student *student);
void determineLetterGrade(double grade, char *letterGrade);
void inputSingleStudent();
void inputMultipleStudents();
void sortStudents();
void searchStudent();
void displayStudent(Student student);
void freeStudents();
int validateWeights(CourseComponent *components, int count);
void inputComponentDetails(CourseComponent *component, int componentNum);
void cleanup();
double getNumberInput(const char* prompt);

int main() { 
    atexit(cleanup); //register cleanup function to be called on exit
    int choice;
    
    do { //display menu and get user choice
        printf("\nWeighted Grade Calculation Program\n");
        printf("---------------------------------\n");
        printf("1. Single Student Grades\n");
        printf("2. Multiple Students Grades\n");
        printf("3. Sort Students by Grade\n");
        printf("4. Search for a Student\n");
        printf("5. Exit\n");
        
        while(1) { //input validation for menu choice
            printf("Enter your choice (1/2/3/4/5): ");
            if (scanf("%d", &choice) == 1 && choice >= 1 && choice <= 5) {
                while(getchar() != '\n'); //clear input buffer
                break;
            }
            printf("Invalid choice. Please enter a number between 1-5.\n");
            while(getchar() != '\n'); //clear invalid input
        }
        
        switch(choice) { //execute the corresponding function based on user choice
            case 1:
                inputSingleStudent();
                break;
            case 2:
                inputMultipleStudents();
                break;
            case 3:
                sortStudents();
                break;
            case 4:
                searchStudent();
                break;
            case 5:
                printf("Exiting program...\n");
                break;
        }
    } while(choice != 5);
    
    return 0;
}

//simple number input with validation
double getNumberInput(const char* prompt) {
    double value;
    while(1) {
        printf("%s", prompt);
        if (scanf("%lf", &value) == 1) {
            while(getchar() != '\n'); //clear any extra characters
            return value;
        }
        printf("Invalid input. Please enter a number.\n");
        while(getchar() != '\n'); //clear the invalid input
    }
}

void calculateFinalGrade(Student *student) { //calculates the final grade based on the components
    double total = 0.0;
    
    for(int i = 0; i < student->numComponents; i++) {
        CourseComponent *comp = &(student->components[i]);
        if(comp->maxPoints > 0) {
            total += (comp->earnedPoints / comp->maxPoints) * (comp->weight / 100);
        }
    }
    
    student->finalGrade = round(total * 100);
    determineLetterGrade(student->finalGrade, student->letterGrade);
}

void determineLetterGrade(double grade, char *letterGrade) { //determines the letter grade based on the final grade
    if (grade >= 90) strcpy(letterGrade, "A+");
    else if (grade >= 85) strcpy(letterGrade, "A");
    else if (grade >= 80) strcpy(letterGrade, "A-");
    else if (grade >= 75) strcpy(letterGrade, "B+");
    else if (grade >= 70) strcpy(letterGrade, "B");
    else if (grade >= 65) strcpy(letterGrade, "C+");
    else if (grade >= 60) strcpy(letterGrade, "C");
    else if (grade >= 50) strcpy(letterGrade, "D");
    else strcpy(letterGrade, "F");
}

void inputSingleStudent() { //function to input details for a single student
    Student student;
    printf("\nEnter student's full name: ");
    fgets(student.name, MAX_NAME_LENGTH, stdin);
    student.name[strcspn(student.name, "\n")] = '\0';
    
    student.numComponents = (int)getNumberInput("Enter number of course components: ");
    if(student.numComponents <= 0) { //check for valid number of components
        printf("Error: At least one course component is required.\n");
        return;
    }
    
    student.components = (CourseComponent*)malloc(student.numComponents * sizeof(CourseComponent)); //allocate memory for components
    if(!student.components) { //memory allocation check
        printf("Memory allocation failed for student.components!\n"); 
        return;
    }
    
    for(int i = 0; i < student.numComponents; i++) { //input details for each component
        printf("\nComponent %d:\n", i+1);
        printf("    Name: ");
        fgets(student.components[i].name, MAX_COMPONENT_NAME, stdin);
        student.components[i].name[strcspn(student.components[i].name, "\n")] = '\0';
        
        student.components[i].weight = getNumberInput("    Weight (as percentage): ");
        student.components[i].maxPoints = getNumberInput("    Max Allocated Points: ");
        student.components[i].earnedPoints = getNumberInput("    Earned Points: ");
        
        while(student.components[i].earnedPoints < 0 || 
              student.components[i].earnedPoints > student.components[i].maxPoints) {
            printf("Error: Must be between 0 and %.1f. ", student.components[i].maxPoints);
            student.components[i].earnedPoints = getNumberInput("Re-enter: ");
        }
    }
    
    while(!validateWeights(student.components, student.numComponents)) { //validate weights of components and reenter if it all fails
        printf("Please re-enter all components due to weight validation error.\n");
        for(int i = 0; i < student.numComponents; i++) {
            printf("\nComponent %d:\n", i+1);
            printf("    Name: %s\n", student.components[i].name);
            student.components[i].weight = getNumberInput("    Weight (as percentage): ");
            student.components[i].maxPoints = getNumberInput("    Max Allocated Points: ");
            student.components[i].earnedPoints = getNumberInput("    Earned Points: ");
        }
    }
    
    calculateFinalGrade(&student);

    printf("\n-- Summary of Scores --\n"); //display the summary of scores
    printf("Final Weighted Grade: %.0f%%\n", student.finalGrade);
    printf("Letter Grade: %s\n", student.letterGrade);
    
    free(student.components);
}

void inputMultipleStudents() { //function to input details for multiple students
    numComponents = (int)getNumberInput("\nEnter number of course components: ");
    if(numComponents <= 0) {
        printf("Error: At least one course component is required.\n");
        return;
    }
    
    componentsTemplate = (CourseComponent*)malloc(numComponents * sizeof(CourseComponent));
    if(!componentsTemplate) {
        printf("Memory allocation failed for componentsTemplate!\n");
        return;
    }
    
    for(int i = 0; i < numComponents; i++) {
        printf("\nComponent %d:\n", i+1);
        printf("    Name: ");
        fgets(componentsTemplate[i].name, MAX_COMPONENT_NAME, stdin);
        componentsTemplate[i].name[strcspn(componentsTemplate[i].name, "\n")] = '\0';
        
        componentsTemplate[i].weight = getNumberInput("    Weight (as percentage): ");
        componentsTemplate[i].maxPoints = getNumberInput("    Max Allocated Points: ");
        componentsTemplate[i].earnedPoints = 0;
    }
    
    while(!validateWeights(componentsTemplate, numComponents)) {
        printf("Please re-enter all components due to weight validation error.\n");
        for(int i = 0; i < numComponents; i++) {
            printf("\nComponent %d:\n", i+1);
            printf("    Name: %s\n", componentsTemplate[i].name);
            componentsTemplate[i].weight = getNumberInput("    Weight (as percentage): ");
            componentsTemplate[i].maxPoints = getNumberInput("    Max Allocated Points: ");
        }
    }
    
    while(1) { //input details for each student
        Student newStudent; 
        printf("\nEnter student's full name (or type DONE to stop): ");
        fgets(newStudent.name, MAX_NAME_LENGTH, stdin);
        newStudent.name[strcspn(newStudent.name, "\n")] = '\0';
        
        if(strcmp(newStudent.name, "DONE") == 0) break;
        
        newStudent.numComponents = numComponents;
        newStudent.components = (CourseComponent*)malloc(numComponents * sizeof(CourseComponent));
        if(!newStudent.components) {
            printf("Memory allocation failed for newStudent.components!\n");
            free(componentsTemplate);
            freeStudents();
            return;
        }
        
        memcpy(newStudent.components, componentsTemplate, numComponents * sizeof(CourseComponent));
        
        for(int i = 0; i < numComponents; i++) { //input scores for each component
            printf("Score for \"%s\": ", newStudent.components[i].name);
            newStudent.components[i].earnedPoints = getNumberInput("");
            
            while(newStudent.components[i].earnedPoints < 0 || 
                  newStudent.components[i].earnedPoints > newStudent.components[i].maxPoints) {
                printf("Error: Must be between 0 and %.1f. ", newStudent.components[i].maxPoints);
                newStudent.components[i].earnedPoints = getNumberInput("Re-enter: ");
            }
        }
        
        calculateFinalGrade(&newStudent);
        
        students = (Student*)realloc(students, (studentCount + 1) * sizeof(Student));
        if(!students) {
            printf("Memory reallocation failed for students!\n");
            free(componentsTemplate);
            free(newStudent.components);
            freeStudents();
            return;
        }
        
        students[studentCount] = newStudent;
        studentCount++;
    }
    
    free(componentsTemplate);
    componentsTemplate = NULL;
    
    if(studentCount == 0) { //check if any students were entered
        printf("No students entered.\n");
        return;
    }
    
    printf("\n-- Class Summary --\n"); //display the summary of all students
    for(int i = 0; i < studentCount; i++) {
        displayStudent(students[i]);
    }
    
    double maxGrade = students[0].finalGrade;
    double sum = students[0].finalGrade;
    int maxCount = 1;
    char (*maxNames)[MAX_NAME_LENGTH] = malloc(studentCount * sizeof(*maxNames));
    if (!maxNames) {
        printf("Memory allocation failed for maxNames!\n");
        return;
    }
    strcpy(maxNames[0], students[0].name);
    
    for(int i = 1; i < studentCount; i++) { //calculate max grade and sum of grades
        sum += students[i].finalGrade;
        if(students[i].finalGrade > maxGrade) {
            maxGrade = students[i].finalGrade;
            maxCount = 1;
            strcpy(maxNames[0], students[i].name);
        } 
        else if(students[i].finalGrade == maxGrade) {
            strcpy(maxNames[maxCount++], students[i].name);
        }
    }
    
    printf("\nMaximum: %.0f%% (Students: ", maxGrade);
    for(int i = 0; i < maxCount; i++) {
        printf("%s%s", maxNames[i], (i < maxCount-1) ? ", " : "");
    }
    printf(")\n");
    
    printf("Average: %.0f%%\n", round(sum / studentCount));
    
    //create array of just grades for sorting
    double *grades = malloc(studentCount * sizeof(double));
    for (int i = 0; i < studentCount; i++) {
        grades[i] = students[i].finalGrade;
    }

    //sort the grades (simple bubble sort)
    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = 0; j < studentCount - i - 1; j++) {
            if (grades[j] > grades[j+1]) {
                double temp = grades[j];
                grades[j] = grades[j+1];
                grades[j+1] = temp;
            }
        }
    }

    //calculate median from sorted grades
    double median;
    if (studentCount % 2 == 0) {
        median = round((grades[studentCount/2 - 1] + grades[studentCount/2]) / 2);
    } else {
        median = grades[studentCount/2];
    }

    printf("Median: %.0f%%\n", median);

    free(grades);
    free(maxNames);
}

void sortStudents() { //function to sort students by final grade
    if (studentCount == 0) {
        printf("No students to sort. Please enter students first (Option 2).\n");
        return;
    }

    //create a copy to sort without affecting original array
    Student *sortedStudents = malloc(studentCount * sizeof(Student));
    if (!sortedStudents) {
        printf("Memory allocation failed for sortedStudents!\n");
        return;
    }
    memcpy(sortedStudents, students, studentCount * sizeof(Student));
    
    //bubble sort
    for(int i = 0; i < studentCount - 1; i++) {
        for(int j = 0; j < studentCount - i - 1; j++) {
            if(sortedStudents[j].finalGrade < sortedStudents[j+1].finalGrade) {
                Student temp = sortedStudents[j];
                sortedStudents[j] = sortedStudents[j+1];
                sortedStudents[j+1] = temp;
            }
        }
    }
    
    printf("\n--- Students Sorted by Final Grade ---\n");
    for(int i = 0; i < studentCount; i++) {
        printf("%d. %s - %.0f%% (%s)\n", 
              i+1,
              sortedStudents[i].name,
              sortedStudents[i].finalGrade,
              sortedStudents[i].letterGrade);
    }
    
    free(sortedStudents);
}

void searchStudent() { //function to search for a student by name
    if (studentCount == 0) {
        printf("No students to search. Please enter students first (Option 2).\n");
        return;
    }

    char searchName[MAX_NAME_LENGTH];
    printf("Enter student name to search: ");
    fgets(searchName, MAX_NAME_LENGTH, stdin);
    searchName[strcspn(searchName, "\n")] = '\0';
    
    int found = 0;
    for(int i = 0; i < studentCount; i++) { //check if student name matches
        if(strcmp(students[i].name, searchName) == 0) {
            printf("\nStudent Found:\n");
            displayStudent(students[i]);
            found = 1;
            break;
        }
    }
    
    if(!found) {
        printf("Student not found.\n");
    }
}

void displayStudent(Student student) { //function to display student details
    printf("%s - %.0f%% (%s)\n", student.name, student.finalGrade, student.letterGrade);
}

int validateWeights(CourseComponent *components, int count) { //function to validate the weights of components
    double totalWeight = 0.0; 
    for(int i = 0; i < count; i++) { //check if weight is valid
        if(components[i].weight < 1 || components[i].weight > 100) {
            printf("Error: Each component's weight must be between 1%% and 100%%.\n");
            return 0;
        }
        totalWeight += components[i].weight;
    }
    
    if(fabs(totalWeight - 100.0) > 0.001) { //check if total weight is 100% 
        //I decided to use fabs to compare floating point numbers which avoids precision issues with floating point arithmetics and stuff
        printf("Error: Total weight is %.1f%%. It must equal exactly 100%%.\n", totalWeight);
        return 0;
    }
    
    return 1;
}

void freeStudents() { //function to free allocated memory for students
    if (students != NULL) {
        for(int i = 0; i < studentCount; i++) {
            free(students[i].components);
        }
        free(students);
        students = NULL;
    }
    studentCount = 0;
    
    if (componentsTemplate != NULL) {
        free(componentsTemplate);
        componentsTemplate = NULL;
    }
    numComponents = 0;
}

void cleanup() { //cleanup function to free memory before exiting
    freeStudents();
}