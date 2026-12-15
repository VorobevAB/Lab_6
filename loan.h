#pragma once
#include <QString>
class Loan {
public:
    Loan(int id, int bookId, int readerId, QString issueDate, QString dueDate, QString returnDate)
        : m_id(id), m_bookId(bookId), m_readerId(readerId),
          m_issueDate(issueDate), m_dueDate(dueDate), m_returnDate(returnDate) {}
    int id() const { return m_id; }
    int bookId() const { return m_bookId; }
    int readerId() const { return m_readerId; }
    QString issueDate() const { return m_issueDate; }
    QString dueDate() const { return m_dueDate; }
    QString returnDate() const { return m_returnDate; }
private:
    int m_id, m_bookId, m_readerId;
    QString m_issueDate, m_dueDate, m_returnDate;
};
