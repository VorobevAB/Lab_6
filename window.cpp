#include "window.h"

#include <QComboBox>
#include <QDate>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QModelIndex>
#include <QItemSelectionModel>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlRelation>
#include <QSqlRelationalDelegate>
#include <QSqlRelationalTableModel>
#include <QSqlTableModel>
#include <QTabWidget>
#include <QTableView>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

Window::Window() {
    setWindowTitle("Библиотека — PostgreSQL");
    resize(1100, 650);

    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    QHBoxLayout *topLayout = new QHBoxLayout;
    m_connectButton = new QPushButton("Подключиться к PostgreSQL", this);
    m_status = new QLabel("Нет подключения к базе library.", this);
    topLayout->addWidget(m_connectButton);
    topLayout->addWidget(m_status, 1);

    m_tabs = new QTabWidget(this);
    m_tabs->addTab(createTablePage("Авторы", 0), "Авторы");
    m_tabs->addTab(createTablePage("Жанры", 1), "Жанры");
    m_tabs->addTab(createTablePage("Книги", 2), "Книги");
    m_tabs->addTab(createTablePage("Читатели", 3), "Читатели");
    m_tabs->addTab(createTablePage("Выдачи", 4), "Выдачи");
    m_tabs->addTab(createQueryPage(), "SQL-запросы");

    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(m_tabs, 1);
    setCentralWidget(central);

    m_queries = {

        "SELECT b.id, b.title AS book, a.name AS author, g.name AS genre, b.year, b.copies "
        "FROM books b "
        "INNER JOIN authors a ON a.id = b.author_id "
        "INNER JOIN genres g ON g.id = b.genre_id "
        "ORDER BY b.title",


        "SELECT b.title AS book, a.name AS author, b.year "
        "FROM books b JOIN authors a ON a.id = b.author_id "
        "WHERE b.year >= 1900 ORDER BY b.year DESC LIMIT 5",


        "SELECT title AS book, year, copies FROM books "
        "WHERE copies >= 3 ORDER BY copies DESC, title",


        "SELECT a.name AS author, COUNT(b.id) AS books_count "
        "FROM authors a LEFT JOIN books b ON b.author_id = a.id "
        "GROUP BY a.id, a.name ORDER BY a.name",


        "SELECT id, name, phone FROM readers ORDER BY name",


        "SELECT l.id, r.name AS reader, b.title AS book, l.issue_date, l.due_date "
        "FROM loans l JOIN readers r ON r.id = l.reader_id "
        "JOIN books b ON b.id = l.book_id "
        "WHERE l.return_date IS NULL ORDER BY l.due_date",


        "SELECT g.name AS genre, COUNT(b.id) AS books_count "
        "FROM genres g LEFT JOIN books b ON b.genre_id = g.id "
        "GROUP BY g.id, g.name ORDER BY g.name",


        "SELECT g.name AS genre, COUNT(b.id) AS books_count "
        "FROM genres g JOIN books b ON b.genre_id = g.id "
        "GROUP BY g.id, g.name HAVING COUNT(b.id) > 1 ORDER BY g.name",


        "SELECT b.title AS book, COUNT(l.id) AS loan_count "
        "FROM books b LEFT JOIN loans l ON l.book_id = b.id "
        "GROUP BY b.id, b.title ORDER BY loan_count DESC, b.title",


        "SELECT r.name AS reader, b.title AS book, l.due_date "
        "FROM loans l JOIN readers r ON r.id = l.reader_id "
        "JOIN books b ON b.id = l.book_id "
        "WHERE l.return_date IS NULL AND l.due_date < CURRENT_DATE "
        "ORDER BY l.due_date"
    };

    connect(m_connectButton, &QPushButton::clicked, this, [this] {
        connectDatabase();
    });
}

QWidget *Window::createTablePage(const QString &title, int tableIndex) {
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);
    QHBoxLayout *buttons = new QHBoxLayout;

    QPushButton *addButton = new QPushButton("Добавить", page);
    QPushButton *deleteButton = new QPushButton("Удалить выбранную", page);
    QPushButton *saveButton = new QPushButton("Сохранить изменения", page);
    QPushButton *cancelButton = new QPushButton("Отменить изменения", page);

    buttons->addWidget(addButton);
    buttons->addWidget(deleteButton);
    buttons->addWidget(saveButton);
    buttons->addWidget(cancelButton);
    buttons->addStretch();

    QTableView *view = new QTableView(page);
    view->setSelectionBehavior(QAbstractItemView::SelectRows);
    view->setSelectionMode(QAbstractItemView::SingleSelection);
    view->setAlternatingRowColors(true);
    view->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    view->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    view->horizontalHeader()->setStretchLastSection(true);

    QLabel *hint = new QLabel(
        "Для изменения значения дважды щёлкните по ячейке. "
        "После редактирования нажмите «Сохранить изменения».", page);
    hint->setWordWrap(true);

    layout->addWidget(new QLabel(title, page));
    layout->addLayout(buttons);
    layout->addWidget(view, 1);
    layout->addWidget(hint);

    m_views.append(view);

    connect(addButton, &QPushButton::clicked, this, [this, tableIndex] {
        addRecord(tableIndex);
    });
    connect(deleteButton, &QPushButton::clicked, this, [this, tableIndex] {
        deleteRecord(tableIndex);
    });
    connect(saveButton, &QPushButton::clicked, this, [this, tableIndex] {
        saveChanges(tableIndex);
    });
    connect(cancelButton, &QPushButton::clicked, this, [this, tableIndex] {
        cancelChanges(tableIndex);
    });

    return page;
}

QWidget *Window::createQueryPage() {
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);
    QHBoxLayout *controls = new QHBoxLayout;

    m_queryBox = new QComboBox(page);
    m_queryBox->addItems({
        "1. Книги, авторы и жанры (INNER JOIN)",
        "2. Новые книги (WHERE, ORDER BY, LIMIT)",
        "3. Книги с 3 и более экземплярами (WHERE)",
        "4. Количество книг каждого автора (LEFT JOIN, COUNT)",
        "5. Список читателей (ORDER BY)",
        "6. Активные выдачи (JOIN, WHERE)",
        "7. Количество книг по жанрам (GROUP BY)",
        "8. Жанры с несколькими книгами (HAVING)",
        "9. Количество выдач каждой книги (LEFT JOIN)",
        "10. Просроченные книги (WHERE)"
    });

    m_runQueryButton = new QPushButton("Выполнить запрос", page);
    m_runQueryButton->setEnabled(false);
    controls->addWidget(m_queryBox, 1);
    controls->addWidget(m_runQueryButton);

    m_queryTable = new QTableWidget(page);
    m_queryTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_queryTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_queryTable->setAlternatingRowColors(true);
    m_queryTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_queryTable->horizontalHeader()->setStretchLastSection(true);

    layout->addWidget(new QLabel("Десять подготовленных SQL-запросов к базе library:", page));
    layout->addLayout(controls);
    layout->addWidget(m_queryTable, 1);

    connect(m_runQueryButton, &QPushButton::clicked, this, [this] {
        executeQuery();
    });

    return page;
}

void Window::connectDatabase() {
    if (m_db.connection().isOpen()) {
        setStatus("Уже подключено к базе library.");
        return;
    }

    bool ok = false;
    QString password = QInputDialog::getText(
        this,
        "Подключение к PostgreSQL",
        "Пароль пользователя postgres:",
        QLineEdit::Password,
        QString(),
        &ok
    );

    if (!ok) {
        return;
    }

    if (!m_db.open(password)) {
        setStatus("Ошибка подключения: " + m_db.error());
        QMessageBox::critical(this, "Ошибка подключения", m_db.error());
        return;
    }

    setupModels();
    if (!m_modelsReady) {
        return;
    }

    m_runQueryButton->setEnabled(true);
    m_connectButton->setEnabled(false);
    setStatus("Подключено к PostgreSQL. Доступны все пять таблиц и десять запросов.");
}

void Window::setupModels() {
    if (m_modelsReady) {
        return;
    }


    QSqlTableModel *authors = new QSqlTableModel(this, m_db.connection());
    authors->setTable("authors");
    authors->setEditStrategy(QSqlTableModel::OnManualSubmit);
    authors->select();
    m_models.append(authors);


    QSqlTableModel *genres = new QSqlTableModel(this, m_db.connection());
    genres->setTable("genres");
    genres->setEditStrategy(QSqlTableModel::OnManualSubmit);
    genres->select();
    m_models.append(genres);


    QSqlRelationalTableModel *books = new QSqlRelationalTableModel(this, m_db.connection());
    books->setTable("books");
    books->setRelation(2, QSqlRelation("authors", "id", "name"));
    books->setRelation(3, QSqlRelation("genres", "id", "name"));
    books->setEditStrategy(QSqlTableModel::OnManualSubmit);
    books->select();
    m_models.append(books);


    QSqlTableModel *readers = new QSqlTableModel(this, m_db.connection());
    readers->setTable("readers");
    readers->setEditStrategy(QSqlTableModel::OnManualSubmit);
    readers->select();
    m_models.append(readers);


    QSqlRelationalTableModel *loans = new QSqlRelationalTableModel(this, m_db.connection());
    loans->setTable("loans");
    loans->setRelation(1, QSqlRelation("books", "id", "title"));
    loans->setRelation(2, QSqlRelation("readers", "id", "name"));
    loans->setEditStrategy(QSqlTableModel::OnManualSubmit);
    loans->select();
    m_models.append(loans);

    for (int i = 0; i < m_models.size(); ++i) {
        if (m_models[i]->lastError().isValid()) {
            QMessageBox::critical(this, "Ошибка чтения таблицы", m_models[i]->lastError().text());
            setStatus("Не удалось загрузить одну из таблиц: " + m_models[i]->lastError().text());
            return;
        }
        m_views[i]->setModel(m_models[i]);
        m_views[i]->hideColumn(0);
        if (i == 2 || i == 4) {
            m_views[i]->setItemDelegate(new QSqlRelationalDelegate(m_views[i]));
        }
    }


    authors->setHeaderData(1, Qt::Horizontal, "Автор");
    genres->setHeaderData(1, Qt::Horizontal, "Жанр");

    books->setHeaderData(1, Qt::Horizontal, "Название книги");
    books->setHeaderData(2, Qt::Horizontal, "Автор");
    books->setHeaderData(3, Qt::Horizontal, "Жанр");
    books->setHeaderData(4, Qt::Horizontal, "Год");
    books->setHeaderData(5, Qt::Horizontal, "Экземпляры");

    readers->setHeaderData(1, Qt::Horizontal, "Читатель");
    readers->setHeaderData(2, Qt::Horizontal, "Телефон");

    loans->setHeaderData(1, Qt::Horizontal, "Книга");
    loans->setHeaderData(2, Qt::Horizontal, "Читатель");
    loans->setHeaderData(3, Qt::Horizontal, "Дата выдачи");
    loans->setHeaderData(4, Qt::Horizontal, "Вернуть до");
    loans->setHeaderData(5, Qt::Horizontal, "Дата возврата");

    for (QTableView *view : m_views) {
        view->resizeColumnsToContents();
    }

    m_modelsReady = true;
}

void Window::addRecord(int tableIndex) {
    if (!m_modelsReady || tableIndex < 0 || tableIndex >= m_models.size()) {
        return;
    }

    QSqlTableModel *model = m_models[tableIndex];
    int row = model->rowCount();


    QSqlRecord newRecord = model->record();
    if (newRecord.count() > 0) {
        newRecord.setGenerated(0, false);
    }
    if (!model->insertRecord(row, newRecord)) {
        QMessageBox::warning(this, "Добавление записи", model->lastError().text());
        return;
    }



    if (tableIndex == 2) {
        model->setData(model->index(row, 4), QDate::currentDate().year());
        model->setData(model->index(row, 5), 1);
    } else if (tableIndex == 4) {
        model->setData(model->index(row, 3), QDate::currentDate());
        model->setData(model->index(row, 4), QDate::currentDate().addDays(14));
    }

    m_views[tableIndex]->scrollTo(model->index(row, 1));
    m_views[tableIndex]->selectRow(row);
    m_views[tableIndex]->edit(model->index(row, 1));
    setStatus("Добавлена новая строка. Заполните поля и нажмите «Сохранить изменения».");
}

void Window::deleteRecord(int tableIndex) {
    if (!m_modelsReady || tableIndex < 0 || tableIndex >= m_models.size()) {
        return;
    }

    QModelIndexList selected = m_views[tableIndex]->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::information(this, "Удаление записи", "Сначала выберите строку таблицы.");
        return;
    }

    int row = selected.first().row();
    if (QMessageBox::question(this, "Удаление записи",
                              "Удалить выбранную запись? Изменение вступит в силу после сохранения.")
        != QMessageBox::Yes) {
        return;
    }

    if (!m_models[tableIndex]->removeRow(row)) {
        QMessageBox::warning(this, "Удаление записи", m_models[tableIndex]->lastError().text());
        return;
    }
    setStatus("Строка помечена на удаление. Нажмите «Сохранить изменения».");
}

void Window::saveChanges(int tableIndex) {
    if (!m_modelsReady || tableIndex < 0 || tableIndex >= m_models.size()) {
        return;
    }

    QSqlTableModel *model = m_models[tableIndex];
    if (!model->submitAll()) {
        QString error = model->lastError().text();
        QMessageBox::critical(this, "Ошибка сохранения", error);
        setStatus("Не удалось сохранить изменения: " + error);
        return;
    }

    model->select();
    m_views[tableIndex]->resizeColumnsToContents();
    setStatus("Изменения в таблице сохранены в PostgreSQL.");
}

void Window::cancelChanges(int tableIndex) {
    if (!m_modelsReady || tableIndex < 0 || tableIndex >= m_models.size()) {
        return;
    }

    m_models[tableIndex]->revertAll();
    m_models[tableIndex]->select();
    setStatus("Несохранённые изменения отменены.");
}

void Window::executeQuery() {
    if (!m_db.connection().isOpen()) {
        setStatus("Сначала подключитесь к базе данных.");
        return;
    }

    int index = m_queryBox->currentIndex();
    if (index < 0 || index >= m_queries.size()) {
        return;
    }

    QSqlQuery query(m_db.connection());
    if (!query.exec(m_queries[index])) {
        m_queryTable->clear();
        m_queryTable->setRowCount(0);
        m_queryTable->setColumnCount(0);
        QString error = query.lastError().text();
        setStatus("Ошибка SQL-запроса: " + error);
        QMessageBox::warning(this, "Ошибка SQL-запроса", error);
        return;
    }

    QSqlRecord record = query.record();
    m_queryTable->clear();
    m_queryTable->setRowCount(0);
    m_queryTable->setColumnCount(record.count());

    QStringList headers;
    for (int column = 0; column < record.count(); ++column) {
        headers.append(record.fieldName(column));
    }
    m_queryTable->setHorizontalHeaderLabels(headers);

    int rowCount = 0;
    while (query.next()) {
        m_queryTable->insertRow(rowCount);
        for (int column = 0; column < record.count(); ++column) {
            QString value = query.value(column).isNull()
                ? QString("—")
                : query.value(column).toString();
            m_queryTable->setItem(rowCount, column, new QTableWidgetItem(value));
        }
        ++rowCount;
    }

    m_queryTable->resizeColumnsToContents();
    setStatus("SQL-запрос выполнен. Получено строк: " + QString::number(rowCount));
}

void Window::setStatus(const QString &text) {
    m_status->setText(text);
}
