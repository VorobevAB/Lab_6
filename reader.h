#pragma once
#include <QString>
class Reader {
public:
    Reader(int id, QString name, QString phone)
        : m_id(id), m_name(name), m_phone(phone) {}
    int id() const { return m_id; }
    QString name() const { return m_name; }
    QString phone() const { return m_phone; }
private:
    int m_id;
    QString m_name;
    QString m_phone;
};
