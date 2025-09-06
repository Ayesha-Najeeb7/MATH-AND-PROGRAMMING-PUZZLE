#include "GameSystem.h"

int main() {
    srand(time(nullptr));
    vector<Teacher> teachers;
    vector<Student> students;

    while (true) {
        cout << "\n==============================\n";
        cout << "           Main Menu          \n";
        cout << "==============================\n";
        cout << "1. Add Teacher\n";
        cout << "2. Add Student\n";
        cout << "3. Assign Student to Teacher\n";
        cout << "4. Display Teachers\n";
        cout << "5. Display Students\n";
        cout << "6. Play Memory Matching Game\n";
        cout << "7. Play Quiz Game\n";  // New option
        cout << "8. Solve Puzzle\n";  // New option
        cout << "9. View Student Progress\n";
        cout << "10. Student History\n";
        cout << "11. Display Rankings\n";
        cout << "12. Teacher Menu\n";  // Added Teacher Menu
        cout << "13. Exit\n";
        cout << "==============================\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;

        switch (choice) {
        case 1: clearScreen(); addTeacher(teachers); break;
        case 2: clearScreen(); addStudent(students); break;
        case 3: clearScreen(); assignStudentToTeacher(teachers, students); break;
        case 4: clearScreen(); displayTeachers(teachers); break;
        case 5: clearScreen(); displayStudents(students); break;
        case 6: {
            clearScreen();
            playMemoryMatchingGame(students);
            break;
        }
        case 7: {
            clearScreen();
            playQuizGame(); break;
        }
        case 8: clearScreen(); playPuzzleSolver(); break;
        case 9: {
            clearScreen();
            cout << "Enter Student ID: ";
            int id;
            cin >> id;
            auto it = find_if(students.begin(), students.end(), [id](const Student& s) { return s.getId() == id; });
            if (it != students.end()) it->displayProgress();
            else cout << RED << "Student not found.\n" << RESET;
            break;
        }
        case 10: {
            clearScreen();
            cout << "Enter Student ID: ";
            int id;
            cin >> id;
            auto it = find_if(students.begin(), students.end(), [id](const Student& s) { return s.getId() == id; });
            if (it != students.end()) it->displayGameHistory();
            else cout << RED << "Student not found.\n" << RESET;
            break;
        }
        case 11:
            clearScreen();
            displayRankings(students); // Include streak bonus in ranking logic
            break;
        case 12: {  // Teacher menu
            cout << "\n==============================\n";
            cout << "           Teacher Menu       \n";
            cout << "==============================\n";
            cout << "1. View Student Performance\n";
            cout << "2. View Class Performance\n";
            cout << "3. Upload Custom Problem Set\n";
            cout << "4. Back to Main Menu\n";
            cout << "==============================\n";
            cout << "Enter your choice: ";
            int teacherChoice;
            cin >> teacherChoice;

            switch (teacherChoice) {
            case 1:
                clearScreen();
                if (!teachers.empty()) teachers[0].viewStudentPerformance(students);
                else cout << RED << "No teacher available.\n" << RESET;
                break;
            case 2:
                clearScreen();
                if (!teachers.empty()) teachers[0].viewClassPerformance(students);
                else cout << RED << "No teacher available.\n" << RESET;
                break;
            case 3: {
                clearScreen();
                if (!teachers.empty()) {
                    string gameType;
                    cout << "Enter game type (math/prog): ";
                    cin >> gameType;
                    teachers[0].uploadCustomProblemSet(gameType);
                }
                else {
                    cout << RED << "No teacher available to upload problem set.\n" << RESET;
                }
                break;
            }
            case 4: break;
            default: cout << RED << "Invalid choice.\n" << RESET; break;
            }
            break;
        }

        case 13: return 0;
        default: clearScreen(); cout << "Invalid choice. Try again.\n";
        }
    }
}
