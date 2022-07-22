#pragma once

#include <ros2/python/components/DataTerminal.h>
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
#include <QTimer>
#include <QLineEdit>
#include <ros2/flow/helper/Scheduler.h>

namespace ros2::python {

class WidgetTerminal : public QWidget {
    Q_OBJECT

public slots:

    void selected(const QModelIndex & index) {
//        std::cout << index.row() << std::endl;
        m_command->setText(m_model->data(index).toString());
    }

public:
    typedef Data<DataTerminal> MyData ;

    WidgetTerminal(QWidget * parent,MyData& data)
    : QWidget(parent)
    , m_data(data) {
        QPalette p = palette();
        p.setColor(QPalette::Base, Qt::black);
        p.setColor(QPalette::Text, Qt::green);
        setPalette(p);

        m_history = new QListView(this);
        m_history->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_history->setSelectionMode(QAbstractItemView::SingleSelection);
        m_model = new QStringListModel(this);
        m_history->setModel(m_model);
        m_command = new QLineEdit(this);

        setLayout(new QVBoxLayout(this));

        layout()->addWidget(m_history);
        layout()->addWidget(m_command);

        for (unsigned i=0;i<m_data.getValue().getHistory().size();i++) {
            addHistory(QString(m_data.getValue().getHistory()[i].c_str()));
        }

        connect(m_history,SIGNAL(doubleClicked(const QModelIndex &)),this,SLOT(selected(const QModelIndex &)));

        m_history->setSizePolicy( QSizePolicy::Expanding,QSizePolicy::Expanding);
    }


    WidgetTerminal(ros2::flow::qt::DataWidget * parent,MyData& data)
    : WidgetTerminal((QWidget*)parent,data) {
        m_history->setMinimumHeight(500);
    }

    void readFromData (const MyData & /*data*/) {}

    void writeToData(MyData& /*d*/) {}

protected:
    void keyPressEvent(QKeyEvent *e) override {
        switch (e->key()) {
        case Qt::Key_Enter:
            sendCommand();
            break;
        case Qt::Key_Return:
            sendCommand();
            break;

//        case Qt::Key_Backspace:
//        case Qt::Key_Left:
//        case Qt::Key_Right:
        case Qt::Key_Up:
            if (m_last>0) {
                m_last--;
                setHistoryCommand();
            }
            break;
        case Qt::Key_Down:
            if (m_last<=m_model->rowCount()) {
                m_last++;
                setHistoryCommand();
            }
            break;
        }
    }

    void sendCommand() {
        QString command = m_command->text();

        if (! command.size()) return;

        DataTerminal * data = m_data.beginEdit();
        data->addHistory(command.toStdString()); // full history
        m_data.endEdit(); // force callbcak

        // graphic history
        m_command->clear();
        addHistory(command);

//        ros2::flow::helper::Scheduler::executeAsync([=]() {
            std::stringstream ss(command.toStdString());
            std::string token;
            while (std::getline(ss, token, ';')) {
                Ros2Python::executeCommand(token);
            }
//        });
    }

    void addHistory(QString command) {
        m_last = m_model->rowCount();
        m_model->insertRows(m_last,1);
        m_model->setData(m_model->index(m_last), command);
        m_history->scrollTo(m_model->index(m_last+1));
        m_last+=2; // point to the next line
    }

    void setHistoryCommand() {
        QString old = m_model->data(m_model->index(m_last-1)).toString();
        m_command->setText(old);
    }

private:
//    bool m_localEchoEnabled = false;

    QStringListModel * m_model;
    QListView * m_history;
    QLineEdit * m_command;
    MyData & m_data;
    int m_last;

};

}
