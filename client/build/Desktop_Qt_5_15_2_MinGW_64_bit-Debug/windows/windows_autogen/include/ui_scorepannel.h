/********************************************************************************
** Form generated from reading UI file 'scorepannel.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SCOREPANNEL_H
#define UI_SCOREPANNEL_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ScorePannel
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QLabel *robotLeft;
    QLabel *leftScore;
    QLabel *score1;
    QWidget *widget_2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *m_user;
    QLabel *mScore;
    QLabel *score2;
    QWidget *widget_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *robotRight;
    QLabel *rightScore;
    QLabel *score3;

    void setupUi(QWidget *ScorePannel)
    {
        if (ScorePannel->objectName().isEmpty())
            ScorePannel->setObjectName(QString::fromUtf8("ScorePannel"));
        ScorePannel->resize(284, 174);
        QFont font;
        font.setBold(false);
        ScorePannel->setFont(font);
        verticalLayout = new QVBoxLayout(ScorePannel);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        widget = new QWidget(ScorePannel);
        widget->setObjectName(QString::fromUtf8("widget"));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        robotLeft = new QLabel(widget);
        robotLeft->setObjectName(QString::fromUtf8("robotLeft"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Mistral"));
        font1.setPointSize(12);
        font1.setBold(false);
        robotLeft->setFont(font1);
        robotLeft->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        robotLeft->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(robotLeft);

        leftScore = new QLabel(widget);
        leftScore->setObjectName(QString::fromUtf8("leftScore"));
        leftScore->setFont(font1);
        leftScore->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        leftScore->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(leftScore);

        score1 = new QLabel(widget);
        score1->setObjectName(QString::fromUtf8("score1"));
        score1->setFont(font1);
        score1->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        score1->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(score1);


        verticalLayout->addWidget(widget);

        widget_2 = new QWidget(ScorePannel);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        horizontalLayout_2 = new QHBoxLayout(widget_2);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        m_user = new QLabel(widget_2);
        m_user->setObjectName(QString::fromUtf8("m_user"));
        m_user->setFont(font1);
        m_user->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        m_user->setAlignment(Qt::AlignCenter);

        horizontalLayout_2->addWidget(m_user);

        mScore = new QLabel(widget_2);
        mScore->setObjectName(QString::fromUtf8("mScore"));
        mScore->setFont(font1);
        mScore->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        mScore->setAlignment(Qt::AlignCenter);

        horizontalLayout_2->addWidget(mScore);

        score2 = new QLabel(widget_2);
        score2->setObjectName(QString::fromUtf8("score2"));
        score2->setFont(font1);
        score2->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        score2->setAlignment(Qt::AlignCenter);

        horizontalLayout_2->addWidget(score2);


        verticalLayout->addWidget(widget_2);

        widget_3 = new QWidget(ScorePannel);
        widget_3->setObjectName(QString::fromUtf8("widget_3"));
        horizontalLayout_3 = new QHBoxLayout(widget_3);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        robotRight = new QLabel(widget_3);
        robotRight->setObjectName(QString::fromUtf8("robotRight"));
        robotRight->setFont(font1);
        robotRight->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        robotRight->setAlignment(Qt::AlignCenter);

        horizontalLayout_3->addWidget(robotRight);

        rightScore = new QLabel(widget_3);
        rightScore->setObjectName(QString::fromUtf8("rightScore"));
        rightScore->setFont(font1);
        rightScore->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        rightScore->setAlignment(Qt::AlignCenter);

        horizontalLayout_3->addWidget(rightScore);

        score3 = new QLabel(widget_3);
        score3->setObjectName(QString::fromUtf8("score3"));
        score3->setFont(font1);
        score3->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        score3->setAlignment(Qt::AlignCenter);

        horizontalLayout_3->addWidget(score3);


        verticalLayout->addWidget(widget_3);


        retranslateUi(ScorePannel);

        QMetaObject::connectSlotsByName(ScorePannel);
    } // setupUi

    void retranslateUi(QWidget *ScorePannel)
    {
        ScorePannel->setWindowTitle(QCoreApplication::translate("ScorePannel", "Form", nullptr));
        robotLeft->setText(QCoreApplication::translate("ScorePannel", "\345\267\246\344\276\247\346\234\272\345\231\250\344\272\272:", nullptr));
        leftScore->setText(QString());
        score1->setText(QCoreApplication::translate("ScorePannel", "\345\210\206", nullptr));
        m_user->setText(QCoreApplication::translate("ScorePannel", "\346\210\221:", nullptr));
        mScore->setText(QString());
        score2->setText(QCoreApplication::translate("ScorePannel", "\345\210\206", nullptr));
        robotRight->setText(QCoreApplication::translate("ScorePannel", "\345\217\263\344\276\247\346\234\272\345\231\250\344\272\272:", nullptr));
        rightScore->setText(QString());
        score3->setText(QCoreApplication::translate("ScorePannel", "\345\210\206", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ScorePannel: public Ui_ScorePannel {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SCOREPANNEL_H
