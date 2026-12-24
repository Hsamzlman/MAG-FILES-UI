#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QList>
#include <QListWidgetItem>
#include <QProgressBar>
#include <QPushButton>
#include <QSlider>
#include <QSize>
#include <QStyle>
#include <QTreeWidgetItem>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    const QList<QWidget *> styledWidgets = {
        ui->centralwidget, ui->frame, ui->topframe, ui->toolpframe,
        ui->contentFrame, ui->drivesFrame, ui->filesFrame, ui->drivesTree,
        ui->filesList, ui->filesTitle, ui->label, ui->foldersCountLabel,
        ui->foldersCountLabel_2, ui->filesCountLabel, ui->searchbtn,
        ui->searchInput, ui->pathInput, ui->homeButton, ui->backButton,
        ui->createButton, ui->renameButton, ui->copyButton, ui->moveButton,
        ui->deleteButton, ui->refreshButton, ui->treeButton
    };

    for (QWidget *widget : styledWidgets)
        widget->setStyleSheet("");

    setWindowTitle("Back Byte | File Manager");
    setMinimumSize(1000, 650);

    setStyleSheet(R"(
        QMainWindow, QWidget#centralwidget {
            background-color: #0B1711;
            color: #EAF2EA;
            font-family: "Segoe UI";
        }
        QFrame#frame {
            background-color: #101C17;
            border: none;
        }
        QFrame#topframe, QFrame#toolpframe {
            background-color: #17251D;
            border: 1px solid #304638;
            border-radius: 13px;
        }
        QFrame#contentFrame {
            background-color: #101D16;
            border: 1px solid #405B48;
            border-radius: 16px;
        }
        QFrame#drivesFrame {
            background-color: #17271E;
            border: 1px solid #405B48;
            border-radius: 13px;
        }
        QFrame#filesFrame {
            background-color: #14251B;
            border: 1px solid #405B48;
            border-radius: 13px;
        }
        QFrame#foldersCountLabel {
            background-color: #17251D;
            border-top: 1px solid #8F8148;
            border-left: 1px solid #304638;
            border-right: 1px solid #304638;
            border-bottom: none;
            border-radius: 9px;
        }
        QLineEdit {
            background-color: #203328;
            color: #EAF5EC;
            border: 1px solid #405B48;
            border-radius: 9px;
            padding: 9px 12px;
            selection-background-color: #B7F34A;
        }
        QLineEdit:focus {
            border: 1px solid #B7F34A;
        }
        QPushButton {
            background-color: #26382D;
            color: #EAF2EA;
            border: 1px solid #405B48;
            border-radius: 9px;
            padding: 8px 13px;
        }
        QPushButton:hover {
            background-color: #B7F34A;
            color: #101C17;
            border-color: #B7F34A;
        }
        QPushButton:pressed {
            background-color: #91C936;
        }
        QPushButton#searchbtn, QPushButton#homeButton {
            background-color: #B7F34A;
            color: #101C17;
            border: none;
            border-radius: 10px;
            padding: 8px;
        }
        QPushButton#searchbtn:hover, QPushButton#homeButton:hover {
            background-color: #D0FF70;
        }
        QTreeWidget#drivesTree {
            background: transparent;
            border: none;
            outline: none;
            color: #EAF2EA;
            font-size: 13px;
            padding: 4px;
        }
        QTreeWidget#drivesTree::item {
            background-color: rgba(183, 243, 74, 9);
            border: 1px solid #304638;
            border-radius: 9px;
            padding: 11px 9px;
            margin: 4px 2px;
        }
        QTreeWidget#drivesTree::item:hover {
            background-color: rgba(183, 243, 74, 24);
            border: 1px solid #8CBF50;
        }
        QTreeWidget#drivesTree::item:selected {
            background-color: rgba(183, 243, 74, 34);
            border: 1px solid #B7F34A;
            color: #D9F99D;
        }
        QTreeWidget#drivesTree::branch {
            background: transparent;
            border: none;
        }
        QListWidget#filesList {
            background-color: rgba(5, 16, 10, 65);
            border: none;
            border-top: 1px solid #8F8148;
            border-radius: 0px;
            outline: none;
            color: #EAF2EA;
            font-size: 13px;
            padding: 12px;
        }
        QListWidget#filesList::item {
            background-color: rgba(183, 243, 74, 7);
            border: 1px solid transparent;
            border-radius: 11px;
            color: #EAF2EA;
            padding: 9px;
            margin: 5px;
        }
        QListWidget#filesList::item:hover {
            background-color: rgba(183, 243, 74, 20);
            border: 1px solid #65834A;
        }
        QListWidget#filesList::item:selected {
            background-color: rgba(183, 243, 74, 31);
            border: 1px solid #B7F34A;
            color: #DDF7A7;
        }
        QLabel#filesTitle {
            color: #D9E8C4;
            background: transparent;
            border: none;
            font-size: 16px;
            font-weight: 700;
            padding-left: 5px;
        }
        QLabel#label {
            color: #D9E8C4;
            background: transparent;
            border: none;
            font-size: 16px;
            font-weight: 700;
            padding: 8px;
        }
        QLabel#foldersCountLabel_2, QLabel#filesCountLabel {
            color: #D9E8C4;
            background: rgba(183, 243, 74, 9);
            border: 1px solid #405B48;
            border-radius: 8px;
            padding: 5px 11px;
            font-size: 11px;
            font-weight: 600;
        }
        QProgressBar {
            background-color: #0D1912;
            border: 1px solid #405B48;
            border-radius: 5px;
            min-height: 9px;
            max-height: 9px;
        }
        QProgressBar::chunk {
            background-color: #B7F34A;
            border-radius: 4px;
        }
        QSlider::groove:horizontal {
            height: 5px;
            background: #304638;
            border-radius: 2px;
        }
        QSlider::sub-page:horizontal {
            background: #8FBA48;
            border-radius: 2px;
        }
        QSlider::handle:horizontal {
            background: #C5F56A;
            border: 1px solid #E0FF9B;
            width: 13px;
            height: 13px;
            margin: -5px 0;
            border-radius: 7px;
        }
        QScrollBar:vertical {
            background: #14251B;
            width: 9px;
            margin: 3px;
            border-radius: 4px;
        }
        QScrollBar::handle:vertical {
            background: #496447;
            min-height: 25px;
            border-radius: 4px;
        }
        QScrollBar::handle:vertical:hover {
            background: #8FBF4C;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }
    )");

    ui->horizontalLayout_2->setContentsMargins(12, 7, 12, 7);
    ui->horizontalLayout_2->setSpacing(10);
    ui->horizontalLayout_3->setContentsMargins(12, 7, 12, 7);
    ui->horizontalLayout_3->setSpacing(9);
    ui->horizontalLayout_5->setContentsMargins(12, 12, 12, 12);
    ui->horizontalLayout_5->setSpacing(12);
    ui->horizontalLayout_5->setStretch(0, 0);
    ui->horizontalLayout_5->setStretch(1, 1);

    QLabel *brandLogoLabel = new QLabel(ui->topframe);
    brandLogoLabel->setObjectName("brandLogoLabel");
    brandLogoLabel->setFixedSize(42, 42);
    brandLogoLabel->setPixmap(QIcon(":/img/back_byte_logo.png").pixmap(42, 42));
    brandLogoLabel->setScaledContents(true);
    brandLogoLabel->setToolTip("Back Byte");
    brandLogoLabel->setStyleSheet("background: transparent; border: none;");
    ui->horizontalLayout_2->insertWidget(0, brandLogoLabel);

    ui->pathInput->setReadOnly(true);
    ui->pathInput->setMinimumWidth(220);
    ui->searchInput->setPlaceholderText("Search files and folders...");
    ui->searchbtn->setFixedSize(42, 42);
    ui->homeButton->setFixedSize(42, 42);

    ui->drivesFrame->setMinimumWidth(205);
    ui->drivesFrame->setMaximumWidth(235);
    ui->filesFrame->setMinimumWidth(450);
    ui->drivesTree->setMinimumHeight(190);
    ui->drivesTree->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->drivesTree->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->drivesTree->setIconSize(QSize(22, 22));

    for (int i = 0; i < ui->drivesTree->topLevelItemCount(); ++i) {
        QTreeWidgetItem *item = ui->drivesTree->topLevelItem(i);
        item->setIcon(0, style()->standardIcon(QStyle::SP_DriveHDIcon));
    }

    QVBoxLayout *filesLayout = new QVBoxLayout(ui->filesFrame);
    filesLayout->setContentsMargins(14, 10, 14, 12);
    filesLayout->setSpacing(8);
    filesLayout->addWidget(ui->filesTitle);
    filesLayout->addWidget(ui->filesList, 1);

    ui->filesTitle->setFixedHeight(34);
    ui->filesTitle->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    ui->filesList->clear();
    ui->filesList->setFrameShape(QFrame::NoFrame);
    ui->filesList->setViewMode(QListView::IconMode);
    ui->filesList->setFlow(QListView::LeftToRight);
    ui->filesList->setWrapping(true);
    ui->filesList->setMovement(QListView::Static);
    ui->filesList->setResizeMode(QListView::Adjust);
    ui->filesList->setWordWrap(true);
    ui->filesList->setUniformItemSizes(true);
    ui->filesList->setSpacing(8);
    ui->filesList->setIconSize(QSize(68, 68));
    ui->filesList->setGridSize(QSize(116, 112));
    ui->filesList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->filesList->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    ui->filesList->addItem(new QListWidgetItem(QIcon(":/img/folder.png"), "Documents"));
    ui->filesList->addItem(new QListWidgetItem(QIcon(":/img/file.png"), "Example.txt"));

    QFrame *driveInfoFrame = new QFrame(ui->drivesFrame);
    driveInfoFrame->setObjectName("driveInfoFrame");
    driveInfoFrame->setStyleSheet(
        "QFrame#driveInfoFrame { background: rgba(7, 19, 12, 145); border: 1px solid #405B48; border-radius: 10px; }"
        "QLabel { background: transparent; border: none; color: #D9E8C4; }"
    );

    QVBoxLayout *driveInfoLayout = new QVBoxLayout(driveInfoFrame);
    driveInfoLayout->setContentsMargins(10, 9, 10, 9);
    driveInfoLayout->setSpacing(7);

    QLabel *driveInfoTitle = new QLabel("Storage overview", driveInfoFrame);
    driveInfoTitle->setObjectName("driveInfoTitle");
    driveInfoTitle->setStyleSheet("color: #B7F34A; font-size: 11px; font-weight: 700;");

    QLabel *driveInfoPercent = new QLabel("Select a drive", driveInfoFrame);
    driveInfoPercent->setObjectName("driveInfoPercent");
    driveInfoPercent->setStyleSheet("color: #AAB9AC; font-size: 10px;");

    QProgressBar *driveCapacityBar = new QProgressBar(driveInfoFrame);
    driveCapacityBar->setObjectName("driveCapacityBar");
    driveCapacityBar->setRange(0, 100);
    driveCapacityBar->setValue(0);
    driveCapacityBar->setTextVisible(false);

    QLabel *driveInfoNote = new QLabel("SIMULATED CAPACITY", driveInfoFrame);
    driveInfoNote->setStyleSheet("color: #788B7C; font-size: 8px; letter-spacing: 1px;");

    driveInfoLayout->addWidget(driveInfoTitle);
    driveInfoLayout->addWidget(driveCapacityBar);
    driveInfoLayout->addWidget(driveInfoPercent);
    driveInfoLayout->addWidget(driveInfoNote);

    ui->verticalLayout->setSpacing(9);
    ui->verticalLayout->setContentsMargins(10, 10, 10, 10);
    ui->verticalLayout->addWidget(driveInfoFrame);
    driveInfoFrame->setMaximumHeight(118);
    driveInfoFrame->hide();

    connect(ui->drivesTree, &QTreeWidget::itemSelectionChanged, this,
            [this, driveInfoFrame, driveInfoTitle, driveInfoPercent, driveCapacityBar]() {
        QTreeWidgetItem *item = ui->drivesTree->currentItem();
        if (!item) {
            driveInfoFrame->hide();
            return;
        }

        const bool isSystemDrive = item->text(0).contains("C:", Qt::CaseInsensitive);
        const int used = isSystemDrive ? 68 : 42;
        const QString driveName = isSystemDrive ? "Disk C:" : "Disk D:";

        driveInfoTitle->setText(driveName + "  |  Storage");
        driveCapacityBar->setValue(used);
        driveInfoPercent->setText(QString("Used %1%     Free %2%").arg(used).arg(100 - used));
        driveInfoFrame->show();
    });

    ui->foldersCountLabel_2->setText("Folders: 1");
    ui->filesCountLabel->setText("Files: 1");

    QHBoxLayout *statusLayout = new QHBoxLayout(ui->foldersCountLabel);
    statusLayout->setContentsMargins(12, 3, 12, 3);
    statusLayout->setSpacing(10);
    statusLayout->addWidget(ui->foldersCountLabel_2);
    statusLayout->addWidget(ui->filesCountLabel);
    statusLayout->addStretch(1);

    QLabel *viewSizeLabel = new QLabel("Icon size", ui->foldersCountLabel);
    viewSizeLabel->setStyleSheet("color: #9EAE9F; background: transparent; border: none; font-size: 10px;");
    QSlider *viewSizeSlider = new QSlider(Qt::Horizontal, ui->foldersCountLabel);
    viewSizeSlider->setObjectName("viewSizeSlider");
    viewSizeSlider->setRange(48, 112);
    viewSizeSlider->setSingleStep(8);
    viewSizeSlider->setPageStep(16);
    viewSizeSlider->setValue(68);
    viewSizeSlider->setFixedWidth(150);
    statusLayout->addWidget(viewSizeLabel);
    statusLayout->addWidget(viewSizeSlider);

    connect(viewSizeSlider, &QSlider::valueChanged, this, [this](int value) {
        ui->filesList->setIconSize(QSize(value, value));
        ui->filesList->setGridSize(QSize(value + 48, value + 44));
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}
