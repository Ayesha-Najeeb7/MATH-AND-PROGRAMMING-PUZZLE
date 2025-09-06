#ifndef GAMESYSTEM_H
#define GAMESYSTEM_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <chrono>
#include <thread>
#include <iomanip>
#include <stdexcept>
#include <fstream>
using namespace std;

// Color Codes
const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string RESET = "\033[0m";

// Utilities
void clearScreen();
void delay(int milliseconds);

// Base Classes
class Person {
protected:
    string name;
    int id;

public:
    Person(string Name, int Id);
    virtual void display() const;
    int getId() const;
    string getName() const;
};

struct GameHistory {
    string gameType;
    string dateTime;
    double timeTaken; // in seconds
    int scoreEarned;
};

class Achievement {
public:
    string name;
    string description;
    bool isAchieved;

    Achievement(string name, string description);
    void checkAchievement(int totalMatches, double timeTaken, int mistakes);
    void display() const;
};

class Badge {
public:
    string badgeName;
    string badgeDescription;

    Badge(string name, string description);
    void display() const;
};

// Derived Classes
class Student : public Person {
private:
    int score;
    int gamesPlayed;
    int streakBonus;     // Total streak bonus points
    int correctStreak;   // Current streak of consecutive correct matches
    int highScoreStreak;
    vector<GameHistory> gameHistory; // Track each game's performance
    vector<Achievement> earnedAchievements;
    vector<Badge> earnedBadges;

public:
    Student(string Name, int Id);
    void display() const override;
    void addScore(int points);
    int getScore() const;
    int getStreakBonus() const;
    void addGameHistory(const string& gameType, double timeTaken, int scoreEarned);
    void displayGameHistory() const;
    void addAchievement(const Achievement& achievement);
    void addBadge(const Badge& badge);
    void displayAchievements() const;
    void displayBadges() const;
    void updateScore(int points);
    void resetCorrectStreak();
    void incrementCorrectStreak();
    void evaluateHighScoreStreak();
    void displayProgress() const;
};

class Teacher : public Person {
private:
    std::vector<Student> students;

public:
    Teacher(string name, int id);
    void addStudent(const Student& student);
    void display() const override;
    const vector<Student>& getStudents() const;
    void viewStudentPerformance(const vector<Student>& students) const;
    void viewClassPerformance(const vector<Student>& students) const;
    void uploadCustomProblemSet(const string& gameType);
};

// Game Classes
class Card {
private:
    string displayText;
    string logicalValue;
    bool isRevealed;
    bool isMatched;

public:
    Card(string text, string value);
    void reveal();
    void hide();
    void match();
    bool isRevealedCard() const;
    bool isMatchedCard() const;
    string getLogicalValue() const;
    void display(int index) const;
};

class BaseGame {
public:
    virtual void play() = 0;
};

class Game : public BaseGame {
private:
    vector<Card> cards;
    int rows, cols, matches, totalPairs;
    Student& student;
    vector<Achievement> achievements;
    vector<Badge> badges;
    int mistakes;
    int consecutiveMatches;

    void initializeCards(const vector<pair<string, string>>& problemAnswerPairs);
    void displayBoard() const;

public:
   Game(int rows, int cols, const vector<pair<string, string>>& problemAnswerPairs, Student& student);
    void play() override;
    void awardAchievements(double timeTaken);
};

class MemoryGame {

public:
    void play(int level);
};

class PuzzleSolver {
public:
    void play();
};

class QuizGame {
public:
    struct Question {
        string question;
        vector<string> options;
        int correctAnswerIndex;
    };
    void addQuestion(const string& question, const vector<string>& options, int correctAnswerIndex);
    void play();
private:
    vector<Question> questions;
};

// Core Functions
void addTeacher(vector<Teacher>& teachers);
void addStudent(vector<Student>& students);
void assignStudentToTeacher(vector<Teacher>& teachers, vector<Student>& students);
void displayTeachers(const vector<Teacher>& teachers);
void displayStudents(const vector<Student>& students);
vector<pair<string, string>> loadProblemAnswerPairs(const string& problemsFile, const string& answersFile);
void playMemoryMatchingGame(vector<Student>& students);
void displayRankings(const vector<Student>& students);
void playMemoryGame();
void playPuzzleSolver();
void playQuizGame();




#endif
