#include <string> 
#include <fstream>
#include <sstream> // Нужно для std::istringstream
#include <map>
#include <unordered_set>
#include <QApplication>
#include <QPushButton>
#include <QDoubleValidator> // ограничение фильтр только Для вещественных чисел.
#include <QMenu>
#include <QTimer>
#include <QStandardPaths>
#include <QDir>
#include <QIcon>

#include "calcUtilBills.h"
#include "./ui_form.h"

void c_U_B_MainWindow::LoadFromFile() { //читаем файл в unordered_map
    // 1. Белый список разрешённых ключей
    static const std::unordered_set<std::string> validKeys = {
        "lineEdit", "lineEdit_2", "lineEdit_3", "lineEdit_4", "lineEdit_5",
        "lineEdit_6", "lineEdit_7", "lineEdit_8", "lineEdit_9", "lineEdit_10",
        "lineEdit_11", "lineEdit_12", "lineEdit_13", "lineEdit_14", "lineEdit_15",
        "lineEdit_19", "lineEdit_20", "lineEdit_26", "lineEdit_27", "lineEdit_28",
        "lineEdit_29", "lineEdit_30",
        "checkBox", "checkBox_2", "checkBox_3", "checkBox_4", "checkBox_5",
        "checkBox_6", "checkBox_10", "checkBox_11", 
        "vod_name", "vod_inn", "vod_acc", "vod_bank", "vod_bic", "vod_corr", "vod_pers",
        "tek_name", "tek_inn", "tek_acc", "tek_bank", "tek_bic", "tek_corr", "tek_pers"
    };

    std::ifstream file(GetConfigPath());
    if (!file.is_open()) {
        std::ofstream fileCreateNew(GetConfigPath());
        fileCreateNew.close();
        return;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line); // Превращаем строку в поток
        std::string key, value;//, extra;

        // Пытаемся вытащить ключ и значение. 
        // Условие !(iss >> extra) гарантирует, что в строке нет третьего лишнего слова
        //if (iss >> key >> value && !(iss >> extra)) {
        iss >> key >> value;
        if (validKeys.count(key) > 0) {
            this->dataContainer[key] = value;
        }
        //}
        // Если в строке было 1 слово ("привет") или 3 слова ("lineEdit 10 мусор"), 
        // условие не сработает, и вся кривая строка просто проигнорируется!
    }
    file.close();
    //------------------------------------------------------------------------------------------------------
}

void c_U_B_MainWindow::LineEdit(QLineEdit &lineEdit, std::string lineEditStr) {
    lineEdit.setValidator(new CommaDoubleValidator(&lineEdit));  // ограничение фильтр только Для вещественных чисел.

    if (dataContainer.count(lineEditStr) > 0) 
        lineEdit.setText(QString::fromStdString(dataContainer[lineEditStr]));

    QObject::connect(&lineEdit, &QLineEdit::textChanged, [this, lineEditStr] (const QString &text) {
        std::string temp = text.toStdString();
        if (temp.empty())
            temp = '0';
        dataContainer[lineEditStr] = temp;
    });
}

void c_U_B_MainWindow::LineEditClone(QLineEdit &lineEdit1, std::string lineEditStr1, QLineEdit &lineEdit2) {//, std::string lineEditStr2) {
    lineEdit1.setValidator(new CommaDoubleValidator(&lineEdit1));  // ограничение фильтр только Для вещественных чисел.
    lineEdit2.setValidator(new CommaDoubleValidator(&lineEdit2));  // ограничение фильтр только Для вещественных чисел.

    if (dataContainer.count(lineEditStr1) > 0) {
        QString temp = QString::fromStdString(dataContainer[lineEditStr1]);
        lineEdit1.setText(temp);
        lineEdit2.setText(temp);
    }

    QObject::connect(&lineEdit1, &QLineEdit::textChanged, [this, &lineEdit2, lineEditStr1] (const QString &text) {
        lineEdit2.setText(text);

        std::string temp = text.toStdString();
        //std::string temp2 = lineEdit2.text().toStdString();
        if (temp.empty())
            temp = '0';
        dataContainer[lineEditStr1] = temp;
        //file << lineEditStr2 + ' ' + temp2 + '\n';
    });

    QObject::connect(&lineEdit2, &QLineEdit::textChanged, [&lineEdit1] (const QString &text) {
        lineEdit1.setText(text);
    });
}

void c_U_B_MainWindow::CheckBox(QCheckBox &checkBox, std::string checkBoxStr, QLineEdit &lineEdit) {
    
    bool isChecked = (dataContainer.count(checkBoxStr) > 0 && dataContainer[checkBoxStr] == "Yes");
    checkBox.setChecked(isChecked);
    lineEdit.setEnabled(!isChecked);

    QObject::connect(&checkBox, &QCheckBox::stateChanged, [this, &lineEdit, checkBoxStr] (int state) {
        /*if (checkBox.isChecked()) {
            file << checkBoxStr + " Yes\n";
            lineEdit.setEnabled(false);
        } else {
            file << checkBoxStr + " No\n";
            lineEdit.setEnabled(true);
        }*/
        bool checked = (state == Qt::Checked);
        //file << checkBoxStr << (isChecked ? " Yes\n" : " No\n");
        dataContainer[checkBoxStr] = (checked ? "Yes" : "No");
        lineEdit.setEnabled(!checked);
    });
}

void c_U_B_MainWindow::CheckBoxClone(QCheckBox &checkBox1, std::string checkBoxStr1, QLineEdit &lineEdit1, QCheckBox &checkBox2, QLineEdit &lineEdit2) {

    bool isChecked = (dataContainer.count(checkBoxStr1) > 0 && dataContainer[checkBoxStr1] == "Yes");
    checkBox1.setChecked(isChecked);
    checkBox2.setChecked(isChecked);
    lineEdit1.setEnabled(!isChecked);
    lineEdit2.setEnabled(!isChecked);

    
    QObject::connect(&checkBox1, &QCheckBox::stateChanged, [this, &checkBox2, &lineEdit1, &lineEdit2, &checkBoxStr1] (int state) {
        /*if (checkBox1.isChecked()) {
            checkBox2.setChecked(true);
            file << checkBoxStr1 + " Yes\n";
            lineEdit1.setEnabled(false);
            lineEdit2.setEnabled(false);
        } else {
            checkBox2.setChecked(false);
            file << checkBoxStr1 + " No\n";;
            lineEdit1.setEnabled(true);
            lineEdit2.setEnabled(true);
        }*/
        bool checked = (state == Qt::Checked);
        checkBox2.setChecked(checked);
        //file << checkBoxStr1 << (isChecked ? " Yes\n" : " No\n");
        dataContainer[checkBoxStr1] = (checked ? "Yes" : "No");
        lineEdit1.setEnabled(!checked);
        lineEdit2.setEnabled(!checked);
    });
    QObject::connect(&checkBox2, &QCheckBox::stateChanged, [&checkBox1] (int state) {
        /*if (checkBox2.isChecked()) 
            checkBox1.setChecked(true);
        else 
            checkBox1.setChecked(false);*/
        checkBox1.setChecked(state == Qt::Checked);
    });
}

void ColdAndHotRate(QLineEdit &lineEditBefore, QLineEdit &lineEditAfter, QLabel &label, QLabel &labelAnother, QLabel &labelDrainage) { 

    unsigned short numberAfter = lineEditAfter.text().toUShort();
    unsigned short numberBefore = lineEditBefore.text().toUShort();
    label.setText(QString::number(numberAfter - numberBefore)); // последние показания расхода гор. и хол. воды при первоначальном запуске программы

    labelDrainage.setText(QString::number(label.text().toUShort() + labelAnother.text().toUShort()));
    
    QObject::connect(&lineEditBefore, &QLineEdit::textChanged, [&lineEditAfter, &label, &labelAnother, &labelDrainage] (const QString &text) {
        unsigned short after = lineEditAfter.text().toUShort();
        unsigned short before = text.toUShort();
        QString temp;
        //label.setText(temp.setNum(after - before));
        label.setText(QString::number(after - before));
        //labelDrainage.clear();
        labelDrainage.setText(temp.setNum(label.text().toUShort() + labelAnother.text().toUShort()));
    });

    QObject::connect(&lineEditAfter, &QLineEdit::textChanged, [&lineEditBefore, &label, &labelAnother, &labelDrainage] (const QString &text) {
        unsigned short after = text.toUShort();
        unsigned short before = lineEditBefore.text().toUShort();
        QString temp;
        //label.setText(temp.setNum(after - before));
        label.setText(QString::number(after - before));
        //labelDrainage.clear(); //
        //labelDrainage.setText(temp.setNum(label.text().toUShort() + labelAnother.text().toUShort()));
        labelDrainage.setText(QString::number(label.text().toUShort() + labelAnother.text().toUShort()));
    });
} 

//-----------------------------цвет текста и активность кнопки оплаты---------------------------------
void UpdatePaymentUi(QLabel* paymentLabel, QPushButton* qrButton, double result) { 
    if (!paymentLabel) return;

    /*// 1. Форматируем с 2 знаками после запятой и меняем точку на запятую
    QString formatted = QString::number(result, 'f', 2).replace('.', ',');
    paymentLabel->setText(formatted);*/
    /*QString formatted = QString::number(result, 'f', 2);
    paymentLabel->setText(formatted);*/
    paymentLabel->setText(QString::number(result, 'f', 2));

    // 2. Управляем активностью кнопки и цветом текста (сохраняя фон ячейки)
    bool needToPay = (result > 0.004); // Больше 0 руб. 00 коп.
    if (qrButton) {
        qrButton->setEnabled(needToPay);
    }

    // Меняем только цвет шрифта, не затирая background-color из form.ui
    QPalette pal = paymentLabel->palette();
    pal.setColor(QPalette::WindowText, needToPay ? Qt::black : QColor(0, 128, 0)); // Чёрный или тёмно-зелёный
    paymentLabel->setPalette(pal);
}
//-----------------------------/цвет текста и активность кнопки оплаты---------------------------------

void PayEnergyHeatBefore(QLineEdit &tariff, QLineEdit &inNormHeat, QLineEdit &room, QLineEdit &balance, QLineEdit &paid, QLabel &payment, QPushButton* btn, QLineEdit &var) {
    QObject::connect(&var, &QLineEdit::textChanged, [&tariff, &inNormHeat, &balance, &paid, &room, &payment, btn] () {
        double balanceTemp = balance.text().replace(',', '.').toDouble();
        double paidTemp = paid.text().replace(',', '.').toDouble();
        double tariffTemp = tariff.text().replace(',', '.').toDouble();
        double inNormHeatTemp = inNormHeat.text().replace(',', '.').toDouble();
        double roomTemp = room.text().replace(',', '.').toDouble();

        double result = (balanceTemp - paidTemp) + ((inNormHeatTemp * roomTemp) * tariffTemp);
        //payment.setText(QString::number(result, 'f', 2));
        UpdatePaymentUi(&payment, btn, result);
    });
}
void PayEnergyHeat(QLineEdit &tariff, QLineEdit &inNormHeat, QLineEdit &room, QLineEdit &balance, QLineEdit &paid, QLabel &payment, QPushButton* btn) {
    
    double result = (balance.text().replace(',', '.').toDouble() - paid.text().replace(',', '.').toDouble() + ((inNormHeat.text().replace(',', '.').toDouble() * room.text().replace(',', '.').toDouble()) * tariff.text().replace(',', '.').toDouble()));
    //payment.setText(QString::number(result, 'f', 2));
    UpdatePaymentUi(&payment, btn, result);
    
    PayEnergyHeatBefore(tariff, inNormHeat, room, balance, paid, payment, btn, tariff);
    PayEnergyHeatBefore(tariff, inNormHeat, room, balance, paid, payment, btn, inNormHeat);
    PayEnergyHeatBefore(tariff, inNormHeat, room, balance, paid, payment, btn, balance);
    PayEnergyHeatBefore(tariff, inNormHeat, room, balance, paid, payment, btn, paid);
    PayEnergyHeatBefore(tariff, inNormHeat, room, balance, paid, payment, btn, room);
}

void PayHeatColdWaterBefore(QLineEdit &balance, QLineEdit &paid, QLineEdit &tariff, QLineEdit &inNormHWater, QLineEdit &before, QLineEdit &after, QLabel &payment, QPushButton* btn, QLineEdit &var) {
    QObject::connect(&var, &QLineEdit::textChanged, [&tariff, &inNormHWater, &balance, &paid, &before, &after, &payment, btn] () {
        double balanceTemp = balance.text().replace(',', '.').toDouble();
        double paidTemp = paid.text().replace(',', '.').toDouble();
        double tariffTemp = tariff.text().replace(',', '.').toDouble();
        double inNormHWaterTemp = inNormHWater.text().replace(',', '.').toDouble();
        unsigned short beforeTemp = before.text().toUShort();
        unsigned short afterTemp = after.text().toUShort();
        double result = (balanceTemp - paidTemp) + ((inNormHWaterTemp * (afterTemp - beforeTemp)) * tariffTemp);
        //payment.setText(QString::number(result, 'f', 2));
        UpdatePaymentUi(&payment, btn, result);
    });
}
void PayHeatColdWater(QLineEdit &balance, QLineEdit &paid, QLineEdit &tariff, QLineEdit &inNormHWater, QLineEdit &before, QLineEdit &after, QLabel &payment, QPushButton* btn) {
    
    double result = (balance.text().replace(',', '.').toDouble() - paid.text().replace(',', '.').toDouble()) + ((inNormHWater.text().replace(',', '.').toDouble() * (after.text().toUShort() - before.text().toUShort())) * tariff.text().replace(',', '.').toDouble());
    //payment.setText(QString::number(result, 'f', 2));
    UpdatePaymentUi(&payment, btn, result);

    PayHeatColdWaterBefore(balance, paid, tariff, inNormHWater, before, after, payment, btn, tariff);
    PayHeatColdWaterBefore(balance, paid, tariff, inNormHWater, before, after, payment, btn, inNormHWater);
    PayHeatColdWaterBefore(balance, paid, tariff, inNormHWater, before, after, payment, btn, balance);
    PayHeatColdWaterBefore(balance, paid, tariff, inNormHWater, before, after, payment, btn, paid);
    PayHeatColdWaterBefore(balance, paid, tariff, inNormHWater, before, after, payment, btn, before);
    PayHeatColdWaterBefore(balance, paid, tariff, inNormHWater, before, after, payment, btn, after);
}

void WaterBefore(QLineEdit &balance, QLineEdit &paid, QLineEdit &tariff, QLineEdit &before, QLineEdit &after, QLabel &payment, QPushButton* btn, QLineEdit &var) {
    QObject::connect(&var, &QLineEdit::textChanged, [&tariff, &balance, &paid, &before, &after, &payment, btn] () {
        double balanceTemp = balance.text().replace(',', '.').toDouble();
        double paidTemp = paid.text().replace(',', '.').toDouble();
        double tariffTemp = tariff.text().replace(',', '.').toDouble();
        unsigned short beforeTemp = before.text().toUShort();
        unsigned short afterTemp = after.text().toUShort();
        double result = (balanceTemp - paidTemp) + ((afterTemp - beforeTemp) * tariffTemp);
        //payment.setText(QString::number(result, 'f', 2));
        UpdatePaymentUi(&payment, btn, result);
    });
}
void Water(QLineEdit &balance, QLineEdit &paid, QLineEdit &tariff, QLineEdit &before, QLineEdit &after, QLabel &payment, QPushButton* btn) {
    
    double result = (balance.text().replace(',', '.').toDouble() - paid.text().replace(',', '.').toDouble()) + ((after.text().toUShort() - before.text().toUShort()) * tariff.text().replace(',', '.').toDouble());
    //payment.setText(QString::number(result, 'f', 2));
    UpdatePaymentUi(&payment, btn, result);
    
    WaterBefore(balance, paid, tariff, before, after, payment, btn, tariff);
    WaterBefore(balance, paid, tariff, before, after, payment, btn, balance);
    WaterBefore(balance, paid, tariff, before, after, payment, btn, paid);
    WaterBefore(balance, paid, tariff, before, after, payment, btn, before);
    WaterBefore(balance, paid, tariff, before, after, payment, btn, after);
}

void DrainageBefore(QLineEdit &balance, QLineEdit &paid, QLineEdit &tariff, QLabel &rate, QLabel &payment, QPushButton* btn, QLineEdit &var) {
    QObject::connect(&var, &QLineEdit::textChanged, [&tariff, &balance, &paid, &rate, &payment, btn] () {
        double balanceTemp = balance.text().replace(',', '.').toDouble();
        double paidTemp = paid.text().replace(',', '.').toDouble();
        double tariffTemp = tariff.text().replace(',', '.').toDouble();
        unsigned short rateTemp = rate.text().toUShort();
        double result = (balanceTemp - paidTemp) + (rateTemp * tariffTemp);
        //payment.setText(QString::number(result, 'f', 2));
        UpdatePaymentUi(&payment, btn, result);
    });
}
void Drainage(QLineEdit &balance, QLineEdit &paid, QLineEdit &tariff, QLineEdit &beforeCold, QLineEdit &afterCold, QLineEdit &beforeHot, QLineEdit &afterHot, QLabel &rate, QLabel &payment, QPushButton* btn) {
    
    double result = (balance.text().replace(',', '.').toDouble() - paid.text().replace(',', '.').toDouble()) + (rate.text().toUShort() * tariff.text().replace(',', '.').toDouble());
    //payment.setText(QString::number(result, 'f', 2));
    UpdatePaymentUi(&payment, btn, result);
    
    DrainageBefore(balance, paid, tariff, rate, payment, btn, tariff);
    DrainageBefore(balance, paid, tariff, rate, payment, btn, balance);
    DrainageBefore(balance, paid, tariff, rate, payment, btn, paid);
    DrainageBefore(balance, paid, tariff, rate, payment, btn, beforeCold);
    DrainageBefore(balance, paid, tariff, rate, payment, btn, afterCold);
    DrainageBefore(balance, paid, tariff, rate, payment, btn, beforeHot);
    DrainageBefore(balance, paid, tariff, rate, payment, btn, afterHot);
}

void c_U_B_MainWindow::SaveToFile() {
    std::ofstream fileCreate(GetConfigPath());//, std::ios::app);
    if (!fileCreate.is_open()) 
        return;

    /*for (const auto& pair : dataFile) {
        if (pair.second != "0" && pair.second != "No") {
            fileCreate << pair.first << ' ' << pair.second << '\n';
        }
    } */   
    for (std::unordered_map<std::string, std::string>::iterator it = dataContainer.begin(); it != dataContainer.end(); ++it) // вспомнить про auto и сделать как см. выше
        if (it->second != "0" && it->second != "No")
            fileCreate << it->first + ' ' << it->second + '\n';
    fileCreate.close();
}

void c_U_B_MainWindow::OpenRequisitesDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Реквизиты получателей платежей");
    dialog.resize(450, 520);

    QVBoxLayout* mainLayout = new QVBoxLayout(&dialog);

    // Читаем значение из dataContainer (возвращаем пробелы вместо '_')
    auto getVal = [this](const std::string& key, const QString& defVal = "") -> QString {
        if (dataContainer.count(key) > 0 && dataContainer[key] != "0") {
            return QString::fromStdString(dataContainer[key]).replace('_', ' ');
        }
        return defVal;
    };

    // --- Блок 1: Водоканал ---
    QGroupBox* gbVod = new QGroupBox("ООО \"Водоканал\" (ХВС и Водоотведение)", &dialog);
    QFormLayout* formVod = new QFormLayout(gbVod);

    QLineEdit* edVodName = new QLineEdit(getVal("vod_name", "ООО \"Водоканал\""), gbVod);
    QLineEdit* edVodInn  = new QLineEdit(getVal("vod_inn"), gbVod);
    QLineEdit* edVodAcc  = new QLineEdit(getVal("vod_acc"), gbVod);
    QLineEdit* edVodBank = new QLineEdit(getVal("vod_bank"), gbVod);
    QLineEdit* edVodBic  = new QLineEdit(getVal("vod_bic"), gbVod);
    QLineEdit* edVodCorr = new QLineEdit(getVal("vod_corr"), gbVod);
    QLineEdit* edVodPers = new QLineEdit(getVal("vod_pers"), gbVod);

    formVod->addRow("Получатель:", edVodName);
    formVod->addRow("ИНН:", edVodInn);
    formVod->addRow("Расч. счёт:", edVodAcc);
    formVod->addRow("Банк:", edVodBank);
    formVod->addRow("БИК:", edVodBic);
    formVod->addRow("Корр. счёт:", edVodCorr);
    formVod->addRow("Ваш лицевой счёт:", edVodPers);

    // --- Блок 2: ТЭК ---
    QGroupBox* gbTek = new QGroupBox("АО \"ТЭК\" (ГВС и Отопление)", &dialog);
    QFormLayout* formTek = new QFormLayout(gbTek);

    QLineEdit* edTekName = new QLineEdit(getVal("tek_name", "АО \"ТЭК\""), gbTek);
    QLineEdit* edTekInn  = new QLineEdit(getVal("tek_inn"), gbTek);
    QLineEdit* edTekAcc  = new QLineEdit(getVal("tek_acc"), gbTek);
    QLineEdit* edTekBank = new QLineEdit(getVal("tek_bank"), gbTek);
    QLineEdit* edTekBic  = new QLineEdit(getVal("tek_bic"), gbTek);
    QLineEdit* edTekCorr = new QLineEdit(getVal("tek_corr"), gbTek);
    QLineEdit* edTekPers = new QLineEdit(getVal("tek_pers"), gbTek);

    formTek->addRow("Получатель:", edTekName);
    formTek->addRow("ИНН:", edTekInn);
    formTek->addRow("Расч. счёт:", edTekAcc);
    formTek->addRow("Банк:", edTekBank);
    formTek->addRow("БИК:", edTekBic);
    formTek->addRow("Корр. счёт:", edTekCorr);
    formTek->addRow("Ваш лицевой счёт:", edTekPers);

    // --- Валидаторы ввода (привязаны к &dialog, удалятся сами) ---
    auto* valInn      = new QRegularExpressionValidator(QRegularExpression("^\\d{0,12}$"), &dialog);
    auto* valBic      = new QRegularExpressionValidator(QRegularExpression("^\\d{0,9}$"), &dialog);
    auto* valAcc      = new QRegularExpressionValidator(QRegularExpression("^\\d{0,20}$"), &dialog);
    auto* valSafeText = new QRegularExpressionValidator(QRegularExpression("^[^|]{0,100}$"), &dialog);

    edVodName->setValidator(valSafeText);
    edVodBank->setValidator(valSafeText);
    edVodPers->setValidator(valSafeText);
    edVodInn->setValidator(valInn);
    edVodBic->setValidator(valBic);
    edVodAcc->setValidator(valAcc);
    edVodCorr->setValidator(valAcc);

    edTekName->setValidator(valSafeText);
    edTekBank->setValidator(valSafeText);
    edTekPers->setValidator(valSafeText);
    edTekInn->setValidator(valInn);
    edTekBic->setValidator(valBic);
    edTekAcc->setValidator(valAcc);
    edTekCorr->setValidator(valAcc);

    // --- Кнопки ОК / Отмена с проверкой длины при нажатии ОК ---
    QDialogButtonBox* btnBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);

    QObject::connect(btnBox, &QDialogButtonBox::accepted, [&]() {
        auto isValidLen = [](QLineEdit* ed, int len1, int len2 = -1) {
            int l = ed->text().length();
            return l == 0 || l == len1 || l == len2;
        };

        if (!isValidLen(edVodInn, 10, 12) || !isValidLen(edTekInn, 10, 12)) {
            QMessageBox::warning(&dialog, "Ошибка в реквизитах", "ИНН должен содержать 10 или 12 цифр (или быть пустым).");
            return;
        }
        if (!isValidLen(edVodBic, 9) || !isValidLen(edTekBic, 9)) {
            QMessageBox::warning(&dialog, "Ошибка в реквизитах", "БИК банка должен содержать ровно 9 цифр (или быть пустым).");
            return;
        }
        if (!isValidLen(edVodAcc, 20) || !isValidLen(edVodCorr, 20) ||
            !isValidLen(edTekAcc, 20) || !isValidLen(edTekCorr, 20)) {
            QMessageBox::warning(&dialog, "Ошибка в реквизитах", "Расчётный и корреспондентский счета должны содержать ровно 20 цифр.");
            return;
        }

        dialog.accept();
    });

    QObject::connect(btnBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    mainLayout->addWidget(gbVod);
    mainLayout->addWidget(gbTek);
    mainLayout->addWidget(btnBox);

    // --- Сохранение в dataContainer при нажатии ОК ---
    if (dialog.exec() == QDialog::Accepted) {
        auto saveVal = [this](const std::string& key, QLineEdit* edit) {
            QString text = edit->text().trimmed().replace(' ', '_');
            dataContainer[key] = text.isEmpty() ? "0" : text.toStdString();
        };

        saveVal("vod_name", edVodName);
        saveVal("vod_inn",  edVodInn);
        saveVal("vod_acc",  edVodAcc);
        saveVal("vod_bank", edVodBank);
        saveVal("vod_bic",  edVodBic);
        saveVal("vod_corr", edVodCorr);
        saveVal("vod_pers", edVodPers);

        saveVal("tek_name", edTekName);
        saveVal("tek_inn",  edTekInn);
        saveVal("tek_acc",  edTekAcc);
        saveVal("tek_bank", edTekBank);
        saveVal("tek_bic",  edTekBic);
        saveVal("tek_corr", edTekCorr);
        saveVal("tek_pers", edTekPers);
    }
}

void c_U_B_MainWindow::ShowPaymentQr(const QString& serviceTitle, const std::string& prefix, QLabel* sumLabel) {
    if (!sumLabel) return;

    // 1. Читаем рассчитанную сумму из QLabel и переводим в копейки
    double amountRub = sumLabel->text().replace(',', '.').toDouble();
    long long sumKopecks = qRound64(amountRub * 100.0);

    if (sumKopecks <= 0) {
        QMessageBox::information(this, "Оплата не требуется", "Сумма к оплате равна нулю или отрицательна.");
        return;
    }

    // 2. Достаём реквизиты из dataContainer (возвращая пробелы вместо '_')
    auto getReq = [this, &prefix](const std::string& field) -> QString {
        std::string key = prefix + "_" + field;
        if (dataContainer.count(key) > 0 && dataContainer[key] != "0") {
            return QString::fromStdString(dataContainer[key]).replace('_', ' ');
        }
        return "";
    };

    QString name       = getReq("name");
    QString personalAcc = getReq("acc");
    QString bankName   = getReq("bank");
    QString bic        = getReq("bic");
    QString correspAcc = getReq("corr");
    QString inn        = getReq("inn");
    QString persAcc    = getReq("pers");

    // Проверяем, что хотя бы основные реквизиты заполнены
    if (personalAcc.isEmpty() || inn.isEmpty() || bic.isEmpty()) {
        QMessageBox::warning(this, "Нет реквизитов", "Сначала заполните реквизиты в меню «Реквизиты -> Настроить реквизиты...»");
        return;
    }

    // 3. Собираем строку по стандарту ГОСТ Р 56042-2014
    QString payload = QString(
        "ST00012|Name=%1|PersonalAcc=%2|BankName=%3|BIC=%4|CorrespAcc=%5|PayeeINN=%6|PersAcc=%7|Purpose=%8|Sum=%9"
    ).arg(name, personalAcc, bankName, bic, correspAcc, inn, persAcc, serviceTitle)
     .arg(sumKopecks);

    // 4. Генерируем матрицу QR-кода (обязательно в UTF-8 для кириллицы)
    QByteArray utf8Data = payload.toUtf8();
    qrcodegen::QrCode qr = qrcodegen::QrCode::encodeText(
        utf8Data.constData(), qrcodegen::QrCode::Ecc::MEDIUM
    );

    // 5. Рисуем QR-код на QImage (белая рамка 4 модуля обязательна для сканера)
    int border = 4;
    int scale = 6;
    int imgSize = (qr.getSize() + border * 2) * scale;

    QImage image(imgSize, imgSize, QImage::Format_RGB32);
    image.fill(Qt::white);

    QPainter painter(&image);
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::black);

    for (int y = 0; y < qr.getSize(); y++) {
        for (int x = 0; x < qr.getSize(); x++) {
            if (qr.getModule(x, y)) {
                painter.drawRect((x + border) * scale, (y + border) * scale, scale, scale);
            }
        }
    }
    painter.end();

    // 6. Показываем всплывающее окно с картинкой
    QDialog dialog(this);
    dialog.setWindowTitle("Оплата: " + serviceTitle);
    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    QLabel* qrLabel = new QLabel(&dialog);
    qrLabel->setPixmap(QPixmap::fromImage(image));
    qrLabel->setAlignment(Qt::AlignCenter);

    QLabel* infoLabel = new QLabel(
        QString("<b>%1</b><br>Получатель: %2<br>Сумма: <b>%3 руб.</b><br><br>Отсканируйте код в приложении СберБанк Онлайн")
        .arg(serviceTitle, name, QString::number(amountRub, 'f', 2)), &dialog
    );
    infoLabel->setAlignment(Qt::AlignCenter);

    layout->addWidget(qrLabel);
    layout->addWidget(infoLabel);
    dialog.exec();
}

void ShowAboutDialog(QWidget* parent) {
    QMessageBox::about(parent, "О программе",
        "<h3>Учёт и оплата водоснабжения и тепла</h3>"
        "<p>Версия 1.1 (Демо-версия)</p>"
        "<p>Расчёт коммунальных платежей за воду и отопление с генерацией "
        "платёжных QR-кодов по стандарту <b>ГОСТ Р 56042-2014</b> для СберБанк Онлайн.</p>"
        "<p><b>Технологии:</b> C++17, Qt 5, CMake</p>"
        "<hr>"
        "<p><b>Автор:</b> © 2025–2026 Станислав Горячев. Все права защищены.</p>"
        "<p>По вопросам полной версии, доработки ПО и сотрудничества:<br>"
        //"MAX / Тел.: <b>+* (***) ***-**-**</b><br>"
        "MAX: <a href=\"https://max.ru/u/f9LHodD0cOLmsuhSv3bRjpMLz8d_4BcIM5ZSq1QRaXwgGQd7C3RTqtWwPc0\">Написать в MAX</a><br>"
        "Telegram: <a href=\"https://https://t.me/stas_goria4ev\">@stas_goria4ev</a><br>"
        "E-mail: <a href=\"mailto:stas.goria4ev@mail.ru\">stas.goria4ev@mail.ru</a></p>"
    );
}

void c_U_B_MainWindow::CheckTrialPeriod() {
    // Задаём жёсткую дату окончания тестового периода (Год, Месяц, День)
    const QDate expireDate(2027, 3, 21);

    // Вспомогательная лямбда блокировки программы по истечении срока
    auto blockIfExpired = [this, expireDate](const QDate& actualDate) {
        if (actualDate.isValid() && actualDate > expireDate) {
            this->setEnabled(false); // Блокируем весь интерфейс
            
            QMessageBox msgBox(this);
            msgBox.setIcon(QMessageBox::Critical);
            msgBox.setWindowTitle("Тестовый период завершён");
            // Разрешаем выделять и копировать текст мышкой
            msgBox.setTextInteractionFlags(Qt::TextSelectableByMouse);
            msgBox.setText(
                "Срок действия демонстрационной версии программы истёк.\n\n"
                "Для получения полной версии или по вопросам сотрудничества свяжитесь с автором:\n"
                //"MAX / Тел.: +* (***) ***-**-**\n"
                "MAX: https://clck.ru/3XnBBC\n"
                "Telegram: @stas_goria4ev (https://t.me/stas_goria4ev)\n"
                "E-mail: stas.goria4ev@mail.ru"
            );
            msgBox.exec();

            QApplication::quit(); // Закрываем программу
        }
    };

    // 1. Сразу проверяем локальную дату ПК (на случай, если интернета нет, а дата уже прошла)
    blockIfExpired(QDate::currentDate());

    // 2. Делаем фоновый запрос к серверу для получения реального мирового времени (защита от перевода часов)
    auto* manager = new QNetworkAccessManager(this);
    QNetworkRequest request(QUrl("http://ya.ru")); // или QNetworkRequest request(QUrl("http://msftconnecttest.com")); // Используем лёгкий HTTP-адрес без SSL-рукопожатия и ставим таймаут
    QNetworkReply* reply = manager->head(request);

    QObject::connect(reply, &QNetworkReply::finished, [reply, blockIfExpired]() {
        if (reply->error() == QNetworkReply::NoError) {
            // Заголовок Date приходит в стандартном формате RFC 2822, например: "Thu, 17 Dec 2026 06:10:00 GMT"
            QString dateHeader = QString::fromLatin1(reply->rawHeader("Date"));
            // Парсим дату в английской локали
            QDateTime serverDateTime = QLocale(QLocale::English).toDateTime(
                dateHeader.mid(5, 20), "dd MMM yyyy HH:mm:ss"
            );
            if (serverDateTime.isValid()) {
                blockIfExpired(serverDateTime.date());
            }
        }
        reply->deleteLater();
    });
}

std::string c_U_B_MainWindow::GetConfigPath() {
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir().mkpath(dir); // Создаст папку в AppData (Windows) или ~/.config (Linux)
    return (dir + "/calcUtilBills.ini").toStdString();
}

int main(int argc, char *argv[]) {
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    
    QApplication a(argc, argv);

    a.setWindowIcon(QIcon(":/icons/app_icon.png"));
    
    QCoreApplication::setApplicationName("CalcUtilBills");
    
    c_U_B_MainWindow window(nullptr);
    Ui::MainWindow form;
    form.setupUi(&window);
    QObject::connect(form.actionRequisites, &QAction::triggered, [&window]() {
    window.OpenRequisitesDialog();
});
    
    window.lineEdit = form.lineEdit;        // Тарифы Холодная вода
    window.lineEdit_2 = form.lineEdit_2;    // Тарифы Водоотведение 
    window.lineEdit_3 = form.lineEdit_3;    // Тарифы Горячая вода
    window.lineEdit_8 = form.lineEdit_8;    // Тарифы Энергия на горячую воду
    window.lineEdit_10 = form.lineEdit_10;  // Тарифы Энергия на отопление
    //---------Норм.потребления комм.услуг-----------------------------
    window.lineEdit_19 = form.lineEdit_19; window.checkBox_10 = form.checkBox_10;   // горячая вода 
    window.lineEdit_20 = form.lineEdit_20; window.checkBox_11 = form.checkBox_11;   // отопление
    //---------/Норм.потребления комм.услуг-----------------------------
    window.lineEdit_13 = form.lineEdit_13;  // Площадь квартриры
    
    window.checkBox = form.checkBox;        // галочка Холодная вода
    window.checkBox_2 = form.checkBox_2;    // галочка Водоотведение
    window.checkBox_3 = form.checkBox_3;    // галочка Горячая вода
    window.checkBox_4 = form.checkBox_4;    // галочка Энергия на горячую воду
    window.checkBox_5 = form.checkBox_5;    // галочка Энергия на отопление
    window.checkBox_6 = form.checkBox_6;    // галочка Площадь квартриры

    //---------Остаток-------------------------------------------------
    window.lineEdit_4 = form.lineEdit_4;    // Холодная вода
    window.lineEdit_5 = form.lineEdit_5;    // Водоотведение
    window.lineEdit_6 = form.lineEdit_6;    // Горячая вода
    window.lineEdit_11 = form.lineEdit_11;  // Энергия на горячую воду
    window.lineEdit_12 = form.lineEdit_12;  // Остаток Энергия на отопление
    //---------/Остаток------------------------------------------------
    //---------Оплачено------------------------------------------------
    window.lineEdit_26 = form.lineEdit_26;  // Холодная вода
    window.lineEdit_27 = form.lineEdit_27;  // Водоотведение
    window.lineEdit_28 = form.lineEdit_28;  // Горячая вода
    window.lineEdit_29 = form.lineEdit_29;  // Энергия на горячую воду
    window.lineEdit_30 = form.lineEdit_30;  // Энергия на отопление
    //---------/Оплачено-----------------------------------------------

    window.lineEdit_7 = form.lineEdit_7;    // Показания Холодная Было
    window.lineEdit_9 = form.lineEdit_9;    // Показания Горячая Было
    window.lineEdit_14 = form.lineEdit_14;  // Показания Холодная Стало
    window.lineEdit_15 = form.lineEdit_15;  // Показания Горячая Стало

    window.label_19 = form.label_19;        // Расход Горячая вода
    window.label_20 = form.label_20;        // Расход Холодная вода
    window.label_22 = form.label_22;         // Расход Водоотведение

    //---------Платежи------------------------------------------------
    window.label_38 = form.label_38;    // холодная
    window.label_37 = form.label_37;    // водоотведение
    window.label_36 = form.label_36;    // холодное на горячее
    window.label_35 = form.label_35;    // энергия на горячее
    window.label_34 = form.label_34;    // отопление
    //---------/Платежи------------------------------------------------

    window.LoadFromFile();
    window.LineEdit(*window.lineEdit_2, "lineEdit_2");

    //---------Норм.потребления комм.услуг-----------------------------
    window.LineEdit(*window.lineEdit_19, "lineEdit_19"); window.CheckBox(*window.checkBox_10, "checkBox_10", *window.lineEdit_19);    // горячая вода 
    window.LineEdit(*window.lineEdit_20, "lineEdit_20"); window.CheckBox(*window.checkBox_11, "checkBox_11", *window.lineEdit_20);    // отопление
    //---------/Норм.потребления комм.услуг-----------------------------

    //LineEditClone(*window.lineEdit, "lineEdit", *window.lineEdit_3, "lineEdit_3");
    window.LineEditClone(*window.lineEdit, "lineEdit", *window.lineEdit_3);
    //LineEditClone(*window.lineEdit_8, "lineEdit_8", *window.lineEdit_10, "lineEdit_10");
    window.LineEditClone(*window.lineEdit_8, "lineEdit_8", *window.lineEdit_10);
    window.LineEdit(*window.lineEdit_13, "lineEdit_13"); 
    window.CheckBox(*window.checkBox_2, "checkBox_2", *window.lineEdit_2);
    //CheckBoxClone(*window.checkBox, "checkBox", *window.lineEdit, *window.checkBox_3, "checkBox_3", *window.lineEdit_3);
    window.CheckBoxClone(*window.checkBox, "checkBox", *window.lineEdit, *window.checkBox_3, *window.lineEdit_3);
    //CheckBoxClone(*window.checkBox_4, "checkBox_4", *window.lineEdit_8, *window.checkBox_5, "checkBox_5", *window.lineEdit_10);
    window.CheckBoxClone(*window.checkBox_4, "checkBox_4", *window.lineEdit_8, *window.checkBox_5, *window.lineEdit_10);
    window.CheckBox(*window.checkBox_6, "checkBox_6", *window.lineEdit_13);

    //---------Остаток-------------------------------------------------
    window.LineEdit(*window.lineEdit_4, "lineEdit_4");     // Холодная вода
    window.LineEdit(*window.lineEdit_5, "lineEdit_5");     // Водоотведение
    window.LineEdit(*window.lineEdit_6, "lineEdit_6");     // Горячая вода
    window.LineEdit(*window.lineEdit_11, "lineEdit_11");   // Энергия на горячую воду
    window.LineEdit(*window.lineEdit_12, "lineEdit_12");   // Энергия на отопление
    //---------/Остаток------------------------------------------------
    //---------Оплачено------------------------------------------------
    window.LineEdit(*window.lineEdit_26, "lineEdit_26");   // Холодная вода
    window.LineEdit(*window.lineEdit_27, "lineEdit_27");   // Водоотведение
    window.LineEdit(*window.lineEdit_28, "lineEdit_28");   // Горячая вода
    window.LineEdit(*window.lineEdit_29, "lineEdit_29");   // Энергия на горячую воду
    window.LineEdit(*window.lineEdit_30, "lineEdit_30");   // Энергия на отопление
    //---------/Оплачено-----------------------------------------------

    window.LineEdit(*window.lineEdit_7, "lineEdit_7");
    window.LineEdit(*window.lineEdit_9, "lineEdit_9");
    window.LineEdit(*window.lineEdit_14, "lineEdit_14");
    window.LineEdit(*window.lineEdit_15, "lineEdit_15");

    //---------Расход воды и Водоотведение------------------------------------------------
    ColdAndHotRate(*window.lineEdit_7, *window.lineEdit_14, *window.label_20, *window.label_19, *window.label_22); //расчёт Расхода Холодной воды 
    ColdAndHotRate(*window.lineEdit_9, *window.lineEdit_15, *window.label_19, *window.label_20, *window.label_22); //расчёт Расхода Горячей воды 
    //---------/Расход воды и Водоотведение-----------------------------------------------

    //PayEnergyHeat(*window.lineEdit_10, *window.lineEdit_13, *window.lineEdit_12, *window.lineEdit_30, *window.label_34);    //платёж Тепловая энергия на отопление
    PayEnergyHeat(*window.lineEdit_10, *window.lineEdit_20, *window.lineEdit_13, *window.lineEdit_12, *window.lineEdit_30, *window.label_34, form.btnQrHeat);    //платёж Тепловая энергия на отопление
    PayHeatColdWater(*window.lineEdit_11, *window.lineEdit_29, *window.lineEdit_8, *window.lineEdit_19, *window.lineEdit_9, *window.lineEdit_15, *window.label_35, form.btnQrHotEnergy); // платёж Энергии на подогрев воды
    Water(*window.lineEdit_6, *window.lineEdit_28, *window.lineEdit_3, *window.lineEdit_9, *window.lineEdit_15, *window.label_36, form.btnQrHotCold); // горячая вода
    Water(*window.lineEdit_4, *window.lineEdit_26, *window.lineEdit, *window.lineEdit_7, *window.lineEdit_14, *window.label_38, form.btnQrCold); // холодная вода
    Drainage(*window.lineEdit_5, *window.lineEdit_27, *window.lineEdit_2, *window.lineEdit_7, *window.lineEdit_14, *window.lineEdit_9, *window.lineEdit_15, *window.label_22, *window.label_37, form.btnQrDrainage); // водоотведение

    // ООО "Водоканал" (префикс "vod"):
QObject::connect(form.btnQrCold, &QPushButton::clicked, [&window]() {
    window.ShowPaymentQr("Холодное водоснабжение", "vod", window.label_38);
});
QObject::connect(form.btnQrDrainage, &QPushButton::clicked, [&window]() {
    window.ShowPaymentQr("Водоотведение", "vod", window.label_37);
});
QObject::connect(form.btnQrHotCold, &QPushButton::clicked, [&window]() {
    window.ShowPaymentQr("ХВС на горячее водоснабжение", "vod", window.label_36);
});

// АО "ТЭК" (префикс "tek"):
QObject::connect(form.btnQrHotEnergy, &QPushButton::clicked, [&window]() {
    window.ShowPaymentQr("Тепловая энергия на ГВС", "tek", window.label_35);
});
QObject::connect(form.btnQrHeat, &QPushButton::clicked, [&window]() {
    window.ShowPaymentQr("Тепловая энергия на отопление", "tek", window.label_34);
});

QObject::connect(form.actionAbout, &QMenu::aboutToShow, [&window]() {
    ShowAboutDialog(&window);
});

    window.resize(1265, 661);
    window.show();
    //window.CheckTrialPeriod(); // Проверяем срок действия при запуске
    QTimer::singleShot(500, &window, &c_U_B_MainWindow::CheckTrialPeriod);  // Проверяем срок действия при запуске

    int result = QApplication::exec();
    window.SaveToFile(); // Сохраняем карту на диск
    return result;
}
