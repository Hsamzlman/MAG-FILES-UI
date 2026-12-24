#include "mainwindow.h"

#include <QApplication>
#include <QDialog>
#include <QFrame>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QScreen>
#include <QVBoxLayout>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QDialog welcome;
    welcome.setObjectName("welcomeDialog");
    welcome.setWindowTitle("Back Byte");
    welcome.setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    welcome.setFixedSize(1152, 648);
    welcome.setStyleSheet("QDialog#welcomeDialog { background-color: #04130B; }");

    QLabel *background = new QLabel(&welcome);
    background->setGeometry(welcome.rect());
    background->setPixmap(QPixmap(":/img/welcome_bg.jpg").scaled(
        welcome.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    background->setScaledContents(true);
    background->lower();

    QVBoxLayout *rootLayout = new QVBoxLayout(&welcome);
    rootLayout->setContentsMargins(30, 28, 30, 28);
    rootLayout->addStretch(1);

    QHBoxLayout *centerLayout = new QHBoxLayout;
    centerLayout->addStretch(1);

    QFrame *welcomePanel = new QFrame(&welcome);
    welcomePanel->setObjectName("welcomePanel");
    welcomePanel->setFixedWidth(460);
    welcomePanel->setStyleSheet(
        "QFrame#welcomePanel { background-color: rgba(3, 18, 10, 205); border: 1px solid rgba(183, 243, 74, 135); border-radius: 18px; }"
        "QLabel { background: transparent; border: none; color: #EDF5E9; }"
    );

    QVBoxLayout *panelLayout = new QVBoxLayout(welcomePanel);
    panelLayout->setContentsMargins(28, 22, 28, 22);
    panelLayout->setSpacing(9);

    QLabel *welcomeTitle = new QLabel("FILE SYSTEM SIMULATION", welcomePanel);
    welcomeTitle->setAlignment(Qt::AlignCenter);
    welcomeTitle->setStyleSheet("color: #DDF5B4; font-size: 20px; font-weight: 800; letter-spacing: 2px;");

    QLabel *welcomeSubtitle = new QLabel("A smarter way to explore your files", welcomePanel);
    welcomeSubtitle->setAlignment(Qt::AlignCenter);
    welcomeSubtitle->setStyleSheet("color: #A9BDAA; font-size: 12px;");

    QPushButton *enterButton = new QPushButton("OPEN FILE MANAGER", welcomePanel);
    enterButton->setCursor(Qt::PointingHandCursor);
    enterButton->setMinimumHeight(48);
    enterButton->setStyleSheet(
        "QPushButton { background-color: #B7F34A; color: #102016; border: none; border-radius: 10px; font-size: 13px; font-weight: 800; letter-spacing: 1px; padding: 10px 22px; }"
        "QPushButton:hover { background-color: #D0FF70; }"
        "QPushButton:pressed { background-color: #91C936; }"
    );

    panelLayout->addWidget(welcomeTitle);
    panelLayout->addWidget(welcomeSubtitle);
    panelLayout->addSpacing(8);
    panelLayout->addWidget(enterButton);

    centerLayout->addWidget(welcomePanel);
    centerLayout->addStretch(1);
    rootLayout->addLayout(centerLayout);
    rootLayout->addSpacing(18);

    if (QScreen *screen = QGuiApplication::primaryScreen()) {
        const QRect area = screen->availableGeometry();
        welcome.move(area.center() - welcome.rect().center());
    }

    QObject::connect(enterButton, &QPushButton::clicked, &welcome, &QDialog::accept);

    if (welcome.exec() != QDialog::Accepted)
        return 0;

    MainWindow window;
    window.showMaximized();

    return app.exec();
}
