#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QIntValidator>
#include <QMessageBox>
#include <QRegularExpression>
#include <Windows.h>

QByteArray shellcodeToHex(QString shellcode) {
  shellcode.remove(QRegularExpression(R"(0x|\\x|\s|,)"));
  return QByteArray::fromHex(shellcode.toUtf8());
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);
  ui->lineEdit_ep_offset->setValidator(new QIntValidator(0, 0xFFFF, this));
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::on_pushButton_run_clicked() {
  auto shellcode = ui->plainTextEdit_shellcode->toPlainText();
  auto ep_offset = ui->lineEdit_ep_offset->text().toInt();
  auto byte_array = shellcodeToHex(shellcode);
  auto buffer = VirtualAlloc(nullptr, byte_array.size(),
                             MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

  memcpy(buffer, byte_array.constData(), byte_array.size());
  ((void (*)())((ULONG_PTR)buffer + ep_offset))();
  VirtualFree(buffer, 0, MEM_RELEASE);
}
