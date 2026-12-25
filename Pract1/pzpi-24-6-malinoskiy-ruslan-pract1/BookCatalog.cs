using Library.Exceptions;
using Library.Models;
using Microsoft.Data.Sqlite;

namespace Library.Data;

/// <summary>
/// Каталог книг бібліотеки.
/// </summary>
public sealed class BookCatalog
{
    private const int MinTitleLength = 2;

    private readonly string _connectionString;

    public BookCatalog(string connectionString)
    {
        _connectionString = connectionString;
    }

    /// <summary>
    /// Повертає книгу за ідентифікатором.
    /// </summary>
    /// <param name="id">Ідентифікатор книги.</param>
    /// <returns>Знайдена книга.</returns>
    /// <exception cref="BookNotFoundException">Книгу не знайдено.</exception>
    public async Task<Book> GetBookAsync(int id)
    {
        await using var connection = new SqliteConnection(_connectionString);
        await connection.OpenAsync();

        await using var command = connection.CreateCommand();
        command.CommandText = "SELECT id, title FROM books WHERE id = $id";
        command.Parameters.AddWithValue("$id", id);

        await using var reader = await command.ExecuteReaderAsync();

        if (!await reader.ReadAsync())
        {
            throw BookNotFoundException.WithId(id);
        }

        return new Book(reader.GetInt32(0), reader.GetString(1));
    }

    public async Task ChangeTitleAsync(int id, string title)
    {
        ArgumentNullException.ThrowIfNull(title);

        if (title.Length < MinTitleLength)
        {
            throw new ArgumentException("Назва занадто коротка", nameof(title));
        }

        await using var connection = new SqliteConnection(_connectionString);
        await connection.OpenAsync();

        await using var command = connection.CreateCommand();
        command.CommandText = "UPDATE books SET title = $title WHERE id = $id";
        command.Parameters.AddWithValue("$title", title);
        command.Parameters.AddWithValue("$id", id);
        await command.ExecuteNonQueryAsync();
    }
}