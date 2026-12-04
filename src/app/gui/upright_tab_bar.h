//========================================================================
//  This software is free: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License Version 3,
//  as published by the Free Software Foundation.
//
//  This software is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  Version 3 in the file COPYING that came with this distribution.
//  If not, see <http://www.gnu.org/licenses/>.
//========================================================================
#ifndef UPRIGHT_TAB_BAR_H
#define UPRIGHT_TAB_BAR_H

#include <QFontMetrics>
#include <QPainter>
#include <QStringList>
#include <QStyleOptionTab>
#include <QStylePainter>
#include <QTabBar>
#include <QTabWidget>
#include <algorithm>

/*!
  \class UprightVerticalTabBar
  \brief Renders East/West tab labels containing CJK characters upright,
         stacked vertically one character per line, with crisp weight.
*/
class UprightVerticalTabBar : public QTabBar {
 public:
  explicit UprightVerticalTabBar(QWidget *parent = nullptr) : QTabBar(parent) {}

 protected:
  static bool isCjkChar(QChar ch) {
    const ushort u = ch.unicode();
    return (u >= 0x4E00 && u <= 0x9FFF) || (u >= 0x3400 && u <= 0x4DBF) ||
           (u >= 0x3000 && u <= 0x303F) || (u >= 0xFF00 && u <= 0xFFEF);
  }

  static bool containsCjk(const QString &text) {
    for (QChar ch : text) {
      if (isCjkChar(ch)) {
        return true;
      }
    }
    return false;
  }

  static QStringList splitVerticalLines(const QString &text) {
    QStringList lines;
    QString asciiToken;
    auto flushAscii = [&]() {
      const QString trimmed = asciiToken.trimmed();
      if (!trimmed.isEmpty()) {
        lines.append(trimmed);
      }
      asciiToken.clear();
    };

    for (QChar ch : text) {
      if (ch.isSpace()) {
        flushAscii();
      } else if (isCjkChar(ch)) {
        flushAscii();
        lines.append(QString(ch));
      } else {
        asciiToken.append(ch);
      }
    }
    flushAscii();
    return lines;
  }

  bool isVerticalShape() const {
    const Shape s = shape();
    return s == RoundedEast || s == TriangularEast || s == RoundedWest || s == TriangularWest;
  }

  QFont uprightFont() const {
    QFont f = font();
    f.setWeight(QFont::DemiBold);
    if (f.pointSizeF() > 0.0 && f.pointSizeF() < 9.5) {
      f.setPointSizeF(9.5);
    }
    f.setStyleStrategy(QFont::PreferAntialias);
    return f;
  }

  QSize tabSizeHint(int index) const override {
    const QString text = tabText(index);
    if (!isVerticalShape() || !containsCjk(text)) {
      return QTabBar::tabSizeHint(index);
    }

    const QFont f = uprightFont();
    const QFontMetrics fm(f);
    const QStringList lines = splitVerticalLines(text);
    int maxWidth = 0;
    for (const QString &line : lines) {
      maxWidth = std::max(maxWidth, fm.horizontalAdvance(line));
    }
    const int lineHeight = fm.height();
    const int lineSpacing = 2;
    const int totalHeight =
        lines.isEmpty() ? lineHeight : (lines.size() * lineHeight + (lines.size() - 1) * lineSpacing);

    const int width = std::max(32, maxWidth + 14);
    const int height = std::max(40, totalHeight + 18);
    return QSize(width, height);
  }

  void paintEvent(QPaintEvent *event) override {
    if (!isVerticalShape()) {
      QTabBar::paintEvent(event);
      return;
    }

    bool anyCjk = false;
    for (int i = 0; i < count(); ++i) {
      if (containsCjk(tabText(i))) {
        anyCjk = true;
        break;
      }
    }
    if (!anyCjk) {
      QTabBar::paintEvent(event);
      return;
    }

    QStylePainter painter(this);
    const QFont cjkFont = uprightFont();
    const QFontMetrics fm(cjkFont);
    const int lineHeight = fm.height();
    const int lineSpacing = 2;

    for (int i = 0; i < count(); ++i) {
      QStyleOptionTab opt;
      initStyleOption(&opt, i);

      if (!containsCjk(opt.text)) {
        painter.drawControl(QStyle::CE_TabBarTab, opt);
        continue;
      }

      const QString rawText = opt.text;
      opt.text.clear();
      painter.drawControl(QStyle::CE_TabBarTabShape, opt);

      const QStringList lines = splitVerticalLines(rawText);
      const int totalHeight =
          lines.isEmpty() ? 0 : (lines.size() * lineHeight + (lines.size() - 1) * lineSpacing);

      painter.save();
      painter.setFont(cjkFont);
      const QPalette::ColorRole role =
          (opt.state & QStyle::State_Selected) ? QPalette::WindowText : QPalette::ButtonText;
      painter.setPen(opt.palette.color(role));

      int y = opt.rect.top() + (opt.rect.height() - totalHeight) / 2;
      for (const QString &line : lines) {
        const QRect lineRect(opt.rect.left(), y, opt.rect.width(), lineHeight);
        painter.drawText(lineRect, Qt::AlignHCenter | Qt::AlignVCenter, line);
        y += lineHeight + lineSpacing;
      }
      painter.restore();
    }
  }
};

class UprightVerticalTabWidget : public QTabWidget {
 public:
  explicit UprightVerticalTabWidget(QWidget *parent = nullptr) : QTabWidget(parent) {
    setTabBar(new UprightVerticalTabBar(this));
  }
};

#endif  // UPRIGHT_TAB_BAR_H
