#pragma once

#include <QMainWindow>

class QListView;
class QLineEdit;
class QPushButton;
class QSortFilterProxyModel;

class ListModel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void addItem();
    void removeItem();
    void renameItem();
    void sortAscending();
    void sortDescending();

private:
    void setSelectionText(const QString &text);

    ListModel *m_model = nullptr;
    QSortFilterProxyModel *m_proxy = nullptr;
    QListView *m_view = nullptr;
    QLineEdit *m_filterEdit = nullptr;
    QLineEdit *m_valueEdit = nullptr;
    QPushButton *m_addButton = nullptr;
    QPushButton *m_removeButton = nullptr;
    QPushButton *m_renameButton = nullptr;
    QPushButton *m_sortAscButton = nullptr;
    QPushButton *m_sortDescButton = nullptr;
};
