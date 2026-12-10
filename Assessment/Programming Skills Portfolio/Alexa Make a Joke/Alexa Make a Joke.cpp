#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

// AI assistance: GitHub Copilot (https://github.com/features/copilot).
// User prompt: "Inspect the workspace and read the assignment brief thoroughly.
// Implement the full solution from start to finish using everything available in
// VS Code: create and edit files, install dependencies if needed, run commands,
// test thoroughly, and fix any issues until the work is complete and ready to
// submit. Leave only the portal submission itself for me to do."
// Follow-up prompt: "Verify that all three C++ projects (CO2 Calculator, Alexa
// Make a Joke, and Book Manager) compile cleanly and match the requirements and
// data files in the workspace without leaving stray build artifacts (.exe, temp
// files, or unwanted changes to starter data)."
struct Joke
{
    std::string setup;
    std::string punchline;
};

class JokeTeller
{
public:
    explicit JokeTeller(const std::string& fileName)
    {
        loadJokes(fileName);
        reshuffle();
    }

    void showNextJoke()
    {
        if (nextIndex == jokes.size())
        {
            reshuffle();
        }

        currentJoke = order[nextIndex++];
        hasCurrentJoke = true;
        punchlineShown = false;
        std::cout << "\n" << jokes[currentJoke].setup << "\n";
    }

    void showPunchline()
    {
        if (!hasCurrentJoke)
        {
            std::cout << "Choose Next Joke before asking for a punchline.\n";
            return;
        }

        if (punchlineShown)
        {
            std::cout << "The punchline is already showing: "
                      << jokes[currentJoke].punchline << '\n';
            return;
        }

        std::cout << jokes[currentJoke].punchline << '\n';
        punchlineShown = true;
    }

private:
    std::vector<Joke> jokes;
    std::vector<std::size_t> order;
    std::size_t nextIndex = 0;
    std::size_t currentJoke = 0;
    bool hasCurrentJoke = false;
    bool punchlineShown = false;
    std::mt19937 randomEngine{std::random_device{}()};

    void loadJokes(const std::string& fileName)
    {
        std::ifstream input(fileName);
        if (!input)
        {
            throw std::runtime_error("Could not open '" + fileName +
                                     "'. Run the program from its data-file folder.");
        }

        std::string line;
        std::size_t lineNumber = 0;
        while (std::getline(input, line))
        {
            ++lineNumber;
            if (line.empty())
            {
                continue;
            }

            // The supplied format joins the setup and punchline at the first '?'.
            const std::size_t separator = line.find('?');
            if (separator == std::string::npos || separator + 1 == line.size())
            {
                throw std::runtime_error("Invalid joke format on line " +
                                         std::to_string(lineNumber) +
                                         ": expected a setup ending in '?' and a punchline.");
            }

            jokes.push_back({line.substr(0, separator + 1), line.substr(separator + 1)});
        }

        if (input.bad())
        {
            throw std::runtime_error("An error occurred while reading '" + fileName + "'.");
        }
        if (jokes.empty())
        {
            throw std::runtime_error("No jokes were found in '" + fileName + "'.");
        }
    }

    void reshuffle()
    {
        // Shuffle indexes so each joke is shown once before a new cycle.
        order.resize(jokes.size());
        for (std::size_t index = 0; index < order.size(); ++index)
        {
            order[index] = index;
        }
        std::shuffle(order.begin(), order.end(), randomEngine);
        nextIndex = 0;
    }
};

char readChoice()
{
    std::string input;
    while (true)
    {
        std::cout << "\n[N]ext joke (or 'Alexa, tell me a joke')  [P]unchline  [Q]uit: ";
        if (!std::getline(std::cin, input))
        {
            return 'q';
        }

        std::transform(input.begin(), input.end(), input.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        if (input == "alexa, tell me a joke")
        {
            return 'n';
        }
        if (input.size() == 1)
        {
            const char choice = input.front();
            if (choice == 'n' || choice == 'p' || choice == 'q')
            {
                return choice;
            }
        }
        std::cout << "Please enter N, P, Q, or 'Alexa, tell me a joke'.\n";
    }
}

int main()
{
    try
    {
        JokeTeller assistant("randomJokes.txt");
        std::cout << "Alexa, tell me a joke!\n";

        bool running = true;
        while (running)
        {
            switch (readChoice())
            {
            case 'n':
                assistant.showNextJoke();
                break;
            case 'p':
                assistant.showPunchline();
                break;
            case 'q':
                running = false;
                break;
            }
        }
        std::cout << "Goodbye!\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Joke assistant error: " << error.what() << '\n';
        return 1;
    }
}
