#pragma once

#include <QMainWindow>
#include <QList>
#include <QStringList>

class QComboBox;
class QLabel;
class QPushButton;
class QSqlTableModel;
class QTableView;
class QTabWidget;
class QTableWidget;

#include "db.h"

class Window : public QMainWindow {
public:
    Window();

private:
    Db m_db;
    bool m_modelsReady = false;

    QTabWidget *m_tabs = nullptr;
    QLabel *m_status = nullptr;
    QPushButton *m_connectButton = nullptr;

    QList<QTableView*> m_views;
    QList<QSqlTableModel*> m_models;

    QComboBox *m_queryBox = nullptr;
    QPushButton *m_runQueryButton = nullptr;
    QTableWidget *m_queryTable = nullptr;
    QStringList m_queries;

    QWidget *createTablePage(const QString &title, int tableIndex);
    QWidget *createQueryPage();
    void connectDatabase();
    void setupModels();
    void addRecord(int tableIndex);
    void deleteRecord(int tableIndex);
    void saveChanges(int tableIndex);
    void cancelChanges(int tableIndex);
    void executeQuery();
    void setStatus(const QString &text);
};
