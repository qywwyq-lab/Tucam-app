#include "mainwindow.h"
#include <QApplication>
#include <QTranslator>
#include <QtWidgets>

#ifdef Q_OS_LINUX

#include <signal.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>

QSharedMemory *globalSharedMemory = nullptr;

void signalHandler(int signal)
{
    if (globalSharedMemory && globalSharedMemory->isAttached())
    {
        globalSharedMemory->detach();
    }
    exit(signal);
}

void setupSignalHandlers()
{
    signal(SIGTERM, signalHandler);
    signal(SIGSEGV, signalHandler);
    signal(SIGABRT, signalHandler);
}

int countProcess(const std::string& processName)
{
    std::string cmd = "ps -eo comm | grep " + processName;
    FILE *fp = popen(cmd.c_str(), "r");
    if (fp == nullptr)
    {
        return -1;
    }

    int cnt = 0;
    char buf[256]{};
    while (fgets(buf, sizeof(buf), fp) != nullptr)
    {
        buf[strcspn(buf, "\n")] = '\0';
        if (buf == processName)
        {
            cnt++;
        }
    }
    pclose(fp);
    return cnt;
}

#endif

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    a.setWindowIcon(QIcon(":/icons/image/icon.ico"));

    QSharedMemory mem("SamplePro");
#ifdef Q_OS_LINUX
    globalSharedMemory = &mem;
    setupSignalHandlers();
#endif

    if (!mem.create(1))
    {
#ifdef Q_OS_WIN
        QMessageBox::StandardButton rb = QMessageBox::question(NULL, "SamplePro", "An instance has already been running,Do you Close it", QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
        if (rb == QMessageBox::Yes)
        {
            QString KillStr = "taskkill /f /im SamplePro.exe";
            QProcess *Process = new QProcess();
            Process->start(KillStr);
        }
#elif defined(Q_OS_LINUX)
        if (countProcess("SamplePro") != 1)
        {
            QMessageBox::warning(NULL, "SamplePro", "There is another instance running, please close it first");
        }
        // 删除/tmp文件夹下残留的共享文件
        else
        {
            QMessageBox::StandardButton rb = QMessageBox::warning(NULL, "SamplePro", "There are residual temporary files on the system, click OK to clean them up, and then start again");

            if (rb == QMessageBox::Ok)
            {
                DIR *dir = opendir("/tmp");
                if (dir != nullptr)
                {
                    struct dirent *entry;
                    while ((entry = readdir(dir)) != nullptr)
                    {
                        if (entry->d_type == DT_REG)
                        {
                            std::string filename = entry->d_name;
                            if (filename.find("SamplePro") != std::string::npos)
                            {
                                std::string filepath = "/tmp/" + filename;
                                unlink(filepath.c_str());
                            }
                        }
                    }
                    closedir(dir);
                }
            }
        }
#endif

        return 0;
    }

    MainWindow w;
    w.show();
    return a.exec();
}
