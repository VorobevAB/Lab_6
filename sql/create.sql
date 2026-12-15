BEGIN;

CREATE TABLE authors (
    id SERIAL PRIMARY KEY,
    name VARCHAR(150) NOT NULL
);

CREATE TABLE genres (
    id SERIAL PRIMARY KEY,
    name VARCHAR(80) NOT NULL UNIQUE
);

CREATE TABLE books (
    id SERIAL PRIMARY KEY,
    title VARCHAR(200) NOT NULL,
    author_id INT NOT NULL REFERENCES authors(id),
    genre_id INT NOT NULL REFERENCES genres(id),
    year INT NOT NULL,
    copies INT NOT NULL DEFAULT 0 CHECK (copies >= 0)
);

CREATE TABLE readers (
    id SERIAL PRIMARY KEY,
    name VARCHAR(150) NOT NULL,
    phone VARCHAR(30)
);

CREATE TABLE loans (
    id SERIAL PRIMARY KEY,
    book_id INT NOT NULL REFERENCES books(id),
    reader_id INT NOT NULL REFERENCES readers(id),
    issue_date DATE NOT NULL DEFAULT CURRENT_DATE,
    due_date DATE NOT NULL,
    return_date DATE
);

INSERT INTO authors(name) VALUES
('Михаил Булгаков'),
('Фёдор Достоевский'),
('Лев Толстой'),
('Александр Пушкин'),
('Николай Гоголь'),
('Иван Тургенев'),
('Антон Чехов'),
('Александр Грин'),
('Аркадий и Борис Стругацкие'),
('Рэй Брэдбери');

INSERT INTO genres(name) VALUES
('Роман'),
('Классика'),
('Фантастика'),
('Детектив'),
('Поэзия'),
('Приключения'),
('Драма'),
('Научная фантастика'),
('Исторический роман'),
('Повесть');

INSERT INTO readers(name, phone) VALUES
('Иван Иванов', '111-111'),
('Анна Петрова', '222-222'),
('Пётр Смирнов', '333-333'),
('Мария Соколова', '444-444'),
('Дмитрий Волков', '555-555'),
('Елена Козлова', '666-666'),
('Сергей Морозов', '777-777'),
('Ольга Новикова', '888-888'),
('Алексей Фёдоров', '999-999'),
('Наталья Павлова', '000-000');

INSERT INTO books(title, author_id, genre_id, year, copies) VALUES
('Мастер и Маргарита', 1, 1, 1967, 4),
('Преступление и наказание', 2, 2, 1866, 3),
('Война и мир', 3, 2, 1869, 5),
('Евгений Онегин', 4, 5, 1833, 4),
('Мёртвые души', 5, 1, 1842, 3),
('Отцы и дети', 6, 1, 1862, 3),
('Вишнёвый сад', 7, 7, 1904, 2),
('Алые паруса', 8, 6, 1923, 4),
('Пикник на обочине', 9, 8, 1972, 3),
('451 градус по Фаренгейту', 10, 8, 1953, 2);

INSERT INTO loans(book_id, reader_id, issue_date, due_date, return_date) VALUES
(1, 1, CURRENT_DATE - 60, CURRENT_DATE - 46, CURRENT_DATE - 50),
(2, 2, CURRENT_DATE - 30, CURRENT_DATE - 16, CURRENT_DATE - 20),
(3, 3, CURRENT_DATE - 15, CURRENT_DATE - 1, NULL),
(4, 4, CURRENT_DATE - 5, CURRENT_DATE + 9, NULL),
(5, 5, CURRENT_DATE - 2, CURRENT_DATE + 12, NULL);

COMMIT
