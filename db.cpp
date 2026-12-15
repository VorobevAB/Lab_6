#include "db.h"
#include <QSqlError>

Db::Db() {
    m_db = QSqlDatabase::addDatabase("QPSQL");
    m_db.setHostName("localhost");
    m_db.setPort(5432);
    m_db.setDatabaseName("library");
    m_db.setUserName("postgres");
}

bool Db::open(const QString &password) {
    m_db.setPassword(password);
    return m_db.open();
}

QString Db::error() const {
    return m_db.lastError().text();
}
