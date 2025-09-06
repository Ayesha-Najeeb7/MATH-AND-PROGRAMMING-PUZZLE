#include "GameSystem.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <chrono>
#include <thread>

using namespace std;

// Utility Functions for Game
void clearScreen() {
#ifdef _WIN32
    system("CLS");
#else
    system("clear");
#endif
}
// Constructor for Person
Person::Person(string name, int id) : name(name), id(id) {}

// Display the Details of the Person
void Person::display() const {
    cout << "Name: " << name << ", ID: " << id << endl;
}

// Get the ID of the Person
int Person::getId() const {
    return id;
}

// Get the Name of the Person
string Person::getName() const {
    return name;
}

// Constructor for Student
//Student::Student(string Name, int Id) : Person(Name, Id), score(0) {}
Student::Student(string Name, int Id) : Person(Name, Id), score(0), gamesPlayed(0), streakBonus(0), correctStreak(0), highScoreStreak(0) {}
// Display Student Information
void Student::display() const {
    cout << "Student Name: " << name << ", ID: " << id << ", Score: " << score << endl;
}

// Add Score to the Student
void Student::addScore(int points) {
    score += points;
}

// Get the Current Score of the Student
int Student::getScore() const {
    return score;
}

int Student::getStreakBonus() const { 
    return streakBonus;
}
// Constructor for Teacher
Teacher::Teacher(string Name, int Id) :Person(Name, Id) {}

// Add a Student to the Teacher's List
void Teacher::addStudent(const Student& student) {
    students.push_back(student);
}

// Display Teacher Information
void Teacher::display() const {
    cout << "Teacher Name: " << name << ", ID: " << id << ", Number of Students: " << students.size() << endl;
}

// Get the List of Students Assigned to the Teacher
const vector<Student>& Teacher::getStudents() const {
    return students;
}
// Constructor for Card
Card::Card(string text, string value)
    : displayText(text), logicalValue(value), isRevealed(false), isMatched(false) {}

// Reveal the Card
void Card::reveal() {
    isRevealed = true;
}

// Hide the Card
void Card::hide() {
    isRevealed = false;
}

// Mark the Card as isMatched
void Card::match() {
    isMatched = true;
}

// Check if the Card is isRevealed
bool Card::isRevealedCard() const {
    return isRevealed;
}

// Check if the Card is isMatched
bool Card::isMatchedCard() const {
    return isMatched;
}

// Get the Logical Value of the Card (for Matching)
string Card::getLogicalValue() const {
    return logicalValue;
}

// Display the Card on the Board
void Card::display(int index) const {
    if (isMatched) {
        cout << "     ";
    }
    else if (isRevealed) {
        cout << "[" << displayText << "] ";
    }
    else {
        cout << "[" << index << "] ";
    }
}

void delay(int milliseconds) {
    this_thread::sleep_for(chrono::milliseconds(milliseconds));
}

// Initialize Cards
void Game::initializeCards(const vector<pair<string, string>>& problemAnswerPairs) {
    for (const auto& pair : problemAnswerPairs) {
        cards.emplace_back(pair.first, pair.second);  // Add problem card
        cards.emplace_back(pair.second, pair.second); // Add answer card
    }
    random_shuffle(cards.begin(), cards.end()); // Shuffle cards
}

// Display the Board
void Game::displayBoard() const {
    for (int i = 0; i < cards.size(); i++) {
        cards[i].display(i + 1); // Display the card at index i
        if ((i + 1) % cols == 0) cout << endl; // New line after each row
    }
}
//Constructor game
//Game::Game(int rows, int cols, const vector<pair<string, string>>& problemAnswerPairs, Student& student)
//    : rows(rows), cols(cols), matches(0), totalPairs(problemAnswerPairs.size()), student(student), mistakes(0), consecutiveMatches(0) {
//    achievements.push_back(Achievement("Perfect Match", "Complete the game without any mistakes."));
//    achievements.push_back(Achievement("Speedster", "Finish the game in under 10 minutes."));
//    achievements.push_back(Achievement("Consecutive Matches", "Match 5 pairs in a row without mistakes."));
//    initializeCards(problemAnswerPairs);
//}



// Main Game Logic
//void Game::play() {
//        auto start_time = chrono::high_resolution_clock::now(); // Track start time
//
//        while (matches < totalPairs) {
//            clearScreen();
//            displayBoard();
//
//            int first, second;
//            cout << "\nSelect the first card (1-" << cards.size() << "): ";
//            cin >> first;
//            cout << "Select the second card (1-" << cards.size() << "): ";
//            cin >> second;
//
//            first--; second--; // Convert to 0-based index
//            if (first < 0 || second < 0 || first >= cards.size() || second >= cards.size() || first == second) {
//                cout << RED << "Invalid selection. Try again.\n" << RESET;
//                delay(1500);
//                mistakes++; // Track mistakes
//                continue;
//            }
//
//            cards[first].reveal();
//            cards[second].reveal();
//            clearScreen();
//            displayBoard();
//
//            if (cards[first].getLogicalValue() == cards[second].getLogicalValue()) {
//                cout << GREEN << "\nMatch found!\n" << RESET;
//                cards[first].match();
//                cards[second].match();
//                matches++;
//                consecutiveMatches++; // Track consecutive matches
//            }
//            else {
//                cout << RED << "\nNo match. Try again.\n" << RESET;
//                delay(1500);
//                cards[first].hide();
//                cards[second].hide();
//                consecutiveMatches = 0; // Reset consecutive matches
//            }
//        }
//
//        auto end_time = chrono::high_resolution_clock::now();
//        chrono::duration<double> elapsed_seconds = end_time - start_time;
//
//        cout << GREEN << "\nCongratulations! You matched all cards successfully.\n" << RESET;
//        cout << "Time taken: " << elapsed_seconds.count() << " seconds.\n";
//
//        int earnedPoints;
//        if (elapsed_seconds.count() < 600) earnedPoints = 10;
//        else if (elapsed_seconds.count() < 1200) earnedPoints = 5;
//        else earnedPoints = 2;
//
//        cout << "You earned " << earnedPoints << " points!\n";
//        student.addScore(earnedPoints);
//
//        // Award Achievements and Badges
//        awardAchievements(elapsed_seconds.count());
//
//        // Save game details
//        string gameType = (rows == 4 && cols == 5) ? "Math" : "Programming";
//        student.addGameHistory(gameType, elapsed_seconds.count(), earnedPoints);
//    }

// Load Problem-Answer Pairs
vector<pair<string, string>> loadProblemAnswerPairs(const string& problemsFile, const string& answersFile) {
    vector<pair<string, string>> problemAnswerPairs;
    ifstream problems(problemsFile), answers(answersFile);

    if (!problems.is_open() || !answers.is_open()) {
        throw runtime_error("Error opening files.");
    }

    string problem, answer;
    while (getline(problems, problem) && getline(answers, answer)) {
        problemAnswerPairs.emplace_back(problem, answer);
    }

    return problemAnswerPairs;
}

// Play Memory Matching Game
//void playMemoryMatchingGame(vector<Student>& students) {
//    // Prompt for Student ID
//    cout << "Enter your Student ID to play the game: ";
//    int studentId;
//    cin >> studentId;
//
//    // Find the student based on the ID
//    auto studentIt = find_if(students.begin(), students.end(), [&studentId](const Student& s) {
//        return s.getId() == studentId;
//        });
//
//    if (studentIt == students.end()) {
//        cout << RED << "Invalid Student ID. Returning to the main menu.\n" << RESET;
//        return;
//    }
//
//    // Display student's name
//    cout << GREEN << "Welcome " << studentIt->getName() << "!\n" << RESET;
//
//    // Ask for game type selection (Math or Programming)
//    cout << "\n==============================\n";
//    cout << "        Select Game Type       \n";
//    cout << "==============================\n";
//    cout << "1. Math\n";
//    cout << "2. Programming\n";
//    cout << "==============================\n";
//    cout << "Enter your choice: ";
//    int gameType;
//    cin >> gameType;
//
//    vector<pair<string, string>> problemAnswerPairs;
//
//    try {
//        // Load the problem and answer pairs based on game type
//        if (gameType == 1) {
//            problemAnswerPairs = loadProblemAnswerPairs("math_problems.txt", "math_answers.txt");
//        }
//        else if (gameType == 2) {
//            problemAnswerPairs = loadProblemAnswerPairs("prog_problems.txt", "prog_answers.txt");
//        }
//        else {
//            cout << RED << "Invalid game choice. Returning to the main menu.\n" << RESET;
//            return;
//        }
//
//        //// Ask for level selection (Easy, Medium, Hard)
//        //cout << "\n==============================\n";
//        //cout << "        Select Game Level      \n";
//        //cout << "==============================\n";
//        //cout << "1. Easy\n";
//        //cout << "2. Medium\n";
//        //cout << "3. Hard\n";
//        //cout << "==============================\n";
//        //cout << "Enter your choice: ";
// 
//
//        
//
//        // Initialize game and track progress
//        Game game(4, 5, problemAnswerPairs, *studentIt);
//        game.play();
//
//        // Track memory matching game progress
//        int correctMatches = 0; // Track correct matches
//        bool isPlaying = true;
//
//        while (isPlaying) {
//            // Simulate gameplay here (this part is customizable)
//            cout << "Make a match (1 for correct, 0 for incorrect): ";
//            int match;
//            cin >> match;
//
//            if (match == 1) {
//                studentIt->incrementCorrectStreak();
//                correctMatches++;
//                studentIt->updateScore(10); // Regular points for a match
//            }
//            else {
//                studentIt->resetCorrectStreak(); // Reset streak on incorrect match
//            }
//
//            cout << "Continue playing? (1 for Yes, 0 for No): ";
//            cin >> isPlaying;
//        }
//
//        // End of game, show results
//        cout << "Game Over! Total correct matches: " << correctMatches << endl;
//        studentIt->evaluateHighScoreStreak(); // Check high score streak
//        studentIt->displayProgress(); // Display student's progress after game
//    }
//    catch (const runtime_error& e) {
//        cout << RED << e.what() << RESET << endl;
//    }
//}

// Add a Teacher to the List
void addTeacher(vector<Teacher>& teachers) {
    string name;
    int id;
    cout << "Enter Teacher's Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Teacher's ID: ";
    cin >> id;
    teachers.emplace_back(name, id);
    cout << GREEN << "Teacher added successfully.\n" << RESET;
}

// Add a Student to the List
void addStudent(vector<Student>& students) {
    string name;
    int id;
    cout << "Enter Student's Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Student's ID: ";
    cin >> id;
    students.emplace_back(name, id);
    cout << GREEN << "Student added successfully.\n" << RESET;
}

// Assign a Student to a Teacher
void assignStudentToTeacher(vector<Teacher>& teachers, vector<Student>& students) {
    if (teachers.empty() || students.empty()) {
        cout << RED << "Either no teachers or no students available to assign.\n" << RESET;
        return;
    }

    int teacherId, studentId;
    cout << "Enter Teacher's ID: ";
    cin >> teacherId;
    cout << "Enter Student's ID: ";
    cin >> studentId;

    auto teacherIt = find_if(teachers.begin(), teachers.end(), [&teacherId](const Teacher& t) {
        return t.getId() == teacherId;
        });

    auto studentIt = find_if(students.begin(), students.end(), [&studentId](const Student& s) {
        return s.getId() == studentId;
        });

    if (teacherIt == teachers.end()) {
        cout << RED << "Teacher not found.\n" << RESET;
        return;
    }
    if (studentIt == students.end()) {
        cout << RED << "Student not found.\n" << RESET;
        return;
    }

    teacherIt->addStudent(*studentIt);
    cout << GREEN << "Student assigned to teacher successfully.\n" << RESET;
}

// Display All Teachers
void displayTeachers(const vector<Teacher>& teachers) {
    if (teachers.empty()) {
        cout << RED << "No teachers available to display.\n" << RESET;
        return;
    }

    for (const auto& teacher : teachers) {
        teacher.display();
        for (const auto& student : teacher.getStudents()) {
            cout << "    ";
            student.display();
        }
    }
}

// Display All Students
void displayStudents(const vector<Student>& students) {
    if (students.empty()) {
        cout << RED << "No students available to display.\n" << RESET;
        return;
    }

    for (const auto& student : students) {
        student.display();
    }
}

void displayRankings(const vector<Student>& students) {
    if (students.empty()) {
        cout << RED << "No students available to rank.\n" << RESET;
        return;
    }

    vector<Student> sortedStudents = students; // Create a copy for sorting
    sort(sortedStudents.begin(), sortedStudents.end(), [](const Student& a, const Student& b) {
        return a.getScore() > b.getScore(); // Descending order
        });

    cout << "\nStudent Rankings:\n";
    cout << left << setw(5) << "Rank"
        << setw(15) << "Name"
        << setw(10) << "ID"
        << setw(10) << "Score"
        << setw(10) << "Streak Score\n";
    cout << string(50, '-') << endl;

    for (size_t i = 0; i < sortedStudents.size(); ++i) {
        cout << setw(5) << (i + 1)
            << setw(15) << sortedStudents[i].getName()
            << setw(10) << sortedStudents[i].getId()
            << setw(10) << sortedStudents[i].getScore() 
            << setw(10) << sortedStudents[i].getScore() << endl;
    }
}

void Student::addGameHistory(const string& gameType, double timeTaken, int scoreEarned) {
    auto now = chrono::system_clock::now();
    time_t currentTime = chrono::system_clock::to_time_t(now);

    // Use ctime_s for safer handling
    char buffer[26];
    ctime_s(buffer, sizeof(buffer), &currentTime);
    string dateTime(buffer);
    dateTime.pop_back(); // Remove trailing newline
    gameHistory.push_back({ gameType, dateTime, timeTaken, scoreEarned });
}


void Student::displayGameHistory() const {
    cout << "Game History for " << name << " (ID: " << id << "):\n";
    if (gameHistory.empty()) {
        cout << "No games played yet.\n";
        return;
    }

    cout << left << setw(15) << "Game Type"
        << setw(20) << "Date & Time"
        << setw(15) << "Time Taken(s)"
        << setw(10) << "Score\n";
    cout << string(60, '-') << endl;

    for (const auto& history : gameHistory) {
        cout << setw(15) << history.gameType
            << setw(20) << history.dateTime
            << setw(15) << history.timeTaken
            << setw(10) << history.scoreEarned << endl;
    }
}

// View performance of a specific student
void Teacher::viewStudentPerformance(const vector<Student>& students) const {
    int studentId;
    cout << "Enter Student ID to view performance: ";
    cin >> studentId;

    auto studentIt = find_if(students.begin(), students.end(), [studentId](const Student& s) {
        return s.getId() == studentId;
        });

    if (studentIt != students.end()) {
        studentIt->display();
        studentIt->displayGameHistory();
    }
    else {
        cout << RED << "Student not found.\n" << RESET;
    }
}

// View performance of the entire class
void Teacher::viewClassPerformance(const vector<Student>& students) const {
    if (students.empty()) {
        cout << RED << "No students available to view performance.\n" << RESET;
        return;
    }

    cout << "Class Performance:\n";
    for (const auto& student : students) {
        student.display();
        cout << "Score: " << student.getScore() << endl;
    }
}

// Upload a custom problem set for a game type (Math or Programming)
void Teacher::uploadCustomProblemSet(const string& gameType) {
    ofstream problemFile, answerFile;

    string problemFileName = gameType + "_problems.txt";
    string answerFileName = gameType + "_answers.txt";

    problemFile.open(problemFileName, ios::app);
    answerFile.open(answerFileName, ios::app);

    if (!problemFile.is_open() || !answerFile.is_open()) {
        cout << RED << "Error opening files to upload problem set.\n" << RESET;
        return;
    }

    int numProblems;
    cout << "Enter the number of problems to upload: ";
    cin >> numProblems;
    cin.ignore(); // to clear the newline left by cin

    for (int i = 0; i < numProblems; ++i) {
        string problem, answer;
        cout << "Enter problem #" << (i + 1) << ": ";
        getline(cin, problem);
        cout << "Enter answer for problem #" << (i + 1) << ": ";
        getline(cin, answer);

        problemFile << problem << endl;
        answerFile << answer << endl;
    }

    problemFile.close();
    answerFile.close();

    cout << GREEN << "Custom problem set uploaded successfully!\n" << RESET;
}

void Student::addAchievement(const Achievement& achievement) {
    earnedAchievements.push_back(achievement);
}

void Student::addBadge(const Badge& badge) {
    earnedBadges.push_back(badge);
}

void Student::displayAchievements() const {
    cout << "Achievements: \n";
    for (const auto& achievement : earnedAchievements) {
        achievement.display();
    }
}

void Student::displayBadges() const {
    cout << "Badges: \n";
    for (const auto& badge : earnedBadges) {
        badge.display();
    }
}

void Badge::display() const {
    cout << "Badge Earned: " << badgeName << "\n" << "Description: " << badgeDescription << endl;
}

Badge::Badge(string name, string description)
    : badgeName(name), badgeDescription(description) {
}

void Achievement::display() const {
    cout << (isAchieved ? "[Achieved] " : "[Not Achieved] ")
        << name << ": " << description << endl;
}

Achievement::Achievement(string name, string description)
    : name(name), description(description), isAchieved(false) {
}

void Achievement::checkAchievement(int totalMatches, double timeTaken, int mistakes) {
    if (name == "Perfect Match") {
        if (mistakes == 0 && totalMatches > 0) {
            isAchieved = true;
        }
    }
    else if (name == "Speedster") {
        if (timeTaken < 600) { // 10 minutes
            isAchieved = true;
        }
    }
    else if (name == "Consecutive Matches") {
        if (totalMatches >= 5) {  // Example: 5 consecutive matches without errors
            isAchieved = true;
        }
    }
}

void Game::awardAchievements(double timeTaken) {
    for (auto& achievement : achievements) {
        achievement.checkAchievement(matches, timeTaken, mistakes);
        achievement.display();
    }

    if (achievements[0].isAchieved) { // If 'Perfect Match' is achieved
        badges.push_back(Badge("Mistake-Free", "Awarded for completing the game with no mistakes."));
    }
    if (achievements[1].isAchieved) { // If 'Speedster' is achieved
        badges.push_back(Badge("Fast Finisher", "Awarded for completing the game in under 10 minutes."));
    }
    if (achievements[2].isAchieved) { // If 'Consecutive Matches' is achieved
        badges.push_back(Badge("Match Master", "Awarded for matching 5 consecutive pairs without mistakes."));
    }

    // Display badges
    for (const auto& badge : badges) {
        badge.display();
    }
}


void Student::updateScore(int points) {
    score += points;
    cout << "Score updated! Current score: " << score << endl;
}

void Student::resetCorrectStreak() {
    if (correctStreak > 1) {
        int bonus = correctStreak * 10; // Award 10 points per streak
        streakBonus += bonus;
        cout << "Streak bonus awarded: " << bonus << " points!" << endl;
    }
    correctStreak = 0; // Reset streak
}

void Student::incrementCorrectStreak() {
    correctStreak++;
    cout << "Current correct streak: " << correctStreak << endl;
}

void Student::evaluateHighScoreStreak() {
    if (score >= 100) { // Assuming 100+ is considered a high score
        highScoreStreak++;
        if (highScoreStreak > 1) {
            int bonus = highScoreStreak * 20; // Bonus for consecutive high-scoring games
            streakBonus += bonus;
            cout << "High-score streak bonus awarded: " << bonus << " points!" << endl;
        }
    }
    else {
        highScoreStreak = 0; // Reset streak for high scores if the score drops
    }
}

void Student::displayProgress() const {
    cout << "Student ID: " << id << "\nName: " << name
        << "\nScore: " << score
        << "\nStreak Bonus: " << streakBonus
        << "\nConsecutive Correct Matches: " << correctStreak
        << "\nHigh-Score Streak: " << highScoreStreak
        << endl;
}

    void playMemoryGame() {
        MemoryGame memoryGame;
        int level = 1;
        while (level <= 5) {  // Example: 5 levels
            memoryGame.play(level);
            level++;
        }
    }

    void MemoryGame::play(int level) {
        int numCards = 4 + (level * 2);  // Increase cards per level.
        int timeLimit = 30 - (level * 5);  // Decrease time limit per level.

        // Game logic here where number of cards and time limit increase with level.
        cout << "Level " << level << ": " << numCards << " cards to match! Time limit: " << timeLimit << " seconds." << endl;
    }

    void playPuzzleSolver() {
        PuzzleSolver puzzle;
        puzzle.play();
    }

    void PuzzleSolver::play() {
        int answer;
        cout << "Solve the puzzle: What is 3 * 5 + 2?" << endl;
        cout << "Enter your answer: ";
        cin >> answer;
        if (answer == 17) {
            cout << "Correct!" << endl;
        }
        else {
            cout << "Wrong answer. Try again!" << endl;
        }
    }

    void playQuizGame() {
        QuizGame quiz;
        quiz.addQuestion("What is 2 + 2?", { "3", "4", "5" }, 1);  // Add sample questions
        quiz.addQuestion("What is the capital of France?", { "Berlin", "Madrid", "Paris" }, 2);
        quiz.play();
    }

    void QuizGame::play() {
        int score = 0;
        for (auto& q : questions) {
            cout << q.question << endl;
            for (int i = 0; i < q.options.size(); i++) {
                cout << i + 1 << ". " << q.options[i] << endl;
            }
            int answer;
            cout << "Enter the correct option number: ";
            cin >> answer;

            if (answer - 1 == q.correctAnswerIndex) {
                score++;
            }
        }
        cout << "Your score: " << score << "/" << questions.size() << endl;
    }

    void QuizGame::addQuestion(const string& question, const vector<string>& options, int correctAnswerIndex) {
        questions.push_back({ question, options, correctAnswerIndex });
    }