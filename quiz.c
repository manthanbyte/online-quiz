// Online Quiz System in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants
#define MAX_USERS 50
#define MAX_USERNAME_LENGTH 30
#define MAX_PASSWORD_LENGTH 30
#define MAX_QUESTIONS 10
#define MAX_QUESTION_LENGTH 256
#define MAX_OPTION_LENGTH 100

// Structure to store user information
typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int totalScore;
    int quizzesTaken;
} User;

// Structure to store quiz questions
typedef struct {
    char question[MAX_QUESTION_LENGTH];
    char options[4][MAX_OPTION_LENGTH];
    int correctOption; // 1-4
} Question;

// Global variables
User users[MAX_USERS];
int numUsers = 0;
int currentUserIndex = -1;

// Function prototypes
void displayMainMenu();
void registerUser();
int loginUser();
void displayQuizMenu();
void startQuiz();
void viewProfile();
void displayQuestion(Question q, int questionNumber);
int checkAnswer(Question q, int userAnswer);
void saveUsersToFile();
void loadUsersFromFile();
void clearScreen();

// Main function
int main() {
    int choice;
    
    // Load existing users from file
    loadUsersFromFile();
    
    clearScreen();
    printf("\n");
    printf("========================================\n");
    printf("   WELCOME TO ONLINE QUIZ SYSTEM\n");
    printf("========================================\n");
    printf("\nPress Enter to continue...");
    getchar();
    
    do {
        displayMainMenu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline
        
        switch(choice) {
            case 1:
                registerUser();
                break;
            case 2:
                if(loginUser()) {
                    int quizChoice;
                    do {
                        displayQuizMenu();
                        printf("\nEnter your choice: ");
                        scanf("%d", &quizChoice);
                        getchar();
                        
                        switch(quizChoice) {
                            case 1:
                                startQuiz();
                                break;
                            case 2:
                                viewProfile();
                                break;
                            case 3:
                                printf("\nLogging out...\n");
                                currentUserIndex = -1;
                                break;
                            default:
                                printf("\nInvalid choice! Please try again.\n");
                        }
                    } while(quizChoice != 3);
                }
                break;
            case 3:
                saveUsersToFile();
                printf("\nThank you for using the Online Quiz System!\n");
                printf("Goodbye!\n\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while(choice != 3);
    
    return 0;
}

// Display main menu
void displayMainMenu() {
    clearScreen();
    printf("\n");
    printf("========================================\n");
    printf("         ONLINE QUIZ SYSTEM\n");
    printf("========================================\n");
    printf("\n1. Register New User\n");
    printf("2. Login\n");
    printf("3. Exit\n");
    printf("========================================\n");
}

// Register new user
void registerUser() {
    clearScreen();
    
    if(numUsers >= MAX_USERS) {
        printf("\nMaximum number of users reached!\n");
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    
    User newUser;
    int usernameExists;
    
    printf("\n");
    printf("========================================\n");
    printf("         USER REGISTRATION\n");
    printf("========================================\n");
    
    // Check for duplicate username
    do {
        usernameExists = 0;
        printf("\nEnter username: ");
        scanf("%s", newUser.username);
        getchar();
        
        for(int i = 0; i < numUsers; i++) {
            if(strcmp(newUser.username, users[i].username) == 0) {
                printf("Username already exists! Please choose another.\n");
                usernameExists = 1;
                break;
            }
        }
    } while(usernameExists);
    
    printf("Enter password: ");
    scanf("%s", newUser.password);
    getchar();
    
    newUser.totalScore = 0;
    newUser.quizzesTaken = 0;
    
    users[numUsers] = newUser;
    numUsers++;
    
    printf("\n========================================\n");
    printf("   Registration Successful!\n");
    printf("========================================\n");
    printf("\nYou can now login with your credentials.\n");
    printf("Press Enter to continue...");
    getchar();
    
    saveUsersToFile();
}

// Login user
int loginUser() {
    clearScreen();
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    
    printf("\n");
    printf("========================================\n");
    printf("            USER LOGIN\n");
    printf("========================================\n");
    
    printf("\nEnter username: ");
    scanf("%s", username);
    getchar();
    
    printf("Enter password: ");
    scanf("%s", password);
    getchar();
    
    for(int i = 0; i < numUsers; i++) {
        if(strcmp(username, users[i].username) == 0 && 
           strcmp(password, users[i].password) == 0) {
            currentUserIndex = i;
            printf("\n========================================\n");
            printf("   Login Successful!\n");
            printf("   Welcome, %s!\n", users[i].username);
            printf("========================================\n");
            printf("\nPress Enter to continue...");
            getchar();
            return 1;
        }
    }
    
    printf("\n========================================\n");
    printf("   Invalid username or password!\n");
    printf("========================================\n");
    printf("\nPress Enter to continue...");
    getchar();
    return 0;
}

// Display quiz menu
void displayQuizMenu() {
    clearScreen();
    printf("\n");
    printf("========================================\n");
    printf("           QUIZ MENU\n");
    printf("========================================\n");
    printf("\nWelcome, %s!\n", users[currentUserIndex].username);
    printf("\n1. Start Quiz\n");
    printf("2. View Profile\n");
    printf("3. Logout\n");
    printf("========================================\n");
}

// Start quiz
void startQuiz() {
    clearScreen();
    
    // Initialize random seed
    srand(time(NULL));
    
    // Quiz questions database
    Question questionBank[MAX_QUESTIONS] = {
        {
            "What is the full form of CPU?",
            {"Central Processing Unit", "Central Program Unit", 
             "Computer Processing Unit", "Central Processor Unit"},
            1
        },
        {
            "Which programming language is known as the mother of all languages?",
            {"C", "Assembly", "COBOL", "FORTRAN"},
            1
        },
        {
            "What does RAM stand for?",
            {"Random Access Memory", "Read Access Memory", 
             "Rapid Access Memory", "Random Array Memory"},
            1
        },
        {
            "Which of the following is not an operating system?",
            {"Windows", "Linux", "Oracle", "macOS"},
            3
        },
        {
            "What is the brain of the computer?",
            {"Hard Disk", "CPU", "Monitor", "RAM"},
            2
        },
        {
            "Which protocol is used to send emails?",
            {"HTTP", "FTP", "SMTP", "POP3"},
            3
        },
        {
            "What does HTML stand for?",
            {"Hyper Text Markup Language", "High Text Markup Language",
             "Hyper Tabular Markup Language", "None of these"},
            1
        },
        {
            "Who is known as the father of computers?",
            {"Charles Babbage", "Alan Turing", "Bill Gates", "Steve Jobs"},
            1
        },
        {
            "Which company developed the C programming language?",
            {"Microsoft", "Apple", "Bell Labs", "IBM"},
            3
        },
        {
            "What is the extension of a C program file?",
            {".cpp", ".c", ".java", ".py"},
            2
        }
    };
    
    // Create a copy of questions for randomization
    Question quizQuestions[MAX_QUESTIONS];
    memcpy(quizQuestions, questionBank, sizeof(questionBank));
    
    int numQuestions = 5; // Number of questions in quiz
    int score = 0;
    
    printf("\n");
    printf("========================================\n");
    printf("         ONLINE QUIZ - START!\n");
    printf("========================================\n");
    printf("\nYou will be asked %d questions.\n", numQuestions);
    printf("Each correct answer = 1 point\n");
    printf("\nPress Enter to start...");
    getchar();
    
    // Ask questions
    for(int i = 0; i < numQuestions; i++) {
        clearScreen();
        
        // Randomly select a question
        int randomIndex = rand() % (MAX_QUESTIONS - i);
        Question currentQuestion = quizQuestions[randomIndex];
        
        // Display question
        displayQuestion(currentQuestion, i + 1);
        
        // Get user answer
        int userAnswer;
        printf("\nEnter your answer (1-4): ");
        scanf("%d", &userAnswer);
        getchar();
        
        // Check answer
        if(userAnswer >= 1 && userAnswer <= 4) {
            if(checkAnswer(currentQuestion, userAnswer)) {
                printf("\n✓ Correct!\n");
                score++;
            } else {
                printf("\n✗ Incorrect! The correct answer is: %d. %s\n", 
                       currentQuestion.correctOption,
                       currentQuestion.options[currentQuestion.correctOption - 1]);
            }
        } else {
            printf("\n✗ Invalid choice! The correct answer is: %d. %s\n",
                   currentQuestion.correctOption,
                   currentQuestion.options[currentQuestion.correctOption - 1]);
        }
        
        printf("\nPress Enter to continue...");
        getchar();
        
        // Remove used question (swap with last question)
        quizQuestions[randomIndex] = quizQuestions[MAX_QUESTIONS - i - 1];
    }
    
    // Display final score
    clearScreen();
    printf("\n");
    printf("========================================\n");
    printf("         QUIZ COMPLETED!\n");
    printf("========================================\n");
    printf("\nYour Score: %d/%d\n", score, numQuestions);
    
    float percentage = (score * 100.0) / numQuestions;
    printf("Percentage: %.2f%%\n", percentage);
    
    if(percentage >= 80) {
        printf("\nExcellent! Outstanding performance! 🌟\n");
    } else if(percentage >= 60) {
        printf("\nGood job! Keep it up! 👍\n");
    } else if(percentage >= 40) {
        printf("\nNot bad! You can do better! 💪\n");
    } else {
        printf("\nNeed more practice! Don't give up! 📚\n");
    }
    
    // Update user stats
    users[currentUserIndex].totalScore += score;
    users[currentUserIndex].quizzesTaken++;
    
    printf("========================================\n");
    printf("\nPress Enter to continue...");
    getchar();
    
    saveUsersToFile();
}

// Display a question
void displayQuestion(Question q, int questionNumber) {
    printf("\n");
    printf("========================================\n");
    printf("Question %d:\n", questionNumber);
    printf("========================================\n");
    printf("\n%s\n\n", q.question);
    
    for(int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, q.options[i]);
    }
    printf("\n========================================\n");
}

// Check if answer is correct
int checkAnswer(Question q, int userAnswer) {
    return (userAnswer == q.correctOption);
}

// View user profile
void viewProfile() {
    clearScreen();
    printf("\n");
    printf("========================================\n");
    printf("          USER PROFILE\n");
    printf("========================================\n");
    printf("\nUsername: %s\n", users[currentUserIndex].username);
    printf("Quizzes Taken: %d\n", users[currentUserIndex].quizzesTaken);
    printf("Total Score: %d\n", users[currentUserIndex].totalScore);
    
    if(users[currentUserIndex].quizzesTaken > 0) {
        float avgScore = (float)users[currentUserIndex].totalScore / 
                        users[currentUserIndex].quizzesTaken;
        printf("Average Score: %.2f\n", avgScore);
    } else {
        printf("Average Score: N/A\n");
    }
    
    printf("========================================\n");
    printf("\nPress Enter to continue...");
    getchar();
}

// Save users to file
void saveUsersToFile() {
    FILE *file = fopen("users.dat", "wb");
    if(file != NULL) {
        fwrite(&numUsers, sizeof(int), 1, file);
        fwrite(users, sizeof(User), numUsers, file);
        fclose(file);
    }
}

// Load users from file
void loadUsersFromFile() {
    FILE *file = fopen("users.dat", "rb");
    if(file != NULL) {
        fread(&numUsers, sizeof(int), 1, file);
        fread(users, sizeof(User), numUsers, file);
        fclose(file);
    }
}

// Clear screen (platform-independent approach)
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}