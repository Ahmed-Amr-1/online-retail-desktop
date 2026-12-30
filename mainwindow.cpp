#include <QTableWidget>
#include <QTableWidgetItem>
#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentUser(nullptr)
{
    ui->setupUi(this);

    products = fileManager.loadProducts();
    users = fileManager.loadUsers();

    if (users.empty()) {
        users.push_back(new Admin("admin", "admin123"));
    }

    ui->tableWidget->setColumnCount(4);
    QStringList headers = {"ID", "Name", "Price", "Stock"};
    ui->tableWidget->setHorizontalHeaderLabels(headers);

    updateTable();
}

MainWindow::~MainWindow()
{
    fileManager.saveProducts(products);
    fileManager.saveUsers(users);
    for (User* u : users) delete u;
    delete ui;
}

void MainWindow::updateTable() {
    ui->tableWidget->setRowCount(0);
    for (const auto& p : products) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(QString::number(p.getId())));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(p.getName())));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(QString::number(p.getPrice())));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(QString::number(p.getStock())));
    }
}

void MainWindow::on_pushButton_clicked() {
    QString user = ui->lineEdit->text();
    QString pass = ui->lineEdit_2->text();

    for (User* u : users) {
        if (u->getUsername() == user.toStdString() && u->getPassword() == pass.toStdString()) {
            currentUser = u;
            QMessageBox::information(this, "Login", QString::fromStdString("Welcome " + u->getUsername() + " (" + u->getType() + ")"));
            return;
        }
    }
    QMessageBox::critical(this, "Login Error", "Invalid username or password!");
}

void MainWindow::on_pushButton_2_clicked() {
    QString user = ui->lineEdit->text();
    QString pass = ui->lineEdit_2->text();

    if (user.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter both username and password.");
        return;
    }

    for (User* u : users) {
        if (u->getUsername() == user.toStdString()) {
            QMessageBox::warning(this, "Error", "Username already exists.");
            return;
        }
    }

    users.push_back(new Customer(user.toStdString(), pass.toStdString()));
    QMessageBox::information(this, "Success", "Customer account registered successfully!");
}

void MainWindow::on_pushButton_3_clicked() {
    if (!currentUser || currentUser->getType() != "Admin") {
        QMessageBox::warning(this, "Access Denied", "Only Admin can add products!");
        return;
    }

    bool ok;
    int id = QInputDialog::getInt(this, "Add Product", "Product ID:", 1, 1, 10000, 1, &ok);
    if (!ok) return;

    QString name = QInputDialog::getText(this, "Add Product", "Product Name:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;

    double price = QInputDialog::getDouble(this, "Add Product", "Product Price:", 0.0, 0.0, 100000.0, 2, &ok);
    if (!ok) return;

    int stock = QInputDialog::getInt(this, "Add Product", "Stock Quantity:", 1, 0, 10000, 1, &ok);
    if (!ok) return;

    products.push_back(Product(id, name.toStdString(), price, stock));
    updateTable();
    QMessageBox::information(this, "Success", "Product added successfully!");
}

void MainWindow::on_pushButton_4_clicked() {
    if (!currentUser || currentUser->getType() != "Customer") {
        QMessageBox::warning(this, "Access Denied", "Please log in as a Customer first!");
        return;
    }

    int currentRow = ui->tableWidget->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "Selection Error", "Please select a product row from the table first!");
        return;
    }

    int pId = ui->tableWidget->item(currentRow, 0)->text().toInt();
    for (auto& p : products) {
        if (p.getId() == pId) {
            if (p.getStock() <= 0) {
                QMessageBox::warning(this, "Stock Error", "This product is out of stock.");
                return;
            }
            p.reduceStock(1);
            updateTable();
            QMessageBox::information(this, "Purchase Complete", "Purchased 1 unit of " + QString::fromStdString(p.getName()) + "!");
            return;
        }
    }
}