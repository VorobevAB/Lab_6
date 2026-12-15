#pragma once
#include <QString>

class Book {
public:
    Book(int id, QString title, int authorId, int genreId, int year, int copies)
        : m_id(id), m_title(title), m_authorId(authorId), m_genreId(genreId),
          m_year(year), m_copies(copies) {}
    int id() const { return m_id; }
    QString title() const { return m_title; }
    int authorId() const { return m_authorId; }
    int genreId() const { return m_genreId; }
    int year() const { return m_year; }
    int copies() const { return m_copies; }
private:
    int m_id;
    QString m_title;
    int m_authorId;
    int m_genreId;
    int m_year;
    int m_copies;
};
