#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

// ===================== Интерфейс вопроса =====================
class IQuestion {
public:
    virtual void ask() = 0;
    virtual bool checkAnswer(const std::string& input) = 0;
    virtual int getPoints() = 0;
    virtual std::string getComment() { return ""; }
    virtual ~IQuestion() {}
};

// ===================== Multiple Choice =====================
class MultipleChoiceQuestion : public IQuestion {
private:
    std::string question;
    std::vector<std::string> options;
    int correctIndex;
    int points;
    std::string comment;

public:
    MultipleChoiceQuestion(std::string q, std::vector<std::string> opts, int correct, int pts, std::string cmt = "")
        : question(q), options(opts), correctIndex(correct), points(pts), comment(cmt) {}

    void ask() override {
        std::cout << question << std::endl;
        for (size_t i = 0; i < options.size(); ++i)
            std::cout << i << " - " << options[i] << std::endl;
    }

    bool checkAnswer(const std::string& input) override {
        try {
            int answer = std::stoi(input);
            return answer == correctIndex;
        } catch (...) {
            return false;
        }
    }

    int getPoints() override { return points; }

    std::string getComment() override { return comment; }

    void showCorrect() {
        std::cout << "Правильный ответ: " << options[correctIndex] << std::endl;
    }
};

// ===================== True/False =====================
class TrueFalseQuestion : public IQuestion {
private:
    std::string question;
    bool correctAnswer;
    int points;
    std::string comment;

public:
    TrueFalseQuestion(std::string q, bool correct, int pts, std::string cmt = "")
        : question(q), correctAnswer(correct), points(pts), comment(cmt) {}

    void ask() override {
        std::cout << question << " (0 - Ложь, 1 - Правда): ";
    }

    bool checkAnswer(const std::string& input) override {
        try {
            int answer = std::stoi(input);
            return (answer != 0) == correctAnswer;
        } catch (...) {
            return false;
        }
    }

    int getPoints() override { return points; }

    std::string getComment() override { return comment; }
};

// ===================== Numeric =====================
class NumericQuestion : public IQuestion {
private:
    std::string question;
    int correctAnswer;
    int points;
    std::string comment;

public:
    NumericQuestion(std::string q, int correct, int pts, std::string cmt = "")
        : question(q), correctAnswer(correct), points(pts), comment(cmt) {}

    void ask() override {
        std::cout << question << ": ";
    }

    bool checkAnswer(const std::string& input) override {
        try {
            int answer = std::stoi(input);
            return answer == correctAnswer;
        } catch (...) {
            return false;
        }
    }

    int getPoints() override { return points; }

    std::string getComment() override { return comment; }
};

// ===================== Результат викторины =====================
void showResultComment(int score, int maxScore) {
    double percent = (double)score / maxScore * 100;

    std::cout << "\n=== Вердикт от Простоквашино 📜 ===\n";
    if (percent >= 80) {
        std::cout << "🏆 «Вы — наш новый бухгалтер!» (с) Матроскин.\n";
    } else if (percent >= 50) {
        std::cout << "📸 Шарик доверил бы вам не только фотоаппарат, но и велосипедную доилку. Почти профессионал!\n";
    } else if (percent >= 30) {
        std::cout << "📰 Печкин бы вручил вам газету без рекламы — знак доверия!\n";
    } else {
        std::cout << "«Это ж надо такую лентяйку выдрессировать…» — но ничего! Пересмотри мультфильм\n";
    }
}

// ===================== Викторина =====================
class Quiz {
private:
    std::vector<IQuestion*> questions;
    int score = 0;
    int maxScore = 0;

public:
    void addQuestion(IQuestion* q) {
        if (!q) throw std::invalid_argument("Неверный вопрос");
        questions.push_back(q);
    }

    void run() {
        std::cout << "=== Викторина: Жизнь в простоквашино 🏡 ===" << std::endl;
        score = 0;
        maxScore = 0;

        for (size_t i = 0; i < questions.size(); ++i) {
            auto q = questions[i];
            std::cout << "\nВопрос " << (i + 1) << ":\n";
            q->ask();

            std::string rawInput;
            std::cout << "Ваш ответ (или 'q' для выхода): ";
            std::cin >> rawInput;

            if (rawInput == "q" || rawInput == "Q") {
                std::cout << "Вы вышли из викторины.\n";
                break;
            }

            bool correct = q->checkAnswer(rawInput);

            if (correct) {
                std::cout << "✅ Правильно!\n";
                score += q->getPoints();
            } else {
                std::cout << "❌ Неправильно.\n";
                if (auto mcq = dynamic_cast<MultipleChoiceQuestion*>(q)) {
                    mcq->showCorrect();
                }
            }

            std::string cmt = q->getComment();
            if (!cmt.empty())
                std::cout << "Комментарий: " << cmt << std::endl;

            maxScore += q->getPoints();
            std::cout << "-------------------\n";
        }

        std::cout << "\nВаш результат: " << score << " очков из " << maxScore << "\n";
        showResultComment(score, maxScore);
    }
};

// ===================== Создание вопросов =====================

void createQuiz(Quiz& quiz) {
    // MultipleChoice
    // True/False
    quiz.addQuestion(new TrueFalseQuestion(
        "Дядя Фёдор ушёл из дома в Простоквашино после того, как родители запретили ему держать кота.", true, 1,
        "«Мама, папа! Я уехал жить в деревню. У меня теперь есть кот. Он очень умный и разговаривает…»"
    ));
    
    quiz.addQuestion(new MultipleChoiceQuestion(
        "Как звали кота, с которым Дядя Фёдор уехал из дома?",
        {"Барсик", "Васька", "Матроскин", "Пушок"},
        3, 1,
        "«Фамилия — Матроскин. Звание — кот. Специальность — хозяйственник…»"
    ));

    quiz.addQuestion(new MultipleChoiceQuestion(
        "Почему папа Дяди Фёдора предпочёл маму коту в первом мультфильме?",
        {"Он ее любит", "Она мать его детей", "Они давно знакомы", "Она хорошо готовит"},
        3, 2,
        "«Ну я тебя выбираю. Я с тобой уже давно знаком, а этого кота первый раз вижу»."
    ));

    quiz.addQuestion(new TrueFalseQuestion(
        "Пёс, встретивший Дядю Фёдора и Матроскина на окраине Простоквашино, сразу предложил им свою помощь бесплатно.", false, 2,
        "«Я вас провожу… За небольшое вознаграждение, разумеется: бутерброд с колбасой или без — по желанию!»"
    ));

    quiz.addQuestion(new TrueFalseQuestion(
        "Кот Матроскин считал, что «корова — это не роскошь, а средство передвижения».", true, 2,
        "«Средство производства! Молоко, сметана, творог, прибыль — вот что важно!»"
    ));
    
    
    quiz.addQuestion(new MultipleChoiceQuestion(
        "Как звали корову, которую купили герои для «средства производства»?",
        {"Бурёнка","Зорька", "Мурка", "Рябушка"},
        3, 2,
        "«Надо брать корову. Корова — это не роскошь, а средство производства!»"
    ));
    
    quiz.addQuestion(new MultipleChoiceQuestion(
        "Какое изобретение сделал Шарик для доения Мурки??",
        {"Робота-доильщика из пылесоса", "Автоматическую доильную машину из велосипеда", "Систему «молоко-по-звонку»", "Ничего — он доил вручную и гордился этим"},
        3, 2,
        "«Работает! Молоко капает!»"
    ));
    
    quiz.addQuestion(new TrueFalseQuestion(
        "Шарик и Матроскин с первого дня стали лучшими друзьями и делили даже сметану поровну.", false, 2,
        "«Собаки — не товарищи, а конкуренты!»"
    ));

    
};

// ===================== Главная функция =====================
int main() {
    Quiz quiz;
    createQuiz(quiz);
    quiz.run();
    return 0;
}
