using System.Net;
using Library.Data;
using Library.Exceptions;

var builder = WebApplication.CreateBuilder(args);
var app = builder.Build();

var catalog = new BookCatalog("Data Source=library.db");

app.MapGet("/book", async (int id) =>
{
    try
    {
        var book = await catalog.GetBookAsync(id);
        var title = WebUtility.HtmlEncode(book.Title);

        return Results.Content($"<h1>{title}</h1>", "text/html; charset=utf-8");
    }
    catch (BookNotFoundException ex)
    {
        return Results.NotFound(ex.Message);
    }
});

app.Run();