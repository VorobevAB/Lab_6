#pragma once
#include <QString>
class Genre {
public:
    Genre(int id, QString name) : m_id(id), m_name(name) {}
    int id() const { return m_id; }
    QString name() const { return m_name; }
private:
    int m_id;
    QString m_name;
};
