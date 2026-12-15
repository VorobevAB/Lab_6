-- 1. Книги, авторы и жанры (INNER JOIN)
SELECT b.id, b.title, a.name AS author, g.name AS genre, b.year, b.copies
FROM books b
INNER JOIN authors a ON a.id = b.author_id
INNER JOIN genres g ON g.id = b.genre_id
ORDER BY b.title;

-- 2. Новые книги (WHERE, ORDER BY, LIMIT) 
SELECT b.title, a.name AS author, b.year
FROM books b JOIN authors a ON a.id = b.author_id
WHERE b.year >= 1900
ORDER BY b.year DESC
LIMIT 5;

-- 3. Книги с тремя и более экземплярами (WHERE)
SELECT title, year, copies
FROM books
WHERE copies >= 3
ORDER BY copies DESC, title;

-- 4. Количество книг каждого автора (LEFT JOIN, COUNT, GROUP BY)
SELECT a.name AS author, COUNT(b.id) AS books_count
FROM authors a LEFT JOIN books b ON b.author_id = a.id
GROUP BY a.id, a.name
ORDER BY a.name;

-- 5. Список читателей (ORDER BY)
SELECT id, name, phone
FROM readers
ORDER BY name;

-- 6. Активные выдачи (JOIN, WHERE) 
SELECT l.id, r.name AS reader, b.title AS book, l.issue_date, l.due_date
FROM loans l
JOIN readers r ON r.id = l.reader_id
JOIN books b ON b.id = l.book_id
WHERE l.return_date IS NULL
ORDER BY l.due_date;

-- 7. Количество книг по жанрам (LEFT JOIN, COUNT, GROUP BY) 
SELECT g.name AS genre, COUNT(b.id) AS books_count
FROM genres g LEFT JOIN books b ON b.genre_id = g.id
GROUP BY g.id, g.name
ORDER BY g.name;

-- 8. Жанры с несколькими книгами (HAVING)
SELECT g.name AS genre, COUNT(b.id) AS books_count
FROM genres g JOIN books b ON b.genre_id = g.id
GROUP BY g.id, g.name
HAVING COUNT(b.id) > 1
ORDER BY g.name;

-- 9. Количество выдач каждой книги (LEFT JOIN, COUNT, GROUP BY) 
SELECT b.title AS book, COUNT(l.id) AS loan_count
FROM books b LEFT JOIN loans l ON l.book_id = b.id
GROUP BY b.id, b.title
ORDER BY loan_count DESC, b.title;

-- 10. Просроченные невозвращённые книги (JOIN, WHERE)
SELECT r.name AS reader, b.title AS book, l.due_date
FROM loans l
JOIN readers r ON r.id = l.reader_id
JOIN books b ON b.id = l.book_id
WHERE l.return_date IS NULL AND l.due_date < CURRENT_DATE
ORDER BY l.due_date;
