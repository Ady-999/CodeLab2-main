#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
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
class Book
{
public:
    Book(std::string bookTitle, std::string bookAuthor, int pageCount,
         std::string bookId, bool isAvailable)
        : title(std::move(bookTitle)),
          author(std::move(bookAuthor)),
          pages(pageCount),
          id(std::move(bookId)),
          available(isAvailable)
    {
    }

    const std::string& getTitle() const { return title; }
    const std::string& getAuthor() const { return author; }
    const std::string& getId() const { return id; }
    int getPages() const { return pages; }
    bool isAvailable() const { return available; }
    void setAvailable(bool value) { available = value; }

private:
    std::string title;
    std::string author;
    int pages;
    std::string id;
    bool available;

    friend class BookManager;
};

bool isSafeCsvField(const std::string& value)
{
    return !value.empty() &&
           value.find_first_of(",\r\n") == std::string::npos &&
           value.find_first_not_of(" \t") != std::string::npos;
}

class BookManager
{
public:
    explicit BookManager(std::string fileName) : dataFile(std::move(fileName))
    {
        load();
    }

    void listBooks() const
    {
        if (books.empty())
        {
            std::cout << "No books are recorded.\n";
            return;
        }

        std::cout << "\n"
                  << std::left << std::setw(8) << "ID"
                  << std::setw(34) << "Title"
                  << std::setw(25) << "Author"
                  << std::right << std::setw(8) << "Pages"
                  << "  Status\n";
        std::cout << std::string(88, '-') << '\n';
        for (const Book& book : books)
        {
            printBook(book);
        }
    }

    void findBook(const std::string& id) const
    {
        const Book* book = findById(id);
        if (book == nullptr)
        {
            std::cout << "No book has ID " << id << ".\n";
            return;
        }
        printBook(*book);
    }

    void addBook(Book book)
    {
        if (findById(book.id) != nullptr)
        {
            throw std::invalid_argument("A book with that ID already exists.");
        }
        books.push_back(std::move(book));
        save();
        std::cout << "Book added and saved.\n";
    }

    bool hasBookId(const std::string& id) const
    {
        return findById(id) != nullptr;
    }

    void updateBook(const std::string& id, const std::string& title,
                    const std::string& author, int pages)
    {
        Book* book = findById(id);
        if (book == nullptr)
        {
            std::cout << "No book has ID " << id << ".\n";
            return;
        }
        if (!isSafeCsvField(title) || !isSafeCsvField(author) || pages <= 0)
        {
            throw std::invalid_argument("Book details are not valid for the supplied CSV format.");
        }

        book->title = title;
        book->author = author;
        book->pages = pages;
        save();
        std::cout << "Book details updated and saved.\n";
    }

    void deleteBook(const std::string& id)
    {
        const auto book = std::find_if(books.begin(), books.end(),
            [&id](const Book& candidate) { return candidate.id == id; });
        if (book == books.end())
        {
            std::cout << "No book has ID " << id << ".\n";
            return;
        }

        books.erase(book);
        save();
        std::cout << "Book deleted and saved.\n";
    }

    void changeAvailability(const std::string& id, bool available)
    {
        Book* book = findById(id);
        if (book == nullptr)
        {
            std::cout << "No book has ID " << id << ".\n";
            return;
        }
        if (book->available == available)
        {
            std::cout << "That book is already marked "
                      << (available ? "available.\n" : "on loan.\n");
            return;
        }

        book->setAvailable(available);
        save();
        std::cout << "Book status updated and saved.\n";
    }

    void sortByTitle(bool ascending)
    {
        std::sort(books.begin(), books.end(),
            [ascending](const Book& left, const Book& right)
            {
                return ascending
                    ? left.getTitle() < right.getTitle()
                    : left.getTitle() > right.getTitle();
            });
        listBooks();
    }

    void save() const
    {
        // The supplied data format is unquoted CSV; commas in fields are rejected.
        std::ofstream output(dataFile, std::ios::trunc);
        if (!output)
        {
            throw std::runtime_error("Could not open '" + dataFile + "' for writing.");
        }

        for (const Book& book : books)
        {
            output << book.title << ',' << book.author << ',' << book.pages << ','
                   << book.id << ',' << (book.available ? "true" : "false") << '\n';
        }
        output.flush();
        if (!output)
        {
            throw std::runtime_error("Could not finish saving '" + dataFile + "'.");
        }
    }

private:
    std::string dataFile;
    std::vector<Book> books;

    void load()
    {
        std::ifstream input(dataFile);
        if (!input)
        {
            throw std::runtime_error("Could not open '" + dataFile +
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

            // The five supplied fields require exactly four separators.
            if (std::count(line.begin(), line.end(), ',') != 4)
            {
                throw std::runtime_error("Invalid CSV record on line " +
                                         std::to_string(lineNumber) + ".");
            }

            std::istringstream row(line);
            std::string title;
            std::string author;
            std::string pagesText;
            std::string id;
            std::string availableText;
            std::string extra;

            if (!std::getline(row, title, ',') ||
                !std::getline(row, author, ',') ||
                !std::getline(row, pagesText, ',') ||
                !std::getline(row, id, ',') ||
                !std::getline(row, availableText, ',') ||
                std::getline(row, extra, ','))
            {
                throw std::runtime_error("Invalid CSV record on line " +
                                         std::to_string(lineNumber) + ".");
            }

            int pages = 0;
            try
            {
                std::size_t parsedCharacters = 0;
                pages = std::stoi(pagesText, &parsedCharacters);
                if (parsedCharacters != pagesText.size() || pages <= 0)
                {
                    throw std::invalid_argument("invalid page count");
                }
            }
            catch (const std::exception&)
            {
                throw std::runtime_error("Invalid page count on line " +
                                         std::to_string(lineNumber) + ".");
            }

            if (!isSafeCsvField(title) || !isSafeCsvField(author) ||
                !isSafeCsvField(id) ||
                (availableText != "true" && availableText != "false"))
            {
                throw std::runtime_error("Invalid field value on line " +
                                         std::to_string(lineNumber) + ".");
            }
            if (findById(id) != nullptr)
            {
                throw std::runtime_error("Duplicate book ID on line " +
                                         std::to_string(lineNumber) + ".");
            }

            books.emplace_back(title, author, pages, id, availableText == "true");
        }

        if (input.bad())
        {
            throw std::runtime_error("An error occurred while reading '" + dataFile + "'.");
        }
    }

    Book* findById(const std::string& id)
    {
        const auto book = std::find_if(books.begin(), books.end(),
            [&id](const Book& candidate) { return candidate.id == id; });
        return book == books.end() ? nullptr : &*book;
    }

    const Book* findById(const std::string& id) const
    {
        const auto book = std::find_if(books.begin(), books.end(),
            [&id](const Book& candidate) { return candidate.id == id; });
        return book == books.end() ? nullptr : &*book;
    }

    static void printBook(const Book& book)
    {
        std::cout << std::left << std::setw(8) << book.id
                  << std::setw(34) << book.title
                  << std::setw(25) << book.author
                  << std::right << std::setw(8) << book.pages << "  "
                  << (book.available ? "Available" : "On loan") << '\n';
    }
};

std::string readLine(const std::string& prompt)
{
    std::string value;
    std::cout << prompt;
    if (!std::getline(std::cin, value))
    {
        throw std::runtime_error("Input ended unexpectedly.");
    }
    return value;
}

std::string readCsvField(const std::string& prompt, const std::string& fieldName)
{
    while (true)
    {
        const std::string value = readLine(prompt);
        if (isSafeCsvField(value))
        {
            return value;
        }
        std::cout << "Enter a non-blank " << fieldName << " without commas.\n";
    }
}

int readMenuChoice()
{
    const std::string input = readLine(
        "\n1. View all books\n"
        "2. Find book by ID\n"
        "3. Add a book\n"
        "4. Delete a book\n"
        "5. Mark book as borrowed/returned\n"
        "6. Sort by title\n"
        "7. Update book details\n"
        "0. Quit\n"
        "Choose an option: ");

    try
    {
        std::size_t parsedCharacters = 0;
        const int choice = std::stoi(input, &parsedCharacters);
        if (parsedCharacters == input.size() && choice >= 0 && choice <= 7)
        {
            return choice;
        }
    }
    catch (const std::exception&)
    {
    }

    std::cout << "Choose a whole number from 0 to 7.\n";
    return -1;
}

int readPositiveInteger(const std::string& prompt)
{
    while (true)
    {
        const std::string input = readLine(prompt);
        try
        {
            std::size_t parsedCharacters = 0;
            const int value = std::stoi(input, &parsedCharacters);
            if (parsedCharacters == input.size() && value > 0)
            {
                return value;
            }
        }
        catch (const std::exception&)
        {
        }
        std::cout << "Enter a positive whole number.\n";
    }
}

bool readYesNo(const std::string& prompt)
{
    while (true)
    {
        const std::string input = readLine(prompt);
        if (input == "y" || input == "Y")
        {
            return true;
        }
        if (input == "n" || input == "N")
        {
            return false;
        }
        std::cout << "Enter Y or N.\n";
    }
}

Book readNewBook(const BookManager& manager)
{
    const std::string title = readCsvField(
        "Title (commas are not supported by this CSV format): ", "title");
    const std::string author = readCsvField(
        "Author (commas are not supported by this CSV format): ", "author");
    const int pages = readPositiveInteger("Number of pages: ");
    std::string id;

    while (true)
    {
        id = readLine("Book ID: ");
        if (!id.empty() && id.find_first_of(",\r\n") == std::string::npos &&
            id.find_first_not_of(" \t") != std::string::npos)
        {
            if (manager.hasBookId(id))
            {
                std::cout << "That book ID is already in use.\n";
                continue;
            }
            break;
        }
        std::cout << "Enter a non-blank ID without commas.\n";
    }

    return Book(title, author, pages, id, true);
}

int main()
{
    try
    {
        BookManager manager("bookData.txt");
        bool running = true;

        while (running)
        {
            switch (readMenuChoice())
            {
            case 0:
                std::cout << "Goodbye!\n";
                running = false;
                break;
            case 1:
                manager.listBooks();
                break;
            case 2:
                manager.findBook(readLine("Book ID: "));
                break;
            case 3:
                manager.addBook(readNewBook(manager));
                break;
            case 4:
                manager.deleteBook(readLine("Book ID to delete: "));
                break;
            case 5:
            {
                const std::string id = readLine("Book ID: ");
                const bool available = readYesNo("Is the book available? (Y/N): ");
                manager.changeAvailability(id, available);
                break;
            }
            case 6:
            {
                const bool ascending = readYesNo("Sort A-Z? (Y for A-Z, N for Z-A): ");
                manager.sortByTitle(ascending);
                break;
            }
            case 7:
            {
                const std::string id = readLine("Book ID to update: ");
                const std::string title = readCsvField(
                    "New title (commas are not supported by this CSV format): ", "title");
                const std::string author = readCsvField(
                    "New author (commas are not supported by this CSV format): ", "author");
                const int pages = readPositiveInteger("New number of pages: ");
                manager.updateBook(id, title, author, pages);
                break;
            }
            default:
                break;
            }
        }
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Book manager error: " << error.what() << '\n';
        return 1;
    }
}
