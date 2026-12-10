#pragma once

#include <QWidget>
#include<QDialog>
#include<QHBoxLayout>
#include<QLabel>
#include <QTimer>
#include <QApplication>
#include <QScreen>
class Toast : public QDialog
{
    Q_OBJECT
public:
    Toast(const QString &text);
    static void showMessage(const QString &text);
};
