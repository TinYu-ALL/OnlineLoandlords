/********************************************************************************
** Form generated from reading UI file 'modechoose.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MODECHOOSE_H
#define UI_MODECHOOSE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ModeChoose
{
public:
    QHBoxLayout *horizontalLayout_3;
    QStackedWidget *stackedWidget;
    QWidget *page;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_2;
    QWidget *widget;
    QVBoxLayout *verticalLayout_3;
    QSpacerItem *verticalSpacer_15;
    QLabel *signal_mode;
    QSpacerItem *verticalSpacer_13;
    QPushButton *signalBtn;
    QSpacerItem *verticalSpacer_14;
    QSpacerItem *horizontalSpacer;
    QWidget *widget_2;
    QVBoxLayout *verticalLayout_2;
    QSpacerItem *verticalSpacer_10;
    QLabel *netMode;
    QSpacerItem *verticalSpacer_12;
    QPushButton *netBtn;
    QSpacerItem *verticalSpacer_11;
    QSpacerItem *horizontalSpacer_3;
    QWidget *page_2;
    QVBoxLayout *verticalLayout;
    QWidget *widget_7;
    QHBoxLayout *horizontalLayout_4;
    QSpacerItem *horizontalSpacer_4;
    QWidget *widget_3;
    QVBoxLayout *verticalLayout_4;
    QSpacerItem *verticalSpacer;
    QLabel *auto_room;
    QSpacerItem *verticalSpacer_2;
    QPushButton *autoBtn;
    QSpacerItem *verticalSpacer_3;
    QSpacerItem *horizontalSpacer_5;
    QWidget *widget_4;
    QVBoxLayout *verticalLayout_5;
    QSpacerItem *verticalSpacer_4;
    QLabel *manual_room;
    QSpacerItem *verticalSpacer_5;
    QPushButton *manualBtn;
    QSpacerItem *verticalSpacer_6;
    QSpacerItem *horizontalSpacer_6;
    QWidget *widget_5;
    QVBoxLayout *verticalLayout_6;
    QSpacerItem *verticalSpacer_7;
    QLabel *search_room;
    QSpacerItem *verticalSpacer_8;
    QPushButton *searchBtn;
    QSpacerItem *verticalSpacer_9;
    QSpacerItem *horizontalSpacer_7;
    QLabel *information;

    void setupUi(QDialog *ModeChoose)
    {
        if (ModeChoose->objectName().isEmpty())
            ModeChoose->setObjectName(QString::fromUtf8("ModeChoose"));
        ModeChoose->resize(763, 549);
        horizontalLayout_3 = new QHBoxLayout(ModeChoose);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        stackedWidget = new QStackedWidget(ModeChoose);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        page = new QWidget();
        page->setObjectName(QString::fromUtf8("page"));
        horizontalLayout = new QHBoxLayout(page);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer_2 = new QSpacerItem(220, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        widget = new QWidget(page);
        widget->setObjectName(QString::fromUtf8("widget"));
        verticalLayout_3 = new QVBoxLayout(widget);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalSpacer_15 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_15);

        signal_mode = new QLabel(widget);
        signal_mode->setObjectName(QString::fromUtf8("signal_mode"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(signal_mode->sizePolicy().hasHeightForWidth());
        signal_mode->setSizePolicy(sizePolicy);

        verticalLayout_3->addWidget(signal_mode);

        verticalSpacer_13 = new QSpacerItem(20, 25, QSizePolicy::Minimum, QSizePolicy::Fixed);

        verticalLayout_3->addItem(verticalSpacer_13);

        signalBtn = new QPushButton(widget);
        signalBtn->setObjectName(QString::fromUtf8("signalBtn"));

        verticalLayout_3->addWidget(signalBtn);

        verticalSpacer_14 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_14);


        horizontalLayout->addWidget(widget);

        horizontalSpacer = new QSpacerItem(219, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        widget_2 = new QWidget(page);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        verticalLayout_2 = new QVBoxLayout(widget_2);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalSpacer_10 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_10);

        netMode = new QLabel(widget_2);
        netMode->setObjectName(QString::fromUtf8("netMode"));
        sizePolicy.setHeightForWidth(netMode->sizePolicy().hasHeightForWidth());
        netMode->setSizePolicy(sizePolicy);

        verticalLayout_2->addWidget(netMode);

        verticalSpacer_12 = new QSpacerItem(20, 25, QSizePolicy::Minimum, QSizePolicy::Fixed);

        verticalLayout_2->addItem(verticalSpacer_12);

        netBtn = new QPushButton(widget_2);
        netBtn->setObjectName(QString::fromUtf8("netBtn"));

        verticalLayout_2->addWidget(netBtn);

        verticalSpacer_11 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_11);


        horizontalLayout->addWidget(widget_2);

        horizontalSpacer_3 = new QSpacerItem(220, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_3);

        stackedWidget->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName(QString::fromUtf8("page_2"));
        verticalLayout = new QVBoxLayout(page_2);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        widget_7 = new QWidget(page_2);
        widget_7->setObjectName(QString::fromUtf8("widget_7"));
        horizontalLayout_4 = new QHBoxLayout(widget_7);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalSpacer_4 = new QSpacerItem(126, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);

        widget_3 = new QWidget(widget_7);
        widget_3->setObjectName(QString::fromUtf8("widget_3"));
        verticalLayout_4 = new QVBoxLayout(widget_3);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalSpacer = new QSpacerItem(20, 132, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_4->addItem(verticalSpacer);

        auto_room = new QLabel(widget_3);
        auto_room->setObjectName(QString::fromUtf8("auto_room"));

        verticalLayout_4->addWidget(auto_room);

        verticalSpacer_2 = new QSpacerItem(20, 25, QSizePolicy::Minimum, QSizePolicy::Fixed);

        verticalLayout_4->addItem(verticalSpacer_2);

        autoBtn = new QPushButton(widget_3);
        autoBtn->setObjectName(QString::fromUtf8("autoBtn"));

        verticalLayout_4->addWidget(autoBtn);

        verticalSpacer_3 = new QSpacerItem(20, 132, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_4->addItem(verticalSpacer_3);


        horizontalLayout_4->addWidget(widget_3);

        horizontalSpacer_5 = new QSpacerItem(100, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_5);

        widget_4 = new QWidget(widget_7);
        widget_4->setObjectName(QString::fromUtf8("widget_4"));
        verticalLayout_5 = new QVBoxLayout(widget_4);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        verticalSpacer_4 = new QSpacerItem(20, 95, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_5->addItem(verticalSpacer_4);

        manual_room = new QLabel(widget_4);
        manual_room->setObjectName(QString::fromUtf8("manual_room"));

        verticalLayout_5->addWidget(manual_room);

        verticalSpacer_5 = new QSpacerItem(20, 25, QSizePolicy::Minimum, QSizePolicy::Fixed);

        verticalLayout_5->addItem(verticalSpacer_5);

        manualBtn = new QPushButton(widget_4);
        manualBtn->setObjectName(QString::fromUtf8("manualBtn"));

        verticalLayout_5->addWidget(manualBtn);

        verticalSpacer_6 = new QSpacerItem(20, 95, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_5->addItem(verticalSpacer_6);


        horizontalLayout_4->addWidget(widget_4);

        horizontalSpacer_6 = new QSpacerItem(126, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_6);

        widget_5 = new QWidget(widget_7);
        widget_5->setObjectName(QString::fromUtf8("widget_5"));
        verticalLayout_6 = new QVBoxLayout(widget_5);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        verticalSpacer_7 = new QSpacerItem(20, 95, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_6->addItem(verticalSpacer_7);

        search_room = new QLabel(widget_5);
        search_room->setObjectName(QString::fromUtf8("search_room"));

        verticalLayout_6->addWidget(search_room);

        verticalSpacer_8 = new QSpacerItem(20, 25, QSizePolicy::Minimum, QSizePolicy::Fixed);

        verticalLayout_6->addItem(verticalSpacer_8);

        searchBtn = new QPushButton(widget_5);
        searchBtn->setObjectName(QString::fromUtf8("searchBtn"));

        verticalLayout_6->addWidget(searchBtn);

        verticalSpacer_9 = new QSpacerItem(20, 95, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_6->addItem(verticalSpacer_9);


        horizontalLayout_4->addWidget(widget_5);

        horizontalSpacer_7 = new QSpacerItem(126, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_7);


        verticalLayout->addWidget(widget_7);

        information = new QLabel(page_2);
        information->setObjectName(QString::fromUtf8("information"));

        verticalLayout->addWidget(information);

        stackedWidget->addWidget(page_2);

        horizontalLayout_3->addWidget(stackedWidget);


        retranslateUi(ModeChoose);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(ModeChoose);
    } // setupUi

    void retranslateUi(QDialog *ModeChoose)
    {
        ModeChoose->setWindowTitle(QCoreApplication::translate("ModeChoose", "Dialog", nullptr));
        signal_mode->setText(QString());
        signalBtn->setText(QString());
        netMode->setText(QString());
        netBtn->setText(QString());
        auto_room->setText(QString());
        autoBtn->setText(QString());
        manual_room->setText(QString());
        manualBtn->setText(QString());
        search_room->setText(QString());
        searchBtn->setText(QString());
        information->setText(QCoreApplication::translate("ModeChoose", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ModeChoose: public Ui_ModeChoose {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MODECHOOSE_H
