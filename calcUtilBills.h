//
// Created by stas on 22.09.2025.
// Revision started by stas on 11.2026.
//
#pragma once

#ifndef CALCUTILBILLS_CALCUTILBILLS_H
#define CALCUTILBILLS_CALCUTILBILLS_H

#include <QMainWindow>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QCheckBox>

#include <QDoubleValidator>

#include <QDialog>
#include <QVBoxLayout>
#include <QPainter>
#include <QMessageBox>
#include "qrcodegen.hpp"

#include <QFormLayout>
#include <QGroupBox>
#include <QDialogButtonBox>

#include <QRegularExpression> // для фильтра полей реквизитов
#include <QRegularExpressionValidator> // для фильтра полей реквизитов

#include <QDate>
#include <QDateTime>
#include <QLocale>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>

class CommaDoubleValidator : public QDoubleValidator {
public:
    using QDoubleValidator::QDoubleValidator; // Наследуем конструкторы

    QValidator::State validate(QString &input, int &pos) const override {
        input.replace('.', ','); // Превращаем точку с NumPad в запятую
        return QDoubleValidator::validate(input, pos);
    }
};

class c_U_B_MainWindow : public QMainWindow {
    Q_OBJECT

public:

    QLineEdit* lineEdit = nullptr;
    QLineEdit* lineEdit_2 = nullptr;
    QLineEdit* lineEdit_3 = nullptr;
    QLineEdit* lineEdit_8 = nullptr;
    QLineEdit* lineEdit_10 = nullptr;
    QLineEdit* lineEdit_13 = nullptr;

    //---------Норм.потребления комм.услуг-----------------------------
    QLineEdit* lineEdit_19 = nullptr; QCheckBox* checkBox_10 = nullptr; // горячая вода 
    QLineEdit* lineEdit_20 = nullptr; QCheckBox* checkBox_11 = nullptr; // отопление
    //---------/Норм.потребления комм.услуг-----------------------------
    
    QCheckBox* checkBox = nullptr;
    QCheckBox* checkBox_2 = nullptr;
    QCheckBox* checkBox_3 = nullptr;
    QCheckBox* checkBox_4 = nullptr;
    QCheckBox* checkBox_5 = nullptr;
    QCheckBox* checkBox_6 = nullptr;

    //---------Остаток---------------
    QLineEdit* lineEdit_4 = nullptr;    // Холодная вода
    QLineEdit* lineEdit_5 = nullptr;    // Водоотведение
    QLineEdit* lineEdit_6 = nullptr;    // Горячая вода
    QLineEdit* lineEdit_11 = nullptr;   // Энергия на горячую воду
    QLineEdit* lineEdit_12 = nullptr;   // Энергия на отопление
    //---------/Остаток--------------
    //---------Оплачено--------------
    QLineEdit* lineEdit_26 = nullptr;   // Холодная вода
    QLineEdit* lineEdit_27 = nullptr;   // Водоотведение
    QLineEdit* lineEdit_28 = nullptr;   // Горячая вода
    QLineEdit* lineEdit_29 = nullptr;   // Энергия на горячую воду
    QLineEdit* lineEdit_30 = nullptr;   // Энергия на отопление
    //---------/Оплачено-------------

    QLineEdit* lineEdit_7 = nullptr;
    QLineEdit* lineEdit_9 = nullptr;
    QLineEdit* lineEdit_14 = nullptr;
    QLineEdit* lineEdit_15 = nullptr;

    QLabel* label_19 = nullptr;
    QLabel* label_20 = nullptr;
    QLabel* label_22 = nullptr;

    QLabel* label_34 = nullptr; //платёж Тепловая энергия на отопление
    QLabel* label_35 = nullptr; //платёж Тепловая энергия на Гор. воду
    QLabel* label_36 = nullptr; //платёж Холодное водоснабжение на Гор. воду
    QLabel* label_37 = nullptr; //платёж Водоотведение
    QLabel* label_38 = nullptr; //платёж Холодное вода

    c_U_B_MainWindow(QWidget* parent = nullptr): QMainWindow(parent) {}

    void LoadFromFile();
    void LineEdit(QLineEdit &lineEdit, std::string lineEditStr);
    void LineEditClone(QLineEdit &lineEdit1, std::string lineEditStr1, QLineEdit &lineEdit2);
    void CheckBox(QCheckBox &checkBox, std::string checkBoxStr, QLineEdit &lineEdit);
    void CheckBoxClone(QCheckBox &checkBox1, std::string checkBoxStr1, QLineEdit &lineEdit1, QCheckBox &checkBox2, QLineEdit &lineEdit2);
    //void WaterBefore(QLineEdit &balance, QLineEdit &paid, QLineEdit &tariff, QLineEdit &before, QLineEdit &after, QLabel &payment, QPushButton* btn, QLineEdit &var);
    void SaveToFile(); // Метод сохранения при закрытии
    void OpenRequisitesDialog();
    void ShowPaymentQr(const QString& serviceTitle, const std::string& prefix, QLabel* sumLabel);

    //void ShowAboutDialog();
    void CheckTrialPeriod();


    private:
        // Карта скрыта внутри класса, но видна во всех его методах!
        std::unordered_map<std::string, std::string> dataContainer;

        std::string GetConfigPath(); // путь файла .ini

};

#endif //CALCUTILBILLS_CALCUTILBILLS_H
