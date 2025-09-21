#include <iostream>
#include <unordered_map>
#include <queue>
#include <stack>
#include <list>
#include <vector>
#include <algorithm>
using namespace std;

// Class to represent a player
class Player {
public:
    string name;
    int score;

    Player(string n) : name(n), score(0) {}

    void increaseScore() {
        score++;
    }
};

// Custom Queue to handle player turns (FIFO)
class PlayerQueue {
private:
    list<Player*> players;
public:
    void enqueue(Player* player) {
        players.push_back(player);
    }

    Player* dequeue() {
        if (players.empty()) return nullptr;
        Player* player = players.front();
        players.pop_front();
        return player;
    }

    bool isEmpty() {
        return players.empty();
    }
};

// Stack to keep track of the questions asked (undo history)
class QuestionHistory {
private:
    stack<string> questionStack;
public:
    void addQuestionToHistory(const string& question) {
        questionStack.push(question);
    }

    void undoLastQuestion() {
        if (!questionStack.empty()) {
            cout << "Undoing question: " << questionStack.top() << endl;
            questionStack.pop();
        }
    }

    void showHistory() {
        cout << "Question History: ";
        stack<string> tempStack = questionStack;
        while (!tempStack.empty()) {
            cout << tempStack.top() << " ";
            tempStack.pop();
        }
        cout << endl;
    }
};

// Quiz Game Class
class QuizGame {
private:
    unordered_map<string, string> questions; // Key: question, Value: correct answer
    PlayerQueue playerQueue;
    QuestionHistory history;
    priority_queue<pair<int, string>> scoreBoard; // Stores player scores for ranking
    vector<Player*> players;
    int totalQuestions;

public:
    QuizGame(int numQuestions) : totalQuestions(numQuestions) {}

    void addQuestion(const string& question, const string& answer) {
        questions[question] = answer;
    }

    void addPlayer(Player* player) {
        players.push_back(player);
        playerQueue.enqueue(player);
    }

    void askQuestion() {
        int questionCounter = 0;
        while (!playerQueue.isEmpty() && questionCounter < totalQuestions) {
            Player* currentPlayer = playerQueue.dequeue();
            string question = getRandomQuestion();
            cout << currentPlayer->name << ", your question is: " << question << endl;
            cout << "Enter your answer: ";
            string answer;
            cin >> answer;

            // Check if the answer is correct
            if (questions[question] == answer) {
                currentPlayer->increaseScore();
                cout << "Correct answer! Your score: " << currentPlayer->score << endl;
            } else {
                cout << "Incorrect answer. The correct answer is: " << questions[question] << endl;
            }

            // Add the question to the history
            history.addQuestionToHistory(question);
            questionCounter++;
        }
    }

    void undoLastQuestion() {
        history.undoLastQuestion();
    }

    void showScoreBoard() {
        // Push players into the priority queue for ranking
        for (Player* player : players) {
            scoreBoard.push({player->score, player->name});
        }

        cout << "Scoreboard:" << endl;
        while (!scoreBoard.empty()) {
            cout << scoreBoard.top().second << " - Score: " << scoreBoard.top().first << endl;
            scoreBoard.pop();
        }
    }

    string getRandomQuestion() {
        // Simply return the first question for now (can be enhanced to select randomly)
        static int index = 0;
        auto it = questions.begin();
        advance(it, index % questions.size());
        index++;
        return it->first;
    }

    void showHistory() {
        history.showHistory();
    }

    void playerTurnOrder() {
        int choice;
        cout << "Who should start first? Choose 1 for Alice, 2 for Bob: ";
        cin >> choice;
        if (choice == 1) {
            playerQueue.enqueue(players[0]);  // Alice starts
            playerQueue.enqueue(players[1]);  // Bob follows
        } else if (choice == 2) {
            playerQueue.enqueue(players[1]);  // Bob starts
            playerQueue.enqueue(players[0]);  // Alice follows
        } else {
            cout << "Invalid choice. Defaulting to Alice first." << endl;
            playerQueue.enqueue(players[0]);  // Alice starts
            playerQueue.enqueue(players[1]);  // Bob follows
        }
    }

    void displayWelcomeMessage() {
        cout << "Welcome to the Quiz Game!" << endl;
        cout << "Get ready to answer some interesting questions." << endl;
        cout << "Let's start the game!" << endl;
    }

    void displayMenu() {
        cout << "\nMenu:\n";
        cout << "1. Start the game\n";
        cout << "2. Show question history\n";
        cout << "3. Undo the last question\n";
        cout << "4. Show scoreboard\n";
        cout << "5. Exit\n";
    }

    void gameLoop() {
        int option;
        while (true) {
            displayMenu();
            cout << "Choose an option: ";
            cin >> option;
            switch (option) {
                case 1:
                    askQuestion();
                    break;
                case 2:
                    showHistory();
                    break;
                case 3:
                    undoLastQuestion();
                    break;
                case 4:
                    showScoreBoard();
                    break;
                case 5:
                    cout << "Thank you for playing the quiz game!" << endl;
                    return;
                default:
                    cout << "Invalid option. Try again." << endl;
            }
        }
    }
};

// Main function
int main() {
    QuizGame quizGame(5); // Assume we have 5 questions in the game

    // Display welcome message
    quizGame.displayWelcomeMessage();

    // Add questions to the game
    quizGame.addQuestion("What is the capital of France?", "Paris");
    quizGame.addQuestion("What is 2 + 2?", "4");
    quizGame.addQuestion("What is the largest planet in our solar system?", "Jupiter");
    quizGame.addQuestion("What is the freezing point of water?", "0");
    quizGame.addQuestion("Who wrote 'Romeo and Juliet'?", "Shakespeare");

    // Add players to the game
    Player player1("Alice");
    Player player2("Bob");
    quizGame.addPlayer(&player1);
    quizGame.addPlayer(&player2);

    // Ask who should start first
    quizGame.playerTurnOrder();

    // Start the game loop with menu options
    quizGame.gameLoop();

    return 0;
}
