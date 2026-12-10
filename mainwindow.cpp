#include "mainwindow.h"
#include "cctkinterface.h"

#include <QLabel>
#include <QRadioButton>
#include <QComboBox>
#include <QLineEdit>
#include <QBoxLayout>
#include <QPushButton>
#include <QButtonGroup>
#include <QScrollArea>
#include <QFrame>
#include <QThread>
#include <QPlainTextEdit>
#include <QSplitter>
#include <QListWidget>
#include <QStackedWidget>
#include <QPixmap>
#include <functional>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("Dell Command Center"));
    buildUi();

    m_cctk = new CctkInterface(this);
    connect(m_discardButton, &QPushButton::clicked, this, [this] {
        startThread([this]{ m_cctk->readValues(); });
    });
    connect(m_applyButton, &QPushButton::clicked, this, [this] {
        startThread([this]{ m_cctk->setValues(); });
    });

    startThread([this]{ m_cctk->readValues(); });
}

void MainWindow::startThread(std::function<void()> fn) {
    QThread *th = QThread::create(std::move(fn));
    connect(th, &QThread::finished, th, &QObject::deleteLater);
    th->start();
}

// Helper to create a styled card frame
static QFrame *makeCard(const QString &titleText, const QString &descText, QWidget *content) {
    auto *card = new QFrame;
    card->setObjectName("Card");
    auto *lay = new QVBoxLayout(card);
    lay->setContentsMargins(20, 20, 20, 20);
    lay->setSpacing(8);

    if (!titleText.isEmpty()) {
        auto *titleLbl = new QLabel(titleText);
        titleLbl->setObjectName("CardTitle");
        lay->addWidget(titleLbl);
    }
    if (!descText.isEmpty()) {
        auto *descLbl = new QLabel(descText);
        descLbl->setObjectName("CardDescription");
        descLbl->setWordWrap(true);
        lay->addWidget(descLbl);
    }

    lay->addWidget(content);
    return card;
}

void MainWindow::buildUi() {
    auto *central = new QWidget;
    auto *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // ==========================================
    // SIDEBAR
    // ==========================================
    m_sidebar = new QListWidget;
    m_sidebar->setObjectName("Sidebar");
    m_sidebar->setFixedWidth(200);
    m_sidebar->addItem("Thermal Management");
    m_sidebar->addItem("Battery Charge");
    m_sidebar->addItem("Keyboard Backlight");
    mainLayout->addWidget(m_sidebar);

    // ==========================================
    // CONTENT AREA
    // ==========================================
    m_contentStack = new QStackedWidget;
    connect(m_sidebar, &QListWidget::currentRowChanged, m_contentStack, &QStackedWidget::setCurrentIndex);

    // --- Page 1: Thermal ---
    auto *thermPage = new QWidget;
    auto *thermPageLay = new QVBoxLayout(thermPage);
    thermPageLay->setContentsMargins(30, 30, 30, 30);

    auto *thermTitle = new QLabel("Thermal Management");
    thermTitle->setObjectName("PageTitle");
    thermPageLay->addWidget(thermTitle);

    auto *thermContent = new QWidget;
    auto *thermRow = new QHBoxLayout(thermContent);
    thermRow->setContentsMargins(0, 0, 0, 0);

    m_radioOptimized = new QRadioButton("Optimized");
    m_radioCool      = new QRadioButton("Cool");
    m_radioQuiet     = new QRadioButton("Quiet");
    m_radioUltra     = new QRadioButton("Ultra Performance");
    auto *thermalGroup = new QButtonGroup(this);
    thermalGroup->addButton(m_radioOptimized);
    thermalGroup->addButton(m_radioCool);
    thermalGroup->addButton(m_radioQuiet);
    thermalGroup->addButton(m_radioUltra);

    thermRow->addWidget(m_radioOptimized);
    thermRow->addWidget(m_radioCool);
    thermRow->addWidget(m_radioQuiet);
    thermRow->addWidget(m_radioUltra);
    thermRow->addStretch();

    m_lblThermManag = thermContent; // Keep reference for disabling
    thermPageLay->addWidget(makeCard("Performance Mode", "Adjust the thermal profile of your CPU and fans.", thermContent));
    thermPageLay->addStretch();
    m_contentStack->addWidget(thermPage);

    // --- Page 2: Battery ---
    auto *batPage = new QWidget;
    auto *batPageLay = new QVBoxLayout(batPage);
    batPageLay->setContentsMargins(30, 30, 30, 30);

    auto *batTitle = new QLabel("Battery Charge Configuration");
    batTitle->setObjectName("PageTitle");
    batPageLay->addWidget(batTitle);

    auto *batContent = new QWidget;
    auto *batContentLay = new QVBoxLayout(batContent);
    batContentLay->setContentsMargins(0, 0, 0, 0);

    m_radioAdaptive = new QRadioButton("Adaptive");
    m_radioStandard = new QRadioButton("Standard");
    m_radioPrimAc   = new QRadioButton("Primarily AC use");
    m_expressCharge = new QRadioButton("ExpressCharge");
    m_radioCustom   = new QRadioButton("Custom");
    auto *batGroup = new QButtonGroup(this);
    batGroup->addButton(m_radioAdaptive);
    batGroup->addButton(m_radioStandard);
    batGroup->addButton(m_radioPrimAc);
    batGroup->addButton(m_expressCharge);
    batGroup->addButton(m_radioCustom);

    batContentLay->addWidget(m_radioAdaptive);
    batContentLay->addWidget(m_radioStandard);
    batContentLay->addWidget(m_radioPrimAc);
    batContentLay->addWidget(m_expressCharge);
    batContentLay->addWidget(m_radioCustom);

    m_boxEntryThresholds = new QWidget;
    auto *entryLay = new QHBoxLayout(m_boxEntryThresholds);
    entryLay->setContentsMargins(25, 5, 0, 0); // indent
    entryLay->addWidget(new QLabel("Start:"));
    m_entryStart = new QLineEdit;
    m_entryStart->setPlaceholderText("50-95");
    m_entryStart->setMaxLength(3);
    m_entryStart->setFixedWidth(60);
    entryLay->addWidget(m_entryStart);
    entryLay->addWidget(new QLabel("Stop:"));
    m_entryStop = new QLineEdit;
    m_entryStop->setPlaceholderText("55-100");
    m_entryStop->setMaxLength(3);
    m_entryStop->setFixedWidth(60);
    entryLay->addWidget(m_entryStop);
    entryLay->addStretch();

    m_lblBattChargeConf = batContent; // Keep reference
    batPageLay->addWidget(makeCard("Charging Profile", "Set how the battery charges when plugged in.", batContent));
    batPageLay->addWidget(makeCard("Custom Thresholds", "Only applies when 'Custom' is selected above.", m_boxEntryThresholds));
    batPageLay->addStretch();
    m_contentStack->addWidget(batPage);

    // --- Page 3: Keyboard ---
    auto *kbdPage = new QWidget;
    auto *kbdPageLay = new QVBoxLayout(kbdPage);
    kbdPageLay->setContentsMargins(30, 30, 30, 30);

    auto *kbdTitle = new QLabel("Keyboard Backlight");
    kbdTitle->setObjectName("PageTitle");
    kbdPageLay->addWidget(kbdTitle);

    auto *kbdContent = new QWidget;
    auto *kbdContentLay = new QVBoxLayout(kbdContent);
    kbdContentLay->setContentsMargins(0, 0, 0, 0);

    const QStringList kbdOptions = {"5s","10s","15s","30s","1m","5m","15m","Never"};

    auto *acLay = new QHBoxLayout;
    m_lblKbdAc = new QLabel("On AC Power:");
    m_lblKbdAc->setMinimumWidth(100);
    m_dropdownKbdAc = new QComboBox;
    m_dropdownKbdAc->addItems(kbdOptions);
    acLay->addWidget(m_lblKbdAc);
    acLay->addWidget(m_dropdownKbdAc);
    acLay->addStretch();

    auto *batLay = new QHBoxLayout;
    m_lblKbdBat = new QLabel("On Battery:");
    m_lblKbdBat->setMinimumWidth(100);
    m_dropdownKbdBat = new QComboBox;
    m_dropdownKbdBat->addItems(kbdOptions);
    batLay->addWidget(m_lblKbdBat);
    batLay->addWidget(m_dropdownKbdBat);
    batLay->addStretch();

    kbdContentLay->addLayout(acLay);
    kbdContentLay->addLayout(batLay);

    m_lblKbd = kbdContent; // Keep reference
    kbdPageLay->addWidget(makeCard("Timeout Settings", "Configure how long the backlight stays on.", kbdContent));
    kbdPageLay->addStretch();
    m_contentStack->addWidget(kbdPage);

    // --- Assemble Content Area ---
    auto *contentWrapper = new QWidget;
    auto *contentWrapperLay = new QVBoxLayout(contentWrapper);
    contentWrapperLay->setContentsMargins(0, 0, 0, 0);
    contentWrapperLay->setSpacing(0);

    // Top status bar
    auto *statusBar = new QWidget;
    statusBar->setObjectName("StatusBar");
    auto *statusLay = new QHBoxLayout(statusBar);
    statusLay->setContentsMargins(20, 10, 20, 10);

    auto *logo = new QLabel;
    logo->setObjectName("AppLogo");
    logo->setPixmap(QPixmap(QStringLiteral(":/logo.png"))
                        .scaledToHeight(22, Qt::SmoothTransformation));
    logo->setFixedSize(22, 22);
    logo->setScaledContents(false);
    logo->setAlignment(Qt::AlignCenter);

    m_spinnerLabel = new QLabel;
    m_spinnerLabel->setObjectName("Spinner");
    m_lblStatus = new QLabel;
    m_lblStatus->setObjectName("StatusText");

    statusLay->addWidget(logo);
    statusLay->addSpacing(10);
    statusLay->addWidget(m_spinnerLabel);
    statusLay->addWidget(m_lblStatus);
    statusLay->addStretch();
    contentWrapperLay->addWidget(statusBar);

    // Splitter for content and log
    auto *splitter = new QSplitter(Qt::Vertical);

    auto *scroll = new QScrollArea;
    scroll->setObjectName("ContentScroll");
    scroll->setWidgetResizable(true);
    scroll->setWidget(m_contentStack);

    m_logBox = new QPlainTextEdit;
    m_logBox->setObjectName("LogBox");
    m_logBox->setReadOnly(true);
    m_logBox->setMaximumBlockCount(1000);
    m_logBox->setPlaceholderText("DCC command output will appear here...");
    m_logBox->setMinimumHeight(220);

    splitter->addWidget(scroll);
    splitter->addWidget(m_logBox);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);

    contentWrapperLay->addWidget(splitter, 1);

    // Bottom action bar
    auto *actionBar = new QWidget;
    actionBar->setObjectName("ActionBar");
    auto *actionLay = new QHBoxLayout(actionBar);
    actionLay->setContentsMargins(20, 15, 20, 15);
    m_discardButton = new QPushButton("Discard & Reload");
    m_discardButton->setObjectName("DiscardBtn");
    m_applyButton = new QPushButton("Apply Changes");
    m_applyButton->setObjectName("ApplyBtn");
    actionLay->addWidget(m_discardButton);
    actionLay->addStretch();
    actionLay->addWidget(m_applyButton);

    contentWrapperLay->addWidget(actionBar);

    mainLayout->addWidget(contentWrapper, 1);
    setCentralWidget(central);

    // Select first page by default
    m_sidebar->setCurrentRow(0);
    resize(900, 700);
}

void MainWindow::setSensitive(bool on, std::initializer_list<QWidget *> widgets) {
    for (auto *w : widgets) {
        if (w) w->setEnabled(on);
    }
}

void MainWindow::sendMsg(int workStatus, const QString &msg) {
    QMetaObject::invokeMethod(this, [this, workStatus, msg] {
        if (workStatus == 1)
            m_spinnerLabel->setText("⟳");
        else
            m_spinnerLabel->setText("");
        m_lblStatus->setText(msg);
    }, Qt::QueuedConnection);
}

void MainWindow::appendLog(const QString &text) {
    QMetaObject::invokeMethod(this, [this, text] {
        m_logBox->appendPlainText(text);
    }, Qt::QueuedConnection);
}