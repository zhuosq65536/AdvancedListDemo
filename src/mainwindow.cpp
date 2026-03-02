#include "mainwindow.h"

#include "listmodel.h"

#include <QHBoxLayout>
#include <QItemSelectionModel>
#include <QLabel>
#include <QLineEdit>
#include <QListView>
#include <QPushButton>
#include <QSortFilterProxyModel>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_model(new ListModel(this))
    , m_proxy(new QSortFilterProxyModel(this))
    , m_view(new QListView(this))
    , m_filterEdit(new QLineEdit(this))
    , m_valueEdit(new QLineEdit(this))
    , m_addButton(new QPushButton(tr("Add"), this))
    , m_removeButton(new QPushButton(tr("Remove"), this))
    , m_renameButton(new QPushButton(tr("Rename"), this))
    , m_sortAscButton(new QPushButton(tr("Sort A-Z"), this))
    , m_sortDescButton(new QPushButton(tr("Sort Z-A"), this))
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    m_proxy->setSourceModel(m_model);
    m_proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_proxy->setFilterKeyColumn(0);

    m_view->setModel(m_proxy);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);

    auto *filterLayout = new QHBoxLayout();
    filterLayout->addWidget(new QLabel(tr("Search"), this));
    filterLayout->addWidget(m_filterEdit);

    auto *valueLayout = new QHBoxLayout();
    valueLayout->addWidget(new QLabel(tr("Value"), this));
    valueLayout->addWidget(m_valueEdit);

    auto *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_removeButton);
    buttonLayout->addWidget(m_renameButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_sortAscButton);
    buttonLayout->addWidget(m_sortDescButton);

    auto *mainLayout = new QVBoxLayout(central);
    mainLayout->addLayout(filterLayout);
    mainLayout->addWidget(m_view);
    mainLayout->addLayout(valueLayout);
    mainLayout->addLayout(buttonLayout);

    connect(m_filterEdit, &QLineEdit::textChanged, m_proxy, &QSortFilterProxyModel::setFilterFixedString);
    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::addItem);
    connect(m_removeButton, &QPushButton::clicked, this, &MainWindow::removeItem);
    connect(m_renameButton, &QPushButton::clicked, this, &MainWindow::renameItem);
    connect(m_sortAscButton, &QPushButton::clicked, this, &MainWindow::sortAscending);
    connect(m_sortDescButton, &QPushButton::clicked, this, &MainWindow::sortDescending);
    connect(m_view->selectionModel(), &QItemSelectionModel::currentChanged, this, [this](const QModelIndex &current) {
        if (!current.isValid()) {
            setSelectionText({});
            return;
        }

        const QModelIndex sourceIndex = m_proxy->mapToSource(current);
        setSelectionText(m_model->data(sourceIndex, Qt::DisplayRole).toString());
    });

    resize(520, 420);
    setWindowTitle(tr("List Demo"));
}

void MainWindow::addItem()
{
    const QString text = m_valueEdit->text().trimmed();
    if (text.isEmpty()) {
        return;
    }

    m_model->addItem(text);
    m_valueEdit->clear();
}

void MainWindow::removeItem()
{
    const QModelIndex proxyIndex = m_view->currentIndex();
    if (!proxyIndex.isValid()) {
        return;
    }

    m_model->removeItem(m_proxy->mapToSource(proxyIndex).row());
}

void MainWindow::renameItem()
{
    const QModelIndex proxyIndex = m_view->currentIndex();
    const QString text = m_valueEdit->text().trimmed();
    if (!proxyIndex.isValid() || text.isEmpty()) {
        return;
    }

    m_model->renameItem(m_proxy->mapToSource(proxyIndex).row(), text);
}

void MainWindow::sortAscending()
{
    m_proxy->sort(0, Qt::AscendingOrder);
}

void MainWindow::sortDescending()
{
    m_proxy->sort(0, Qt::DescendingOrder);
}

void MainWindow::setSelectionText(const QString &text)
{
    if (m_valueEdit->text() != text) {
        m_valueEdit->setText(text);
    }
}
