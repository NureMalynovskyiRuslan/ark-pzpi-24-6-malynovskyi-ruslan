namespace Library.Exceptions;

/// <summary>
/// Виняток: книгу не знайдено.
/// </summary>
public sealed class BookNotFoundException : Exception
{
    private BookNotFoundException(string message)
        : base(message)
    {
    }

    public static BookNotFoundException WithId(int id) =>
        new($"Книгу з id={id} не знайдено");
}