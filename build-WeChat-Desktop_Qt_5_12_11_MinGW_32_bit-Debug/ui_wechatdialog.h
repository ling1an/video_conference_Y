/********************************************************************************
** Form generated from reading UI file 'wechatdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.11
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WECHATDIALOG_H
#define UI_WECHATDIALOG_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WeChatDialog
{
public:
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QToolButton *pb_join;
    QToolButton *pb_create;
    QToolButton *pb_tool3;
    QWidget *widget1;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *pb_icon;
    QLabel *lb_name;
    QPushButton *pb_set;

    void setupUi(QDialog *WeChatDialog)
    {
        if (WeChatDialog->objectName().isEmpty())
            WeChatDialog->setObjectName(QString::fromUtf8("WeChatDialog"));
        WeChatDialog->resize(450, 600);
        WeChatDialog->setMinimumSize(QSize(450, 600));
        WeChatDialog->setMaximumSize(QSize(450, 600));
        QFont font;
        font.setFamily(QString::fromUtf8("\351\273\221\344\275\223"));
        font.setPointSize(15);
        WeChatDialog->setFont(font);
        WeChatDialog->setStyleSheet(QString::fromUtf8("background-color: rgb(60, 60, 60);\n"
"color: rgb(255, 255, 255);"));
        scrollArea = new QScrollArea(WeChatDialog);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        scrollArea->setGeometry(QRect(-1, 189, 451, 411));
        scrollArea->setFrameShape(QFrame::NoFrame);
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 451, 411));
        scrollArea->setWidget(scrollAreaWidgetContents);
        widget = new QWidget(WeChatDialog);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(0, 90, 451, 101));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        pb_join = new QToolButton(widget);
        pb_join->setObjectName(QString::fromUtf8("pb_join"));
        pb_join->setMinimumSize(QSize(88, 77));
        pb_join->setMaximumSize(QSize(88, 77));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\345\256\213\344\275\223"));
        font1.setPointSize(10);
        pb_join->setFont(font1);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/images/color.png"), QSize(), QIcon::Normal, QIcon::Off);
        pb_join->setIcon(icon);
        pb_join->setIconSize(QSize(50, 50));
        pb_join->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        pb_join->setAutoRaise(true);

        horizontalLayout->addWidget(pb_join);

        pb_create = new QToolButton(widget);
        pb_create->setObjectName(QString::fromUtf8("pb_create"));
        pb_create->setMinimumSize(QSize(88, 77));
        pb_create->setMaximumSize(QSize(88, 77));
        pb_create->setFont(font1);
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/images/ok.png"), QSize(), QIcon::Normal, QIcon::Off);
        pb_create->setIcon(icon1);
        pb_create->setIconSize(QSize(55, 55));
        pb_create->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        pb_create->setAutoRaise(true);

        horizontalLayout->addWidget(pb_create);

        pb_tool3 = new QToolButton(widget);
        pb_tool3->setObjectName(QString::fromUtf8("pb_tool3"));
        pb_tool3->setMinimumSize(QSize(88, 77));
        pb_tool3->setMaximumSize(QSize(88, 77));
        pb_tool3->setFont(font1);
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/images/hat.png"), QSize(), QIcon::Normal, QIcon::Off);
        pb_tool3->setIcon(icon2);
        pb_tool3->setIconSize(QSize(25, 25));
        pb_tool3->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        pb_tool3->setAutoRaise(true);

        horizontalLayout->addWidget(pb_tool3);

        widget1 = new QWidget(WeChatDialog);
        widget1->setObjectName(QString::fromUtf8("widget1"));
        widget1->setGeometry(QRect(-10, 10, 461, 71));
        horizontalLayout_2 = new QHBoxLayout(widget1);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        pb_icon = new QPushButton(widget1);
        pb_icon->setObjectName(QString::fromUtf8("pb_icon"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/tx/13.png"), QSize(), QIcon::Normal, QIcon::Off);
        pb_icon->setIcon(icon3);
        pb_icon->setIconSize(QSize(60, 60));
        pb_icon->setFlat(true);

        horizontalLayout_2->addWidget(pb_icon);

        lb_name = new QLabel(widget1);
        lb_name->setObjectName(QString::fromUtf8("lb_name"));
        QFont font2;
        font2.setFamily(QString::fromUtf8("\345\256\213\344\275\223"));
        font2.setPointSize(20);
        lb_name->setFont(font2);

        horizontalLayout_2->addWidget(lb_name);

        pb_set = new QPushButton(widget1);
        pb_set->setObjectName(QString::fromUtf8("pb_set"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/images/sett.png"), QSize(), QIcon::Normal, QIcon::Off);
        pb_set->setIcon(icon4);
        pb_set->setFlat(true);

        horizontalLayout_2->addWidget(pb_set);


        retranslateUi(WeChatDialog);

        QMetaObject::connectSlotsByName(WeChatDialog);
    } // setupUi

    void retranslateUi(QDialog *WeChatDialog)
    {
        WeChatDialog->setWindowTitle(QApplication::translate("WeChatDialog", "WeChatDialog", nullptr));
        pb_join->setText(QApplication::translate("WeChatDialog", "\345\212\240\345\205\245\344\274\232\350\256\256", nullptr));
        pb_create->setText(QApplication::translate("WeChatDialog", "\345\210\233\345\273\272\344\274\232\350\256\256", nullptr));
        pb_tool3->setText(QApplication::translate("WeChatDialog", "\344\274\232\345\221\230\345\205\205\345\200\274", nullptr));
        pb_icon->setText(QString());
        lb_name->setText(QApplication::translate("WeChatDialog", "\347\232\256\345\215\241\344\270\230", nullptr));
        pb_set->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class WeChatDialog: public Ui_WeChatDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WECHATDIALOG_H
