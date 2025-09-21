#pragma once

#include <iostream>
#include <string>
#include <msclr/marshal_cppstd.h>
#include "sqlite3.h"

using namespace System;
using namespace System::Data::SqlClient;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::IO;


//inline void CreateDatabase() {
//    sqlite3* DB = nullptr;
//    int exit = sqlite3_open("mydatabase.db", &DB);
//
//    if (exit != SQLITE_OK) {
//        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
//        MessageBox::Show("Помилка відкриття бази даних: " + errMsg);
//    }
//    else {
//        MessageBox::Show("Базу даних успішно відкрито");
//    }
//
//    if (DB != nullptr) {
//        sqlite3_close(DB);
//    }
//}
//
//inline void CreateTable(sqlite3* DB) {
//    const char* sql = "CREATE TABLE IF NOT EXISTS Students ("
//        "ID INTEGER PRIMARY KEY, "
//        "Name TEXT,"
//        "LastName TEXT,"
//        "Grade INTEGER,"
//        "Age INTEGER);";
//    char* errMsg = nullptr;
//    if (sqlite3_exec(DB, sql, nullptr, nullptr, &errMsg) != SQLITE_OK) {
//        MessageBox::Show(gcnew String(errMsg));
//        sqlite3_free(errMsg);
//    }
//    else {
//        MessageBox::Show("Таблицю успішно створено");
//    }
//}

inline void CreateTable(sqlite3* DB) {
    const char* sql = "CREATE TABLE IF NOT EXISTS Students ("
        "ID INTEGER PRIMARY KEY, "
        "Name TEXT, "
        "LastName TEXT, "
        "Grade INTEGER, "
        "Age INTEGER);";

    char* errMsg = nullptr;
    if (sqlite3_exec(DB, sql, nullptr, nullptr, &errMsg) != SQLITE_OK) {
        MessageBox::Show(gcnew String(errMsg), "Помилка SQL", MessageBoxButtons::OK, MessageBoxIcon::Error);
        sqlite3_free(errMsg);
    }
    else {
        MessageBox::Show("Таблицю успішно створено", "Успіх", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }
}

inline void CreateDatabaseAndTable() {
    sqlite3* DB = nullptr;
    int exit = sqlite3_open("mydatabase.db", &DB);

    if (exit != SQLITE_OK) {
        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
        MessageBox::Show("Помилка відкриття бази даних: " + errMsg, "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }
    else {
        MessageBox::Show("Базу даних успішно відкрито", "Успіх", MessageBoxButtons::OK, MessageBoxIcon::Information);
        CreateTable(DB); 
    }

    if (DB != nullptr) {
        sqlite3_close(DB);
    }
}

//inline void InsertData(sqlite3* DB, String^ name, String^ lastName, int grade, int age) {
//    std::string nameStr = msclr::interop::marshal_as<std::string>(name);
//    std::string lastNameStr = msclr::interop::marshal_as<std::string>(lastName);
//    std::string sql = "INSERT INTO Students (Name, LastName, Grade, Age) VALUES ('" +
//        nameStr + "', '" + lastNameStr + "', " + std::to_string(grade) + ", " + std::to_string(age) + ");";
//    char* errMsg = nullptr;
//    if (sqlite3_exec(DB, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
//        MessageBox::Show(gcnew String(errMsg));
//        sqlite3_free(errMsg);
//    }
//    else {
//        MessageBox::Show("Дані успішно вставлено");
//    }
//}

inline void InsertData(String^ name, String^ lastName, int grade, int age) {
    sqlite3* DB = nullptr;
    int exit = sqlite3_open("mydatabase.db", &DB);

    if (exit != SQLITE_OK) {
        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
        MessageBox::Show("Помилка відкриття бази даних: " + errMsg, "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    std::string nameStr = msclr::interop::marshal_as<std::string>(name);
    std::string lastNameStr = msclr::interop::marshal_as<std::string>(lastName);

    std::string sql = "INSERT INTO Students (Name, LastName, Grade, Age) VALUES ('" +
        nameStr + "', '" + lastNameStr + "', " + std::to_string(grade) + ", " + std::to_string(age) + ");";

    char* errMsg = nullptr;
    if (sqlite3_exec(DB, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
        MessageBox::Show(gcnew String(errMsg), "Помилка SQL", MessageBoxButtons::OK, MessageBoxIcon::Error);
        sqlite3_free(errMsg);
    }
    else {
        MessageBox::Show("Дані успішно вставлено", "Успіх", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    sqlite3_close(DB);
}

inline void UpdateData(int id, String^ name, String^ lastName, int grade, int age) {
    sqlite3* DB = nullptr;
    int exit = sqlite3_open("mydatabase.db", &DB);

    if (exit != SQLITE_OK) {
        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
        MessageBox::Show("Помилка відкриття бази даних: " + errMsg, "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    const char* sql = "UPDATE Students SET Name = ?, LastName = ?, Grade = ?, Age = ? WHERE ID = ?;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
        MessageBox::Show("Помилка підготовки запиту: " + errMsg, "SQL Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        sqlite3_close(DB);
        return;
    }

    // Преобразування System::String^ у std::string
    std::string nameStr = msclr::interop::marshal_as<std::string>(name);
    std::string lastNameStr = msclr::interop::marshal_as<std::string>(lastName);

    // Прив'язка параметрів
    sqlite3_bind_text(stmt, 1, nameStr.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, lastNameStr.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, age);
    sqlite3_bind_int(stmt, 4, grade);
    sqlite3_bind_int(stmt, 5, id);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
        MessageBox::Show("Помилка оновлення: " + errMsg, "SQL Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }
    else {
        MessageBox::Show("Дані успішно оновлено", "Успіх", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(DB);
}

inline void DeleteData(int id) {
    sqlite3* DB = nullptr;
    int exit = sqlite3_open("mydatabase.db", &DB);

    if (exit != SQLITE_OK) {
        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
        MessageBox::Show("Помилка відкриття бази даних: " + errMsg, "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return;
    }

    const char* sql = "DELETE FROM Students WHERE ID = ?;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
        MessageBox::Show("Помилка підготовки запиту: " + errMsg, "SQL Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
        sqlite3_close(DB);
        return;
    }

    sqlite3_bind_int(stmt, 1, id); // Прив'язуємо ID

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
        MessageBox::Show("Помилка видалення: " + errMsg, "SQL Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }
    else {
        MessageBox::Show("Запис з ID " + id + " успішно видалено", "Успіх", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(DB);
}

inline void GetAllData(RichTextBox^ richTextBox) {
    sqlite3* DB = nullptr;
    int exit = sqlite3_open("mydatabase.db", &DB);

    if (exit != SQLITE_OK) {
        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
        richTextBox->Text = "Помилка відкриття бази даних: " + errMsg;
        return;
    }

    const char* sql = "SELECT * FROM Students;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        String^ errMsg = gcnew String(sqlite3_errmsg(DB));
        richTextBox->Text = "Помилка запиту: " + errMsg;
        sqlite3_close(DB);
        return;
    }

    richTextBox->Clear();
    richTextBox->AppendText("Список студентів:\n");

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* name = sqlite3_column_text(stmt, 1);
        const unsigned char* lastName = sqlite3_column_text(stmt, 2);
        int grade = sqlite3_column_int(stmt, 3);
        int age = sqlite3_column_int(stmt, 4);

        String^ row = "ID: " + id +
            ", Ім'я: " + gcnew String(reinterpret_cast<const char*>(name)) +
            ", Прізвище: " + gcnew String(reinterpret_cast<const char*>(lastName)) +
            ", Оцінка: " + grade +
            ", Вік: " + age + "\n";

        richTextBox->AppendText(row);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(DB);
}
