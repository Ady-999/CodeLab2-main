#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// AI assistance: GitHub Copilot (https://github.com/features/copilot).
// User prompt: "Inspect the workspace and read the assignment brief thoroughly.
// Implement the full solution from start to finish using everything available in
// VS Code: create and edit files, install dependencies if needed, run commands,
// test thoroughly, and fix any issues until the work is complete and ready to
// submit. Leave only the portal submission itself for me to do."
struct EmissionSource
{
    std::string name;
    std::string unit;
    double annualActivity;
    double factorKgPerUnit;

    double annualEmissionsKg() const
    {
        // The factor and activity must use the same unit, yielding kg CO2e.
        const double emissions = annualActivity * factorKgPerUnit;
        if (!std::isfinite(emissions))
        {
            throw std::overflow_error("An emissions estimate is too large to represent.");
        }
        return emissions;
    }
};

class CO2Calculator
{
public:
    void addSource(const EmissionSource& source)
    {
        sources.push_back(source);
    }

    void displayResults() const
    {
        double totalKg = 0.0;

        std::cout << "\nAnnual emissions by source\n"
                  << std::left << std::setw(22) << "Source"
                  << std::right << std::setw(16) << "Activity"
                  << std::setw(16) << "Factor"
                  << std::setw(18) << "kg CO2e/year\n";
        std::cout << std::string(72, '-') << '\n';

        for (const EmissionSource& source : sources)
        {
            const double emissions = source.annualEmissionsKg();
            if (!std::isfinite(totalKg + emissions))
            {
                throw std::overflow_error("The total emissions estimate is too large to represent.");
            }
            totalKg += emissions;

            std::cout << std::left << std::setw(22) << source.name
                      << std::right << std::setw(10) << source.annualActivity
                      << ' ' << std::left << std::setw(5) << source.unit
                      << std::right << std::setw(10) << source.factorKgPerUnit
                      << std::setw(18) << emissions << '\n';
        }

        std::cout << std::string(72, '-') << '\n'
                  << "Estimated total: " << std::fixed << std::setprecision(2)
                  << totalKg << " kg CO2e per year ("
                  << totalKg / 1000.0 << " tonnes)\n";
        std::cout << "These are estimates based on the emission factors you entered.\n";
    }

private:
    std::vector<EmissionSource> sources;
};

std::string readNonEmptyLine(const std::string& prompt)
{
    std::string value;

    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, value))
        {
            throw std::runtime_error("Input ended before the calculator was complete.");
        }

        if (value.find_first_not_of(" \t") != std::string::npos)
        {
            return value;
        }

        std::cout << "Please enter a value that is not blank.\n";
    }
}

double readNonNegativeNumber(const std::string& prompt)
{
    std::string input;

    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, input))
        {
            throw std::runtime_error("Input ended before the calculator was complete.");
        }

        try
        {
            std::size_t parsedCharacters = 0;
            const double value = std::stod(input, &parsedCharacters);
            if (parsedCharacters == input.size() && std::isfinite(value) && value >= 0.0)
            {
                return value;
            }
        }
        catch (const std::invalid_argument&)
        {
        }
        catch (const std::out_of_range&)
        {
        }

        std::cout << "Enter a valid number greater than or equal to zero.\n";
    }
}

int readSourceCount()
{
    std::string input;

    while (true)
    {
        std::cout << "How many activity sources would you like to include (1-10)? ";
        if (!std::getline(std::cin, input))
        {
            throw std::runtime_error("Input ended before the calculator was complete.");
        }

        try
        {
            std::size_t parsedCharacters = 0;
            const int count = std::stoi(input, &parsedCharacters);
            if (parsedCharacters == input.size() && count >= 1 && count <= 10)
            {
                return count;
            }
        }
        catch (const std::invalid_argument&)
        {
        }
        catch (const std::out_of_range&)
        {
        }

        std::cout << "Choose a whole number from 1 to 10.\n";
    }
}

int main()
{
    try
    {
        std::cout << "CO2e Calculator\n"
                  << "Enter activity and a matching emission factor for each source.\n"
                  << "The factor must be in kg CO2e per activity unit.\n\n";

        CO2Calculator calculator;
        const int sourceCount = readSourceCount();

        for (int index = 0; index < sourceCount; ++index)
        {
            std::cout << "\nSource " << index + 1 << " of " << sourceCount << '\n';
            EmissionSource source{
                readNonEmptyLine("Source name: "),
                readNonEmptyLine("Activity unit (for example kWh or km): "),
                readNonNegativeNumber("Annual activity amount: "),
                readNonNegativeNumber("Emission factor (kg CO2e per unit): ")
            };
            calculator.addSource(source);
        }

        calculator.displayResults();
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Calculator error: " << error.what() << '\n';
        return 1;
    }
}
