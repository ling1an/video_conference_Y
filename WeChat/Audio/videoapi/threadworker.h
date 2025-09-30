#ifndef THREADWORKER_H
#define THREADWORKER_H

#include <QObject>
#include <QThread>

class Dialog;

class ThreadWorker : public QObject
{
    Q_OBJECT
public:
    explicit ThreadWorker(QObject *parent = nullptr);
    ~ThreadWorker();
signals:

protected:
    QThread *m_pThread;
};

class worker: public ThreadWorker{
    Q_OBJECT
public slots:
    void slot_dowork();
    void slot_setInfo(Dialog *p);
private:
    Dialog *m_wnd;

};

#endif // THREADWORKER_H
