// Guess the Number (C#, .NET 8+, no external packages)
// Run: dotnet run
const int Max = 100;
const int MaxAttempts = 7;
var rng = new Random();

do
{
    int secret = rng.Next(1, Max + 1);
    bool won = false;

    Console.WriteLine($"\nI picked a number from 1 to {Max}. You have {MaxAttempts} attempts.");

    for (int attempt = 1; attempt <= MaxAttempts && !won; attempt++)
    {
        Console.Write($"Attempt {attempt}/{MaxAttempts}: ");
        string? line = Console.ReadLine();
        if (line is null) return;

        if (!int.TryParse(line, out int guess))
        {
            Console.WriteLine("Please enter a whole number.");
            attempt--; // a typo does not cost an attempt
            continue;
        }

        if (guess < secret) Console.WriteLine("Too low.");
        else if (guess > secret) Console.WriteLine("Too high.");
        else
        {
            won = true;
            Console.WriteLine($"You got it in {attempt} attempt(s)!");
        }
    }

    if (!won) Console.WriteLine($"Out of attempts. The number was {secret}.");

    Console.Write("Play again? (y/n): ");
} while (string.Equals(Console.ReadLine()?.Trim(), "y", StringComparison.OrdinalIgnoreCase));
