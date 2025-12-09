
#include <iostream>
#include <cmath>

class Player 
{

private:
    std::string** Players;      // Двумерный динамический массив
    int* PlayerScores;          // Указатель на массив очков игроков
    float* TeamRating;          // Указатель на рейтинг команды (float)
    std::string* TeamName;      // Указатель на название команды
    int NumPlayers;
    const int NameColumns = 5;  // делаю константой, чтобы изменять только в одном месте. Пока и так сойдет =)

public:
    // Конструктор
    Player(int PlayersCount, const std::string& Name = "DefaultTeam", float Rating = 0.0f) : NumPlayers(PlayersCount) 
    {
       // Создаю двумерный массив имен
        Players = new std::string* [NumPlayers];
        for (int i = 0; i < NumPlayers; i++) 
        {
            Players[i] = new std::string[NameColumns];
        }

        // Создаю дополнительные данные через указатели
        PlayerScores = new int[NumPlayers];
        for (int i = 0; i < NumPlayers; i++) 
        {
            PlayerScores[i] = 0;
        }

        TeamRating = new float(Rating);
        TeamName = new std::string(Name);
    }

    // Создаю конструктор глубокого копирования
    Player(const Player& other) : NumPlayers(other.NumPlayers) 
    {
        // Копирование двумерного массива
        Players = new std::string* [NumPlayers];
        for (int i = 0; i < NumPlayers; i++) 
        {
            Players[i] = new std::string[NameColumns];
            for (int j = 0; j < NameColumns; j++) 
            {
                Players[i][j] = other.Players[i][j];
            }
        }

        // Глубокое копирование дополнительных данных
        PlayerScores = new int[NumPlayers];
        for (int i = 0; i < NumPlayers; i++) 
        {
            PlayerScores[i] = other.PlayerScores[i];
        }

        TeamRating = new float(*other.TeamRating); // не ставлю дополнительные скобки как в уроке, вроде в данном случае не обязательны (особенности стиля) -\('.')/-
        TeamName = new std::string(*other.TeamName);//
    }

    // Создаю оператор присваивания
    Player& operator=(const Player& other) 
    {
        if (this != &other) 
        {
            // Освобождаю старую память ипользую ручжной способ. Но в рабочем коде использовала бы выделение метода очистки, чтобы не дублировать код в деструкторе.
            for (int i = 0; i < NumPlayers; i++) 
            {
                delete[] Players[i];
            }
            delete[] Players;
            delete[] PlayerScores;
            delete TeamRating;
            delete TeamName;

            // Копирую данные
            NumPlayers = other.NumPlayers;

            Players = new std::string* [NumPlayers];
            for (int i = 0; i < NumPlayers; i++) 
            {
                Players[i] = new std::string[NameColumns];
                for (int j = 0; j < NameColumns; j++) 
                {
                    Players[i][j] = other.Players[i][j];
                }
            }

            PlayerScores = new int[NumPlayers];
            for (int i = 0; i < NumPlayers; i++) 
            {
                PlayerScores[i] = other.PlayerScores[i];
            }

            TeamRating = new float(*other.TeamRating);
            TeamName = new std::string(*other.TeamName);
        }
        return *this;
    }

    // Теперь Деструктор
    ~Player() 
    {
        for (int i = 0; i < NumPlayers; i++) 
        {
            delete[] Players[i];
        }
        delete[] Players;
        delete[] PlayerScores;
        delete TeamRating;
        delete TeamName;
    }

    // Устанавливаю имя игрока
    void SetName(int playerIndex, const std::string& name, int score = 0) 
    {
        if (playerIndex >= 0 && playerIndex < NumPlayers) 
        {
            for (int i = 0; i < NameColumns && i < name.length(); i++) 
            {
                Players[playerIndex][i] = name[i];
            }

            PlayerScores[playerIndex] = score;
        }
    }

    // Получаю имя игрока
    std::string GetName(int playerIndex) const 
    {
        std::string name;
        if (playerIndex >= 0 && playerIndex < NumPlayers)
        {
            for (int i = 0; i < NameColumns; i++) 
            {
                if (!Players[playerIndex][i].empty()) 
                {
                    name += Players[playerIndex][i];
                }
            }
        }
        return name;
    }

    // Дополнительные методы для работы с указателями
    void SetTeamName(const std::string& name) 
    {
        *TeamName = name;
    }

    void SetTeamRating(float rating) 
    {
        *TeamRating = rating;
    }

    void SetPlayerScore(int index, int score) 
    {
        if (index >= 0 && index < NumPlayers) 
        {
            PlayerScores[index] = score;
        }
    }

    float GetTeamRating() const 
    {
        return *TeamRating;
    }

    // Метод для демонстрации работы
    void PrintInfo() const 
    {
        std::cout << "Team: " << *TeamName << " (Rating: " << *TeamRating << ")\n";
        for (int i = 0; i < NumPlayers; i++) 
        {
            std::cout << "  Player " << i << ": " << GetName(i)
            << " - Score: " << PlayerScores[i] << std::endl;
        }
    }
};

// Тест
int main() 
{
    // Создаем команду
    Player team1(3, "Red Team", 7.8f);
    team1.SetName(0, "Ada", 100);
    team1.SetName(1, "Biba", 85);
    team1.SetName(2, "Boba", 92);

    std::cout << "Original team:" << std::endl;
    team1.PrintInfo();

    // Глубокое копирование
    Player team2 = team1;
    team2.SetTeamName("Blue Team");
    team2.SetTeamRating(6.2f);
    team2.SetPlayerScore(1, 95);
    team2.SetName(2, "Cool", 88);

    std::cout << "\nCopied team (modified):" << std::endl;
    team2.PrintInfo();

    std::cout << "\nOriginal team (unchanged):" << std::endl;
    team1.PrintInfo();

    return 0;

    // Код наконец-то работает, хотя не так как я хотела изначально =)
}

