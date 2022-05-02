#pragma once

#include <ros2/python/components/DataScript.h>
#include <ros2/flow/qt/DataWidget.h>
#include <QString>
#include <QProcess>
#include <QPlainTextEdit>
#include <QScrollBar>
#include <QListView>
#include <QStringList>
#include <QStringListModel>
#include <QDockWidget>
#include <QVBoxLayout>
#include <QApplication>
#include <QPushButton>

namespace ros2::python {

class WidgetScript : public QWidget {
    Q_OBJECT

public slots:
    void runScript() {
        m_data.getValue().execute();
    }

public:
    typedef Data<DataScript> MyData ;

    WidgetScript(ros2::flow::qt::DataWidget * parent,const MyData& data)
    : QWidget(parent)
    , m_data(data) {
        QPalette p = palette();
        p.setColor(QPalette::Base, Qt::black);
        p.setColor(QPalette::Text, Qt::green);

        this->setLayout(new QVBoxLayout);

        m_texteEdit = new QTextEdit(this);

        m_texteEdit->setPalette(p);
        m_texteEdit->setMinimumHeight(600);
        m_texteEdit->setSizePolicy( QSizePolicy::Expanding,QSizePolicy::Expanding);

        m_texteEdit->setText(QString(data.getValue().getScript().c_str()));

        m_runButton = new QPushButton(this);
        m_runButton->setText("Run Script");

        this->layout()->addWidget(m_texteEdit);
        this->layout()->addWidget(m_runButton);

        QObject::connect(m_texteEdit, SIGNAL(textChanged()), parent, SLOT(setWidgetDirty()));
        QObject::connect(m_runButton, SIGNAL(pressed()), this, SLOT(runScript()));
    }

    void readFromData (const MyData & /*data*/) {}

    void writeToData(MyData& d) {
        d.beginEdit()->setScript(m_texteEdit->toPlainText().toStdString());
        d.endEdit();
    }

private :

    QTextEdit * m_texteEdit;
    QPushButton * m_runButton;
    const MyData & m_data;
};

}
