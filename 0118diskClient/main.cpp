#include "widget.h"

#include <QApplication>
#include <QColor>
#include <QFont>
#include <QFontDatabase>
#include <QPalette>
#include <QStyleFactory>
#include"Kernel/tcpkernel.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QFont appFont;
    QFontDatabase fd;
    const QStringList prefers{
        QStringLiteral("Microsoft YaHei UI"),
        QStringLiteral("Microsoft YaHei"),
        QStringLiteral("SimHei"),
        QStringLiteral("SimSun"),
    };
    for (const QString &fam : prefers) {
        if (fd.hasFamily(fam)) {
            appFont = QFont(fam, 10);
            break;
        }
    }
    if (!appFont.family().isEmpty())
        a.setFont(appFont);

    a.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    QPalette pal;
    pal.setColor(QPalette::Window, QColor(QStringLiteral("#eef2f6")));
    pal.setColor(QPalette::Base, QColor(QStringLiteral("#ffffff")));
    pal.setColor(QPalette::Button, QColor(QStringLiteral("#e3e9f0")));
    pal.setColor(QPalette::Highlight, QColor(QStringLiteral("#3d6ee0")));
    pal.setColor(QPalette::HighlightedText, QColor(QStringLiteral("#ffffff")));
    pal.setColor(QPalette::Text, QColor(QStringLiteral("#1c2434")));
    // 不显式改 PlaceholderText：Fusion + 调色板在部分机器上会导致占位符绘制异常
    a.setPalette(pal);
    // 不对 QLineEdit 写全局 QSS：Qt5 Fusion 下易与占位符绘制冲突；其余控件仍指定中文字体族
    a.setStyleSheet(QStringLiteral(
        "QPushButton { font-family: \"Microsoft YaHei UI\", \"Microsoft YaHei\", SimHei, SimSun, sans-serif; padding: 8px 16px; border-radius: 6px; border: 1px solid #b8c4d4; background: #ffffff; min-width: 72px; color: #1c2434; }"
        "QPushButton:hover { background: #f5f8fc; border-color: #3d6ee0; }"
        "QPushButton:pressed { background: #e8eef8; }"
        "QTableWidget { font-family: \"Microsoft YaHei UI\", \"Microsoft YaHei\", SimHei, SimSun, sans-serif; border-radius: 6px; border: 1px solid #cfd8e3; gridline-color: #e3e9f0; background: #ffffff; color: #1c2434; }"
        "QTableWidget::item { padding: 6px; } QHeaderView::section { font-family: \"Microsoft YaHei UI\", \"Microsoft YaHei\", SimHei, SimSun, sans-serif; padding: 10px; background: #e8edf4; font-weight: 600; border: none; border-bottom: 1px solid #cfd8e3; }"
        "QTabWidget::pane { border: 1px solid #cfd8e3; border-radius: 8px; background: #ffffff; top: -1px; }"
        "QTabBar::tab { font-family: \"Microsoft YaHei UI\", \"Microsoft YaHei\", SimHei, SimSun, sans-serif; padding: 10px 22px; margin-right: 4px; background: #e3e9f0; border-radius: 6px 6px 0 0; color: #1c2434; }"
        "QTabBar::tab:selected { background: #ffffff; border-bottom: 2px solid #3d6ee0; }"));
    Widget w;

    w.hide();
    return a.exec();
}
