#define NOMINMAX
#pragma comment (lib, "thostmduserapi_se.lib")
#pragma comment (lib, "thosttraderapi_se.lib")
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "trade_logger.h"
#include "smtp_ssl_sender.h"
#include<QMenu>
#include<QMessageBox>
#include "MdSpi.h"
#include<QTimer>
#include<QDateTime>
#include <thread>
// ��k�߲����ͷ�ļ�
#include <iostream>
#include <sstream>
#include <vector>
#include <fstream>
#include <string>

#include <iomanip>
#include <tuple>
#include <algorithm>
#include <ctime>
#include <unordered_set>
#include <unordered_map> // ���� unordered_map ��MACDʱ������ʱ��
#include <limits>
#include <cmath>
#include "env.h"


// ���� Visual Studio �İ�ȫ���� C4996
#define _CRT_SECURE_NO_WARNINGS


//����ȫ�ֱ�������

int TimeNum;
//����ȫ��ʱ��
bool TimeBar; //���ƽ���ʱ��
bool TimeBar2; // ���Ƶ���Լ��ʱ������¼


// ��������ָ��
CThostFtdcMdApi* g_pMdUserApi = nullptr;
CThostFtdcTraderApi* pUserApi = nullptr;

int MainWindow::getOrderAlertThreshold() const
{
	bool ok = false;
	const int v = ui->lineEdit_34->text().trimmed().toInt(&ok);
	if (!ok || v <= 0) {
		return 3;
	}
	return v;
}

int MainWindow::getCancelAlertThreshold() const
{
	bool ok = false;
	const int v = ui->lineEdit_37->text().trimmed().toInt(&ok);
	if (!ok || v <= 0) {
		return 3;
	}
	return v;
}

void MainWindow::refreshMonitorCountersUi()
{
	ui->lineEdit_35->setText(QString::number(m_orderCount));
	ui->lineEdit_36->setText(QString::number(m_cancelCount));
}

void MainWindow::trySendEmailAlert(const QString& title, const QString& content)
{
	QString from = QString::fromLocal8Bit(qgetenv("CTP_ALERT_MAIL_FROM"));
	QString pass = QString::fromLocal8Bit(qgetenv("CTP_ALERT_MAIL_PASS"));
	QString to = QString::fromLocal8Bit(qgetenv("CTP_ALERT_MAIL_TO"));
	QString smtp = QString::fromLocal8Bit(qgetenv("CTP_ALERT_MAIL_SMTP"));
	// ��������Ĭ��ֵ��δ���û�������ʱ�����˵��̶��������
	if (from.isEmpty()) {
		from = QStringLiteral("15525171170@163.com");
	}
	if (pass.isEmpty()) {
		pass = QStringLiteral("EKibKM3nvZTH9Aui");
	}
	if (to.isEmpty()) {
		to = QStringLiteral("3138404588@qq.com");
	}
	if (smtp.isEmpty()) {
		smtp = QStringLiteral("smtp.163.com");
	}
	bool portOk = false;
	const int port = QString::fromLocal8Bit(qgetenv("CTP_ALERT_MAIL_PORT")).toInt(&portOk);
	const int smtpPort = (portOk && port > 0) ? port : 465;
	TradeLogger::instance().logMonitor(QStringLiteral("Email send start: host=%1 port=%2 from=%3 to=%4")
		.arg(smtp, QString::number(smtpPort), from, to));
	// QSslSocket SMTP_SSL��Ĭ�� 465������ Python smtplib.SMTP_SSL + login + sendmail ��Ч����̨�̷߳���������������
	std::thread([smtp, smtpPort, from, pass, to, title, content]() {
		QString err;
		const bool ok = SmtpSslSender::sendMail(smtp, smtpPort, from, pass, from, to, title, content, &err);
		if (ok) {
			TradeLogger::instance().logSystem("Email alert sent.");
		}
		else {
			TradeLogger::instance().logError(QStringLiteral("Email alert send failed: %1").arg(err));
		}
	}).detach();
}

void MainWindow::notifyMonitorAlert(const QString& title, const QString& content, bool isError)
{
	ui->lineEdit_29->setText(content);
	if (isError) {
		TradeLogger::instance().logError(title + ": " + content);
	}
	else {
		TradeLogger::instance().logMonitor(title + ": " + content);
	}
	qDebug() << title << content;
	trySendEmailAlert(title, content);
}

MainWindow::MainWindow(QWidget* parent) :
	
	QMainWindow(parent),
	ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	
		//........�����.............//
	ui->tableHQ_2->setColumnCount(9);


	QStringList headerHQ;
	headerHQ.append(QString::fromLocal8Bit("��Լ����"));
	headerHQ.append(QString::fromLocal8Bit("����ʱ��"));
	headerHQ.append(QString::fromLocal8Bit("���¼�"));
	headerHQ.append(QString::fromLocal8Bit("��һ��"));
	headerHQ.append(QString::fromLocal8Bit("��һ��"));
	headerHQ.append(QString::fromLocal8Bit("��һ��"));
	headerHQ.append(QString::fromLocal8Bit("��һ��"));
	headerHQ.append(QString::fromLocal8Bit("�Ƿ�"));
	headerHQ.append(QString::fromLocal8Bit("�ɽ���"));
	// headerHQ.append(QString::fromLocal8Bit("��ͣ��"));
	 //headerHQ.append(QString::fromLocal8Bit("��ͣ��"));

	ui->tableHQ_2->setHorizontalHeaderLabels(headerHQ);
	ui->tableHQ_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableHQ_2->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableHQ_2->setEditTriggers(QAbstractItemView::NoEditTriggers);


	// �����ʱ�

	QStringList headerVol;
	headerVol.append(QString::fromLocal8Bit("T-3��"));
	headerVol.append(QString::fromLocal8Bit("T-2��"));
	headerVol.append(QString::fromLocal8Bit("T-1��"));
	headerVol.append(QString::fromLocal8Bit("T��"));
	headerVol.append(QString::fromLocal8Bit("ǰ���ղ�����"));
	headerVol.append(QString::fromLocal8Bit("�����ʱ���"));
	headerVol.append(QString::fromLocal8Bit("������ֵ"));



	//........ί�б�.............//
	ui->tableWT_2->setColumnCount(9);

	QStringList headerWT_2;
	headerWT_2.append(QString::fromLocal8Bit("ί��ʱ��"));
	headerWT_2.append(QString::fromLocal8Bit("��Լ����"));
	headerWT_2.append(QString::fromLocal8Bit("����"));
	headerWT_2.append(QString::fromLocal8Bit("��ƽ"));
	headerWT_2.append(QString::fromLocal8Bit("����"));
	headerWT_2.append(QString::fromLocal8Bit("�۸�"));
	headerWT_2.append(QString::fromLocal8Bit("״̬"));
	headerWT_2.append(QString::fromLocal8Bit("ί�к�"));
	headerWT_2.append(QString::fromLocal8Bit("������"));

	ui->tableWT_2->setHorizontalHeaderLabels(headerWT_2);
	ui->tableWT_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableWT_2->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableWT_2->setEditTriggers(QAbstractItemView::NoEditTriggers);
	
	//........�ɽ���.............//
	ui->tableCJ_2->setColumnCount(8);


	QStringList headerCJ;
	headerCJ.append(QString::fromLocal8Bit("�ɽ�ʱ��"));
	headerCJ.append(QString::fromLocal8Bit("��Լ����"));
	headerCJ.append(QString::fromLocal8Bit("����"));
	headerCJ.append(QString::fromLocal8Bit("��ƽ"));
	headerCJ.append(QString::fromLocal8Bit("����"));
	headerCJ.append(QString::fromLocal8Bit("�۸�"));
	headerCJ.append(QString::fromLocal8Bit("ί�к�"));
	headerCJ.append(QString::fromLocal8Bit("������"));


	ui->tableCJ_2->setHorizontalHeaderLabels(headerCJ);
	ui->tableCJ_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableCJ_2->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableCJ_2->setEditTriggers(QAbstractItemView::NoEditTriggers);

	//........�ֱֲ�.............//
	ui->tableCC_2->setColumnCount(4);


	QStringList headerCC;

	headerCC.append(QString::fromLocal8Bit("��Լ����"));
	headerCC.append(QString::fromLocal8Bit("�ֲ�����"));
	headerCC.append(QString::fromLocal8Bit("�ֲ�����"));
	headerCC.append(QString::fromLocal8Bit("�ֲֳɱ�"));

	ui->tableCC_2->setHorizontalHeaderLabels(headerCC);
	ui->tableCC_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableCC_2->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableCC_2->setEditTriggers(QAbstractItemView::NoEditTriggers);


	//........�ʽ��.............//
	ui->tableZJ_2->setColumnCount(5);

	QStringList headerZJ;
	headerZJ.append(QString::fromLocal8Bit("�˺�"));
	headerZJ.append(QString::fromLocal8Bit("��Ȩ��"));
	headerZJ.append(QString::fromLocal8Bit("ռ�ñ�֤��"));
	headerZJ.append(QString::fromLocal8Bit("�����ʽ�"));
	headerZJ.append(QString::fromLocal8Bit("���ն�"));

	ui->tableZJ_2->setHorizontalHeaderLabels(headerZJ);
	ui->tableZJ_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableZJ_2->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableZJ_2->setEditTriggers(QAbstractItemView::NoEditTriggers);

	//........��Լ��.............//
	ui->tableHY->setColumnCount(4);

	QStringList headerHY;
	headerHY.append(QString::fromLocal8Bit("��Լ����"));
	headerHY.append(QString::fromLocal8Bit("��Լ����"));
	headerHY.append(QString::fromLocal8Bit("��Լ����"));
	headerHY.append(QString::fromLocal8Bit("��Լ����"));

	ui->tableHY->setHorizontalHeaderLabels(headerHY);
	ui->tableHY->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableHY->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableHY->setEditTriggers(QAbstractItemView::NoEditTriggers);




	QStringList headerHC;
	headerHC.append(QString::fromLocal8Bit("����ʱ��"));
	headerHC.append(QString::fromLocal8Bit("��ʾ��Ϣ"));
	headerHC.append(QString::fromLocal8Bit("�����ּ�"));
	headerHC.append(QString::fromLocal8Bit("��������"));
	headerHC.append(QString::fromLocal8Bit("�����ź�"));
	headerHC.append(QString::fromLocal8Bit("��������"));
	headerHC.append(QString::fromLocal8Bit("����ί�м�"));


	////////////////////////


	QStringList headerWT_3;

	headerWT_3.append(QString::fromLocal8Bit("ί��ʱ��"));
	headerWT_3.append(QString::fromLocal8Bit("��Լ����"));
	headerWT_3.append(QString::fromLocal8Bit("����"));
	headerWT_3.append(QString::fromLocal8Bit("��ƽ"));
	headerWT_3.append(QString::fromLocal8Bit("����"));
	headerWT_3.append(QString::fromLocal8Bit("�۸�"));
	headerWT_3.append(QString::fromLocal8Bit("״̬"));
	headerWT_3.append(QString::fromLocal8Bit("ί�к�"));
	headerWT_3.append(QString::fromLocal8Bit("������"));
	headerWT_3.append(QString::fromLocal8Bit("ʣ������"));


	/////////////////////////////////////////////////////////////////////
	 //........ί�б�4 -��س����ٷ���.............//

	QStringList headerWT_4;
	headerWT_4.append(QString::fromLocal8Bit("ί�д���"));
	headerWT_4.append(QString::fromLocal8Bit("ί�з���"));
	headerWT_4.append(QString::fromLocal8Bit("�µ�����"));
	headerWT_4.append(QString::fromLocal8Bit("ԭ�µ��۸�"));
	headerWT_4.append(QString::fromLocal8Bit("��С��λ"));
	headerWT_4.append(QString::fromLocal8Bit("���µ��۸�"));




	////////////////////////
	g_pMdUserApi = CThostFtdcMdApi::CreateFtdcMdApi();						// ��������ʵ��
	MdSpi* pMdUserSpi = new MdSpi();								// ��������ص�ʵ��
	g_pMdUserApi->RegisterSpi(pMdUserSpi);
	// ע���¼���
	//g_pMdUserApi->RegisterFront((char*)"tcp://220.248.84.86:21213");	
//	g_pMdUserApi->RegisterFront((char*)"tcp://223.166.183.94:21313");  //��ҵ�ڻ���ͨ
 //   g_pMdUserApi->RegisterFront((char*)"tcp://114.94.59.94:21313");  //��ҵ�ڻ�����
//	g_pMdUserApi->RegisterFront((char*)"tcp://114.94.59.94:21413");  //��ҵ�ڻ�����
	//g_pMdUserApi->RegisterFront((char*)"tcp://223.166.183.94:21405");
	//g_pMdUserApi->RegisterFront((char*)"tcp://114.94.59.94:21413");  //��ҵ�ڻ���������

	//g_pMdUserApi->RegisterFront((char*)"tcp://101.230.79.235:33213"); //��Զ�ڻ�����

	// g_pMdUserApi->RegisterFront((char*)"tcp://101.226.254.149:53213"); //simnow����
	g_pMdUserApi->RegisterFront((char*)env.get("CTP_Market_Url"));
	//g_pMdUserApi->RegisterFront((char*)"tcp://182.254.243.31:30012"); //simnow����
	//g_pMdUserApi->RegisterFront((char*)"tcp://182.254.243.31:40011"); //simnowȫ��
	//g_pMdUserApi->RegisterFront((char*)"tcp://114.80.104.122:51213");
	g_pMdUserApi->Init();													// ��������
  //g_pMdUserApi->Join();
	pUserApi = CThostFtdcTraderApi::CreateFtdcTraderApi();
	ptdUserSpi = new  CTraderSpi();
	pUserApi->RegisterSpi(ptdUserSpi);
	//pUserApi->RegisterFront((char*)"tcp://220.248.84.86:21305");//��������ʱ��
//	pUserApi->RegisterFront((char*)"tcp://114.94.59.94:21305");
	// pUserApi->RegisterFront((char*)"tcp://101.226.254.149:53205"); //simnow����
	pUserApi->RegisterFront((char*)env.get("CTP_Trade_Url"));
	// pUserApi->RegisterFront((char*)"tcp://182.254.243.31:30002"); //simnow����
	//pUserApi->RegisterFront((char*)"tcp://182.254.243.31:40001");//simnowȫ��
	//pUserApi->RegisterFront((char*)"tcp://101.230.79.235:33205"); //��Զ�ڻ�����
	//pUserApi->RegisterFront((char*)"tcp://175.200.217.40:41207"); //��̩
	pUserApi->SubscribePrivateTopic(THOST_TERT_QUICK);
	pUserApi->SubscribePublicTopic(THOST_TERT_QUICK);
	pUserApi->Init();

	connect((const QObject*)pMdUserSpi, SIGNAL(sendData(QString)), this, SLOT(ReceiveHQ(QString)));
	connect((const QObject*)ptdUserSpi, SIGNAL(sendDataCJ(QString)), this, SLOT(ReceiveCJ(QString)));
	connect((const QObject*)ptdUserSpi, SIGNAL(sendDataWT(QString)), this, SLOT(ReceiveWT(QString)));
	connect((const QObject*)ptdUserSpi, SIGNAL(sendDataHY(QString)), this, SLOT(ReceiveHY(QString)));
	connect((const QObject*)ptdUserSpi, SIGNAL(sendDataCC(QString)), this, SLOT(ReceiveCC(QString)));
	connect((const QObject*)ptdUserSpi, SIGNAL(sendDataZJ(QString)), this, SLOT(ReceiveZJ(QString)));
	connect((const QObject*)ptdUserSpi, SIGNAL(sendOrderInsertRsp(QString)), this, SLOT(ReceiveOrderInsertRsp(QString)));


	ui->tableHQ_2->horizontalHeader()->setVisible(true);

	ui->tableWT_2->horizontalHeader()->setVisible(true);

	ui->tableZJ_2->horizontalHeader()->setVisible(true);
	ui->tableCJ_2->horizontalHeader()->setVisible(true);
	ui->tableCC_2->horizontalHeader()->setVisible(true);

	ui->tableHY->horizontalHeader()->setVisible(true);


	ui->lineEditDm->setText("");
	ui->LotsNum->setText("1");
	refreshMonitorCountersUi();
	
	// ��ʼ������״̬��ʾ
	QString ShowStr = "";
	ShowStr = QString::fromLocal8Bit("��������");
	ui->lineEdit_28->setText(ShowStr);


	//���岨���ʲ���

	   ///////////////////////WT3�Ҽ��˵�

	connect(ui->pushButton_T1, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_T1_clicked()));





	// ��������״̬�ź�
	connect((const QObject*)ptdUserSpi, SIGNAL(networkStatusChanged(bool)), this, SLOT(updateNetworkStatus(bool)));
	
	// ���Զ�����ť
	connect(ui->pushButton_TestNetwork, SIGNAL(clicked()), this, SLOT(on_pushButton_TestNetwork_clicked()));

	connect(ui->pushButton_logout, SIGNAL(clicked()), this, SLOT(on_pushButton_logout_clicked()));

	// Ϊ tableWT_2 �����Ҽ��˵���������
	ui->tableWT_2->setContextMenuPolicy(Qt::CustomContextMenu);
	connect(ui->tableWT_2, SIGNAL(customContextMenuRequested(const QPoint&)), this, SLOT(OnWTmenu(const QPoint&)));
	connect(ui->actioncd, SIGNAL(triggered()), this, SLOT(ct()));



	
	//�������ǰ����K��
	// ��Btn��¼���浼��



	///////////////////////�Ҽ��˵�
	Sleep(1000);
	QTimer* timerT = new QTimer;
	connect(timerT, &QTimer::timeout, this, [&]() {
		ui->pushButton_32->click();

		});
	timerT->start(50);
	QTimer* timer = new QTimer;
	connect(timer, &QTimer::timeout, this, [&]() {
		//n�������һ�Σ����ɶ����, ��ֻ�ܽ���ʱ��
		if (TimeBar == 1)
		{
			// ui->pushButton->click();
		}

		});
	timer->start(100);

    // ��� SSL ״̬
    checkSslStatus();
}

MainWindow::~MainWindow()
{
	delete ui;
}

void MainWindow::checkSslStatus()
{
    QString buildVersion = QSslSocket::sslLibraryBuildVersionString();
    QString runtimeVersion = QSslSocket::sslLibraryVersionString();
    bool supportsSsl = QSslSocket::supportsSsl();
    
    TradeLogger::instance().logSystem(QString("SSL Status: supports=%1, build=%2, runtime=%3")
        .arg(supportsSsl ? "true" : "false", 
             buildVersion.isEmpty() ? "N/A" : buildVersion,
             runtimeVersion.isEmpty() ? "N/A" : runtimeVersion));
    
    if (!supportsSsl) {
        QString msg = QString::fromLocal8Bit("SSL δ���� - �ʼ����͹��ܽ������á��밲װ OpenSSL �� (libssl-1_1-x64.dll �� libcrypto-1_1-x64.dll) ������Ŀ¼��");
        ui->lineEdit_28->setText(msg);
        TradeLogger::instance().logError(msg);
    }
}


void MainWindow::ReceiveHQ(QString Tick)
{
	QStringList strlist = Tick.split(",");
	if (strlist.size() < 9)
	{
		return;
	}

	const QString& instrumentId = strlist.at(0);
	int targetRow = -1;
	for (int i = 0; i < ui->tableHQ_2->rowCount(); ++i)
	{
		QTableWidgetItem* codeItem = ui->tableHQ_2->item(i, 0);
		if (codeItem != nullptr && codeItem->text() == instrumentId)
		{
			targetRow = i;
			break;
		}
	}

	if (targetRow == -1)
	{
		targetRow = ui->tableHQ_2->rowCount();
		ui->tableHQ_2->insertRow(targetRow);
	}

	for (int col = 0; col < 9; ++col)
	{
		QTableWidgetItem* item = ui->tableHQ_2->item(targetRow, col);
		if (item == nullptr)
		{
			item = new QTableWidgetItem();
			ui->tableHQ_2->setItem(targetRow, col, item);
		}
		item->setText(strlist.at(col));
	}
}



void MainWindow::ReceiveCJ(QString Tick)
{
	QStringList strlist = Tick.split(",");
	QString buysell = strlist.at(2);  // 0 ���� 1����
	QString openclose = strlist.at(3); // 0���� 1ƽ�� 3 ƽ�� 4 ƽ��
	int buysellI = buysell.toInt();
	int opencloseI = openclose.toInt();
	QString CJPriceQ = strlist.at(5); // �����ҪС�İ� 
	QString dmT = strlist.at(1);
	int lotsT = strlist.at(4).toDouble();
	double CJPrice = CJPriceQ.toDouble();

	  //��ʾ�ɽ���
	if (strlist.at(2) == "0") {
		buysell = QString::fromLocal8Bit("����");
	}
	else {
		buysell = QString::fromLocal8Bit("����");
	}

	if (strlist.at(3) == "0") {
		openclose = QString::fromLocal8Bit("����");
	}
	else if (strlist.at(3) == "4") {
		openclose = QString::fromLocal8Bit("ƽ��");
	}
	else {
		openclose = QString::fromLocal8Bit("ƽ��");
	}
	int row = ui->tableCJ_2->rowCount();
	ui->tableCJ_2->insertRow(row);
	ui->tableCJ_2->setItem(row, 0, new QTableWidgetItem(strlist.at(0)));
	ui->tableCJ_2->setItem(row, 1, new QTableWidgetItem(strlist.at(1)));
	ui->tableCJ_2->setItem(row, 2, new QTableWidgetItem(buysell));
	ui->tableCJ_2->setItem(row, 3, new QTableWidgetItem(openclose));
	ui->tableCJ_2->setItem(row, 4, new QTableWidgetItem(strlist.at(4)));
	ui->tableCJ_2->setItem(row, 5, new QTableWidgetItem(strlist.at(5)));
	ui->tableCJ_2->setItem(row, 6, new QTableWidgetItem(strlist.at(6)));
	ui->tableCJ_2->setItem(row, 7, new QTableWidgetItem(strlist.at(7)));
}

void MainWindow::ReceiveWT(QString Tick)
{
	QStringList strlist = Tick.split(",");
	//if(strlist.at(7)=="")return;
	QString buysell = "";
	QString openclose = "";
	if (strlist.at(2) == "0") {
		buysell = QString::fromLocal8Bit("����");
	}
	else {
		buysell = QString::fromLocal8Bit("����");
	}
	if (strlist.at(3) == "0") {
		openclose = QString::fromLocal8Bit("����");
	}
	else if (strlist.at(3) == "4") {
		openclose = QString::fromLocal8Bit("ƽ��");
	}
	else {
		openclose = QString::fromLocal8Bit("ƽ��");
	}
	for (int i = 0; i < ui->tableWT_2->rowCount(); i++)
	{
		if (ui->tableWT_2->item(i, 7)->text() == strlist.at(7)) {
			ui->tableWT_2->setItem(i, 0, new QTableWidgetItem(strlist.at(0)));
			ui->tableWT_2->setItem(i, 1, new QTableWidgetItem(strlist.at(1)));
			ui->tableWT_2->setItem(i, 2, new QTableWidgetItem(buysell));
			ui->tableWT_2->setItem(i, 3, new QTableWidgetItem(openclose));
			ui->tableWT_2->setItem(i, 4, new QTableWidgetItem(strlist.at(4)));
			ui->tableWT_2->setItem(i, 5, new QTableWidgetItem(strlist.at(5)));
			ui->tableWT_2->setItem(i, 6, new QTableWidgetItem(strlist.at(6)));
			ui->tableWT_2->setItem(i, 7, new QTableWidgetItem(strlist.at(7)));
			ui->tableWT_2->setItem(i, 8, new QTableWidgetItem(strlist.at(8)));
			return;
		}
	}

	int row = ui->tableWT_2->rowCount();
	ui->tableWT_2->insertRow(row);
	ui->tableWT_2->setItem(row, 0, new QTableWidgetItem(strlist.at(0)));
	ui->tableWT_2->setItem(row, 1, new QTableWidgetItem(strlist.at(1)));
	ui->tableWT_2->setItem(row, 2, new QTableWidgetItem(buysell));
	ui->tableWT_2->setItem(row, 3, new QTableWidgetItem(openclose));
	ui->tableWT_2->setItem(row, 4, new QTableWidgetItem(strlist.at(4)));
	ui->tableWT_2->setItem(row, 5, new QTableWidgetItem(strlist.at(5)));
	ui->tableWT_2->setItem(row, 6, new QTableWidgetItem(strlist.at(6)));
	ui->tableWT_2->setItem(row, 7, new QTableWidgetItem(strlist.at(7)));
	ui->tableWT_2->setItem(row, 8, new QTableWidgetItem(strlist.at(8)));
}


void MainWindow::on_pushButton_6_clicked()
{
	// ���UI������߼����Ƴ��������ղ۷�ֹ���Ӳ������±������⡣
}
void MainWindow::on_pushButton_7_clicked()
{
	CThostFtdcQryOrderField req = { 0 };
	memset(&req, 0, sizeof(req));
	strcpy(req.BrokerID, env.get("BrokerID"));
	strcpy(req.InvestorID, env.get("CTP_Account"));
	int showPushButton_7N = pUserApi->ReqQryOrder(&req, ++iRequestID);
}

void MainWindow::on_pushButton_T1_clicked()
{
	on_pushButton_7_clicked();
	if (ptdUserSpi != nullptr) {
		ptdUserSpi->ReqQryInvestorPosition();
	}
}



void MainWindow::on_pushButton_16_clicked()
{
	ui->tableWT_2->setRowCount(0);
}


void MainWindow::ReceiveCC(QString Tick)
{
	QStringList strlist = Tick.split(",");
	QString lx;
	if (strlist.at(1) == "2") {
		lx = QString::fromLocal8Bit("��");
	}
	else if (strlist.at(1) == "3") {
		lx = QString::fromLocal8Bit("��");
	}
	int row = ui->tableCC_2->rowCount();
	ui->tableCC_2->insertRow(row);
	ui->tableCC_2->setItem(row, 0, new QTableWidgetItem(strlist.at(0)));
	ui->tableCC_2->setItem(row, 1, new QTableWidgetItem(lx));
	ui->tableCC_2->setItem(row, 2, new QTableWidgetItem(strlist.at(2)));
	ui->tableCC_2->setItem(row, 3, new QTableWidgetItem(strlist.at(3)));

}


void MainWindow::ReceiveZJ(QString Tick)
{
	QStringList strlist = Tick.split(",");
	int row = ui->tableZJ_2->rowCount();
	ui->tableZJ_2->insertRow(row);
	ui->tableZJ_2->setItem(row, 0, new QTableWidgetItem(strlist.at(0)));
	ui->tableZJ_2->setItem(row, 1, new QTableWidgetItem(strlist.at(1)));
	ui->tableZJ_2->setItem(row, 2, new QTableWidgetItem(strlist.at(2)));
	ui->tableZJ_2->setItem(row, 3, new QTableWidgetItem(strlist.at(3)));
	ui->tableZJ_2->setItem(row, 4, new QTableWidgetItem(strlist.at(4)));
}

void MainWindow::ReceiveHY(QString Tick)
{
	QStringList strlist = Tick.split(",");
	int row = ui->tableHY->rowCount();
	ui->tableHY->insertRow(row);
	ui->tableHY->setItem(row, 0, new QTableWidgetItem(strlist.at(0)));
	ui->tableHY->setItem(row, 1, new QTableWidgetItem(strlist.at(1)));
	ui->tableHY->setItem(row, 2, new QTableWidgetItem(strlist.at(2)));
	ui->tableHY->setItem(row, 3, new QTableWidgetItem(strlist.at(3)));

}

void MainWindow::OnWTmenu(const QPoint& pt)
{
	qDebug() << "onwtmenu";
	const QModelIndex index = ui->tableWT_2->indexAt(pt);
	if (index.isValid()) {
		ui->tableWT_2->selectRow(index.row());
	}
	QMenu menu;
	menu.addAction(ui->actioncd);
	menu.addAction(ui->actioncdbu);
	menu.exec(ui->tableWT_2->viewport()->mapToGlobal(pt));

}

void MainWindow::ct()
{
	on_pushButton_29_clicked();
}

bool MainWindow::isNonTradingDay(int year, int month, int day, const std::unordered_set<std::string>& holidays)
{
	std::tm date = {};
	date.tm_year = year - 1900; // tm_year �Ǵ� 1900 �꿪ʼ������
	date.tm_mon = month - 1;    // tm_mon �Ǵ� 0 ��ʼ���·�
	date.tm_mday = day;
	std::mktime(&date); // �淶�����ڽṹ

	// ����Ƿ�����ĩ
	bool isWeekend = (date.tm_wday == 6) || (date.tm_wday == 0);

	// ����Ƿ��ڼ����б���
	std::ostringstream oss;
	oss << std::put_time(&date, "%Y%m%d");
	std::string formattedDate = oss.str();
	bool isHoliday = holidays.find(formattedDate) != holidays.end();

	return isWeekend || isHoliday;
}
std::unordered_set<std::string> MainWindow::readHolidaysFromCSV(const std::string& filename)
{
	std::unordered_set<std::string> holidays;
	std::ifstream file(filename);
	std::string line;
	while (std::getline(file, line)) {
		// ȥ����β�Ļ��з��������Ҫ�Ļ���Ҳ����ȥ��ǰ����β��ո�
		line.erase(std::remove(line.begin(), line.end(), '\n'), line.end());
		// ֱ�����ӵ����ڼ����У�����ÿ�ж���һ����Ч�ļ������ڣ�
		holidays.insert(line);
	}
	file.close();
	return holidays;
}
std::vector<std::string> MainWindow::getTradingDays(int year, const std::unordered_set<std::string>& holidays)
{
	std::vector<std::string> tradingDays;
	std::tm firstDayOfYear = {};
	firstDayOfYear.tm_year = year - 1900;
	firstDayOfYear.tm_mon = 0; // һ��
	firstDayOfYear.tm_mday = 1;
	std::mktime(&firstDayOfYear); // ��ʼ�����ڽṹ

	std::tm currentDate = firstDayOfYear;
	while (currentDate.tm_year == year - 1900) {
		if (!isNonTradingDay(currentDate.tm_year + 1900, currentDate.tm_mon + 1, currentDate.tm_mday, holidays)) {
			// ��ʽ������Ϊ YYYYMMDD �����ӵ����������
			std::ostringstream oss;
			oss << std::put_time(&currentDate, "%Y%m%d");
			tradingDays.push_back(oss.str());
		}
		// ǰ������һ��
		currentDate.tm_mday++;
		std::mktime(&currentDate); // ���¹淶�����ڽṹ�Դ����·ݺ���ݵı��
	}

	return tradingDays;
}
void MainWindow::on_pushButton_4_clicked()
{
	CThostFtdcReqUserLoginField req;
	memset(&req, 0, sizeof(req));

	// strcpy(req.BrokerID, "66666");
	// strcpy(req.UserID, "7120203110");
	// strcpy(req.Password, "12344321");
	strcpy(req.BrokerID, env.get("BrokerID"));
	strcpy(req.UserID, env.get("CTP_Account"));
	strcpy(req.Password, env.get("CTP_Password"));
	int iResult = pUserApi->ReqUserLogin(&req, ++iRequestID);
	if (iResult == -1)
	{
		ui->lineEdit_22->setText(QString::fromLocal8Bit("�˻�û�е�¼"));
		TradeLogger::instance().logError("UI login button pressed, ReqUserLogin failed to send.");
	}
	if (iResult == 0)
	{
		ui->lineEdit_22->setText(QString::fromLocal8Bit("�˻���¼�ɹ�"));
		TradeLogger::instance().logSystem("UI login button pressed, ReqUserLogin sent.");
	}
	
}

void MainWindow::on_pushButton_logout_clicked()
{
	if (pUserApi == nullptr)
	{
		ui->lineEdit_22->setText(QString::fromLocal8Bit("�˻��ǳ�ʧ��"));
		TradeLogger::instance().logError("Logout failed: trader api is null.");
		return;
	}

	CThostFtdcUserLogoutField req;
	memset(&req, 0, sizeof(req));
	// strcpy(req.BrokerID, "66666");
	// strcpy(req.UserID, "7120203110");
	strcpy(req.BrokerID, env.get("BrokerID"));
	strcpy(req.UserID, env.get("CTP_Account"));

	int iResult = pUserApi->ReqUserLogout(&req, ++iRequestID);
	if (iResult == 0)
	{
		ui->lineEdit_22->setText(QString::fromLocal8Bit("�˻��ǳ�"));
		TradeLogger::instance().logSystem("ReqUserLogout sent.");
	}
	else
	{
		ui->lineEdit_22->setText(QString::fromLocal8Bit("�˻��ǳ�ʧ��"));
		TradeLogger::instance().logError(QString("ReqUserLogout failed to send, ret=%1").arg(iResult));
	}
}

void MainWindow::on_pushButton_3_clicked()
{
	QString dmInput = ui->lineEditDm->text();
	int lotsInput = ui->LotsNum->text().toInt();
	int index = ui->comboBoxxd->currentIndex();
	QString lx;
	double Wtprice;
	double OrderPrice = ui->lineEditPrice->text().toDouble();
	double ZhuiJia = 0.0;

	if (index == 0) {
		lx = "kd";
		Wtprice = OrderPrice + ZhuiJia;

	}
	else if (index == 1) {

		lx = "pd";
		Wtprice = OrderPrice + ZhuiJia;
	}
	else if (index == 2) {
		lx = "kk";
		Wtprice = OrderPrice - ZhuiJia;
	}
	else if (index == 3) {

		lx = "pk";
		Wtprice = OrderPrice - ZhuiJia;
	}

	else if (index == 4) {


		lx = "pdj";
		Wtprice = OrderPrice + ZhuiJia;
	}
	else if (index == 5) {


		lx = "pkj";
		Wtprice = OrderPrice - ZhuiJia;

	}
	else if (index == 6) {

		lx = "pdz";
		Wtprice = OrderPrice + ZhuiJia;
	}
	else if (index == 7) {

		lx = "pkz";
		Wtprice = OrderPrice - ZhuiJia;

	}

	ptdUserSpi->ReqOrderInsert(dmInput, lx, lotsInput, Wtprice);
	TradeLogger::instance().logTrade(QString("UI send order, instrument=%1, type=%2, lots=%3, price=%4")
		.arg(dmInput).arg(lx).arg(lotsInput).arg(Wtprice, 0, 'f', 2));
	++m_orderCount;
	refreshMonitorCountersUi();
	const int threshold = getOrderAlertThreshold();
	if (m_orderCount > threshold) {
		notifyMonitorAlert(QString::fromLocal8Bit("�ظ���������ͳ�Ƴ�����ֵ"),
			QString::fromLocal8Bit("��������=%1����ֵ=%2").arg(m_orderCount).arg(threshold),
			false);
		// �����״�Խ����ֵʱ����������ÿ�α������ظ�����
		if (m_orderCount == threshold + 1) {
			QMessageBox::information(this,
				QString::fromLocal8Bit("��ʾ"),
				QString::fromLocal8Bit("�ظ���������ͳ�ƹ���ֵ"));
		}
	}

}

void MainWindow::on_pushButton_29_clicked()
{
	if (ptdUserSpi == nullptr) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("δ����"));
		TradeLogger::instance().logError("Cancel order failed: trader spi is null.");
		return;
	}
	const int rowCount = ui->tableWT_2->rowCount();
	if (rowCount <= 0) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("��ί��"));
		TradeLogger::instance().logMonitor("Cancel order skipped: no order rows.");
		return;
	}
	int targetRow = ui->tableWT_2->currentRow();
	if (targetRow < 0 || targetRow >= rowCount) {
		targetRow = rowCount - 1; // Ĭ�ϳ����һ��ί��
	}
	QTableWidgetItem* statusItem = ui->tableWT_2->item(targetRow, 6);
	QTableWidgetItem* orderSysItem = ui->tableWT_2->item(targetRow, 7);
	QTableWidgetItem* exchangeItem = ui->tableWT_2->item(targetRow, 8);
	if (statusItem == nullptr || orderSysItem == nullptr || exchangeItem == nullptr) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("ί������ȱʧ"));
		TradeLogger::instance().logError("Cancel order failed: selected row data missing.");
		return;
	}
	const QString status = statusItem->text().trimmed();
	if (status == QString::fromLocal8Bit("�ѳ���")) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("�ѳ�"));
		TradeLogger::instance().logMonitor("Cancel order skipped: order already canceled.");
		return;
	}
	if (status == QString::fromLocal8Bit("ȫ���ɽ�")) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("�ѳ�"));
		TradeLogger::instance().logMonitor("Cancel order skipped: order already fully traded.");
		return;
	}
	// CTP �� OrderSysID ���ܰ���ǰ���ո񣬲��� trim������ᵼ�¡��Ҳ�����Ӧ��������
	const QString orderSysID = orderSysItem->text();
	const QString exchangeID = exchangeItem->text().trimmed();
	if (orderSysID.trimmed().isEmpty() || exchangeID.isEmpty()) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("ί�к�Ϊ��"));
		TradeLogger::instance().logError("Cancel order failed: orderSysId or exchange empty.");
		return;
	}
	ptdUserSpi->ReqOrderAction("66666", orderSysID, exchangeID);
	ui->lineEdit_29->setText(QString::fromLocal8Bit("�ѷ�����"));
	TradeLogger::instance().logTrade(QString("UI send cancel, orderSysId=%1, exchange=%2").arg(orderSysID).arg(exchangeID));
	++m_cancelCount;
	refreshMonitorCountersUi();
	const int threshold = getCancelAlertThreshold();
	if (m_cancelCount > threshold) {
		notifyMonitorAlert(QString::fromLocal8Bit("��������������ֵ"),
			QString::fromLocal8Bit("��������=%1����ֵ=%2").arg(m_cancelCount).arg(threshold),
			false);
		// �����״�Խ����ֵʱ����������ÿ�γ������ظ�����
		if (m_cancelCount == threshold + 1) {
			QMessageBox::information(this,
				QString::fromLocal8Bit("��ʾ"),
				QString::fromLocal8Bit("��������ͳ��ֵ������ֵ"));
		}
	}
}


string MainWindow::minuteKey(const string& time)
{
	istringstream ss(time);
	int hours, minutes, seconds;
	char colon1, colon2;
	ss >> hours >> colon1 >> minutes >> colon2 >> seconds;
	ostringstream minuteStr;
	minuteStr << setfill('0') << setw(2) << hours << ":" << setw(2) << minutes;
	return minuteStr.str();
}

map<string, tuple<double, double, double, double>> MainWindow::generateOHLCV(const vector<DataRecord>& records)
{
	map<string, tuple<double, double, double, double>> ohlcv_data;
	string previous_minute = "";
	double open_price = 0, high_price = 0, low_price = DBL_MAX, close_price = 0; // ��ʼ���۸����

	for (const auto& record : records) {
		string minute = minuteKey(record.time);

		if (minute != previous_minute) {
			// ������Ӹı��ˣ�����ǰһ�����ӵ����ݣ�����еĻ���
			if (!previous_minute.empty()) {
				ohlcv_data[previous_minute] = make_tuple(open_price, high_price, low_price, close_price);
			}
			// ��ʼ���·��ӵ�����
			open_price = record.currentPrice;
			high_price = record.currentPrice;
			low_price = record.currentPrice;
			close_price = record.currentPrice;
			previous_minute = minute;
		}
		else {
			// ���µ�ǰ���ӵ�����
			high_price = max(high_price, record.currentPrice);
			low_price = min(low_price, record.currentPrice);
			close_price = record.currentPrice;
		}
	}

	// �������һ�����ӵ�����
	if (!previous_minute.empty()) {
		ohlcv_data[previous_minute] = make_tuple(open_price, high_price, low_price, close_price);
	}

	return ohlcv_data;
}

tuple<double, double> MainWindow::calculateOHLC(const string& filename)
{
	// ���ڴ洢����OHLC���ݵı���
	double overall_open_price = 0.0;
	double overall_high_price = numeric_limits<double>::lowest();
	double overall_low_price = numeric_limits<double>::max();
	double overall_close_price = 0.0;
	bool first_valid_line = true; // ����Ƿ�Ϊ�ļ��ĵ�һ����Ч���ݣ��������ÿ��̼ۣ�

	// ���������ļ�������
	std::ifstream inputFile(filename);

	// ����ļ��Ƿ�ɹ���
	if (!inputFile.is_open()) {
		std::cerr << "�޷����ļ�: " << filename << std::endl;
		// �������ǿ���ѡ���׳��쳣�򷵻��ض��Ĵ���ֵ
		// Ϊ�˼򻯣������������ͺ���ߵĿ���doubleֵ��Ϊ�����־
		return make_tuple(numeric_limits<double>::lowest(), numeric_limits<double>::max());
	}

	// ��ȡ��������һ�У�����������Ч���ݣ�
	string firstInvalidLine;
	getline(inputFile, firstInvalidLine);

	// ��ȡ�ļ����ݲ�����
	std::string line;
	while (std::getline(inputFile, line)) {
		// ʹ���ַ���������ÿһ��
		std::stringstream ss(line);
		std::string instrumentID, time, lastPrice, bid1Price, bid1Vol, ask1Price, ask1Vol;

		// ��ȡ�ֶΣ�ע�⣺��������ֶ�֮�����ɿո�ָ��ģ�
		if (ss >> instrumentID >> time >> lastPrice >> bid1Price >> bid1Vol >> ask1Price >> ask1Vol) {
			// ��lastPriceת��Ϊdouble����
			double currentPrice = stod(lastPrice);

			// ������ļ��ĵ�һ����Ч���ݣ����ÿ��̼�
			if (first_valid_line) {
				overall_open_price = currentPrice;
				overall_high_price = currentPrice;
				overall_low_price = currentPrice;
				first_valid_line = false;
			}
			else {
				// ������߼ۺ���ͼ�
				overall_high_price = max(overall_high_price, currentPrice);
				overall_low_price = min(overall_low_price, currentPrice);
			}

			// �������̼ۣ���ѭ�������һ�ε����У��������ļ������һ�ʽ��׼۸�
			overall_close_price = currentPrice;
		}
		else {
			std::cerr << "��������: �޷������ж�ȡ�����ֶ�" << std::endl;
		}
	}

	// �ر��ļ�
	inputFile.close();

	// ������߼ۺ���ͼ�
	return make_tuple(overall_high_price, overall_low_price);
}

tuple<double, double> MainWindow::calculateOHLCDOC(const string& filename)
{
	// ���ڴ洢����OHLC���ݵı���
	double overall_open_price = 0.0;
	double overall_high_price = numeric_limits<double>::lowest();
	double overall_low_price = numeric_limits<double>::max();
	double overall_close_price = 0.0;
	bool first_valid_line = true; // ����Ƿ�Ϊ�ļ��ĵ�һ����Ч���ݣ��������ÿ��̼ۣ�

	// ���������ļ�������
	std::ifstream inputFile(filename);

	// ����ļ��Ƿ�ɹ���
	if (!inputFile.is_open()) {
		std::cerr << "�޷����ļ�: " << filename << std::endl;
		// �������ǿ���ѡ���׳��쳣�򷵻��ض��Ĵ���ֵ
		// Ϊ�˼򻯣������������ͺ���ߵĿ���doubleֵ��Ϊ�����־
		return make_tuple(numeric_limits<double>::lowest(), numeric_limits<double>::max());
	}

	// ��ȡ��������һ�У�����������Ч���ݣ�
	string firstInvalidLine;
	getline(inputFile, firstInvalidLine);

	// ��ȡ�ļ����ݲ�����
	std::string line;
	while (std::getline(inputFile, line)) {
		// ʹ���ַ���������ÿһ��
		std::stringstream ss(line);
		std::string instrumentID, time, lastPrice, bid1Price, bid1Vol, ask1Price, ask1Vol;

		// ��ȡ�ֶΣ�ע�⣺��������ֶ�֮�����ɿո�ָ��ģ�
		if (ss >> instrumentID >> time >> lastPrice >> bid1Price >> bid1Vol >> ask1Price >> ask1Vol) {
			// ��lastPriceת��Ϊdouble����
			double currentPrice = stod(lastPrice);

			// ������ļ��ĵ�һ����Ч���ݣ����ÿ��̼�
			if (first_valid_line) {
				overall_open_price = currentPrice;
				overall_high_price = currentPrice;
				overall_low_price = currentPrice;
				first_valid_line = false;
			}
			else {
				// ������߼ۺ���ͼ�
				overall_high_price = max(overall_high_price, currentPrice);
				overall_low_price = min(overall_low_price, currentPrice);
			}

			// �������̼ۣ���ѭ�������һ�ε����У��������ļ������һ�ʽ��׼۸�
			overall_close_price = currentPrice;
		}
		else {
			std::cerr << "��������: �޷������ж�ȡ�����ֶ�" << std::endl;
		}
	}

	// �ر��ļ�
	inputFile.close();

	// ������߼ۺ���ͼ�
	return make_tuple(overall_open_price, overall_close_price);
}

tuple<double, double, double> MainWindow::ShowSpecialData(const string& filename)
{
	double LastPrice900 = numeric_limits<double>::lowest();
	double LastPrice1500 = numeric_limits<double>::lowest();
	double LastPrice230 = numeric_limits<double>::lowest();

	ifstream inputFile(filename);
	if (!inputFile.is_open()) {
		cerr << "�޷����ļ�: " << filename << endl;
		// ��������ֵ��ʾ��������ʹ����Ϳ��ܵ�doubleֵ��Ϊռλ����
		return make_tuple(LastPrice900, LastPrice1500, LastPrice230);
	}

	string line;
	while (getline(inputFile, line)) {
		stringstream ss(line);
		string instrumentID, time, lastPrice, bid1Price, bid1Vol, ask1Price, ask1Vol;

		// �����ֶ�֮�����Ʊ����ָ�������ǿո�����Ӧ�ظ��ģ�
		if (ss >> instrumentID >> time >> lastPrice >> bid1Price >> bid1Vol >> ask1Price >> ask1Vol) {
			double currentPrice = stod(lastPrice);

			if (time == "09:00:00") {
				LastPrice900 = currentPrice;
			}
			else if (time == "15:00:00") {
				LastPrice1500 = currentPrice;
			}
			else if (time == "02:30:00") {
				LastPrice230 = currentPrice;
			}
		}
		else {
			cerr << "��������: �޷������ж�ȡ�����ֶ�" << endl;
		}
	}

	inputFile.close();

	// ���ذ��������ض�ʱ�����ּۼ�¼��Ԫ��
	return make_tuple(LastPrice900, LastPrice1500, LastPrice230);
}

vector<TickData> MainWindow::readTickData(const string& fileName)
{

	vector<TickData> tickDataList;
	ifstream file(fileName);
	if (!file.is_open()) {
		cerr << "Failed to open file: " << fileName << endl;
		return tickDataList;
	}
	string firstLine;
	// ��ȡ��������һ��
	if (getline(file, firstLine)) {
		string line;
		// �ӵڶ��п�ʼ��ȡ
		while (getline(file, line)) {
			if (line.empty() || line[0] == '#') { // �������л�ע���У�����еĻ���
				continue;
			}

			TickData tickData;
			istringstream iss(line);

			// �����ֶ�֮���ɿո���Ʊ����ָ��������ֶο����ǹ̶��ģ�������Ҫ����ʵ�����������
			// ע�⣺setw ��������ܲ��Ǳ�Ҫ�ģ�������֪��ÿ���ֶε�ȷ�п��ȣ�����ϣ���ض�����
			// ��ʵ��Ӧ���У����õ�����������ʹ�ø����Ľ������������簴�ָ����ָ��ַ���
			// ����������û�о�����ֶο��Ⱥͷָ�����Ϣ������ֻ�Ǳ�������ԭ���Ĵ���ṹ
			// �������Ҫ����ʵ�����ݸ�ʽ���е���
			iss >> tickData.instrumentID
				>> tickData.time
				>> tickData.lastPrice
				>> tickData.bid1Price
				>> tickData.bid1Vol
				>> tickData.ask1Price
				>> tickData.ask1Vol
				>> tickData.volumeD;

			// ����������������ӵ��б���
			tickDataList.push_back(tickData);
		}
	}
	else {
		cerr << "Failed to read the first line of the file: " << fileName << endl;
	}

	file.close();
	return tickDataList;
}
DataRecordTick MainWindow::parseLine(const std::string& line)
{
	DataRecordTick record;
	istringstream iss(line);
	string token;
	int index = 0;

	while (getline(iss, token, '\t')) {
		switch (index) {
		case 0: record.variety = token; break;
		case 1: record.time = token; break;
		case 2: record.currentPrice = stod(token); break;
		case 3: record.buyPrice1 = stod(token); break;
		case 4: record.buyVolume1 = stoi(token); break;
		case 5: record.sellPrice1 = stod(token); break;
		case 6: record.sellVolume1 = stoi(token); break;
			// ����������ֶΣ��������������� case
		}
		++index;
	}

	return record;
}

vector<DataRecordTick> MainWindow::readDataFromFile(const string& filename)
{
	vector<DataRecordTick> records;
	ifstream file(filename);
	string line;

	if (!file.is_open()) {
		cerr << "Unable to open file: " << filename << endl;
		return records;
	}

	// ��ȡ��������һ�� ��һ���ǽ�����18��30���ҵ�һ����������
	getline(file, line);
	while (getline(file, line)) {
		records.push_back(parseLine(line));
	}

	file.close();
	return records;
}

unordered_map<string, tuple<double, double, double, double>> MainWindow::generateOHLCVTick(const vector<DataRecordTick>& records)
{
	unordered_map<string, tuple<double, double, double, double>> ohlcv_data;
	string previous_minute = "";
	double open_price = 0, high_price = 0, low_price = DBL_MAX, close_price = 0;

	for (const auto& record : records) {
		string minute = record.time.substr(0, 5); // ����ʱ���ʽΪ HH:MM

		if (minute != previous_minute) {
			if (!previous_minute.empty()) {
				ohlcv_data[previous_minute] = make_tuple(open_price, high_price, low_price, close_price);
			}
			open_price = record.currentPrice;
			high_price = record.currentPrice;
			low_price = record.currentPrice;
			close_price = record.currentPrice;
			previous_minute = minute;
		}
		else {
			high_price = max(high_price, record.currentPrice);
			low_price = min(low_price, record.currentPrice);
			close_price = record.currentPrice;
		}
	}

	if (!previous_minute.empty()) {
		ohlcv_data[previous_minute] = make_tuple(open_price, high_price, low_price, close_price);
	}

	return ohlcv_data;
}

unordered_map<string, tuple<double, double, double, double>> MainWindow::generateOHLCVTickCurrentPrice(const vector<DataRecord>& records)
{
	unordered_map<string, tuple<double, double, double, double>> ohlcv_data;
	string previous_minute = "";
	double open_price = 0, high_price = 0, low_price = DBL_MAX, close_price = 0;

	for (const auto& record : records) {
		string minute = record.time.substr(0, 5); // ����ʱ���ʽΪ HH:MM
		if (minute != previous_minute) {
			if (!previous_minute.empty()) {
				ohlcv_data[previous_minute] = make_tuple(open_price, high_price, low_price, close_price);
			}
			open_price = record.currentPrice;
			high_price = record.currentPrice;
			low_price = record.currentPrice;
			close_price = record.currentPrice;
			previous_minute = minute;
		}
		else {
			high_price = max(high_price, record.currentPrice);
			low_price = min(low_price, record.currentPrice);
			close_price = record.currentPrice;
		}
	}

	if (!previous_minute.empty()) {
		ohlcv_data[previous_minute] = make_tuple(open_price, high_price, low_price, close_price);
	}

	return ohlcv_data;
}

int MainWindow::timeToMinutesSince2100(const std::string& timeStr)
{
	QString qTimeStr = QString::fromStdString(timeStr);
	QTime time(qTimeStr.section(':', 0, 0).toInt(), qTimeStr.section(':', 1, 1).toInt());
	QDate currentDate = QDate::currentDate();
	QTime baseTime(21, 0);

	QDateTime givenDateTime(currentDate, time);
	QDateTime baseDateTime(currentDate, baseTime);

	qint64 secondsDifference = givenDateTime.secsTo(baseDateTime);
	int minutesDifference = static_cast<int>(secondsDifference / 60);

	// �������ʱ����21:00֮ǰ��������Ϊ���յ�ʱ�䣨������Ҫ���Ϊ������
	// ���ǿ���ͨ���򵥵�����һ��ƫ������һ��ķ���������ʵ����һ��
	if (givenDateTime < baseDateTime) {
		minutesDifference += 24 * 60; // ����һ��ķ�������Ϊƫ����
	}

	return minutesDifference;
}

unordered_map<string, tuple<double, double, double, double>> MainWindow::generateOHLCVTickCurrentPriceMin3(const vector<DataRecord>& records)
{
	std::unordered_map<std::string, std::tuple<double, double, double, double>> ohlcv_data;
	std::string previous_interval = "";
	double open_price = 0, high_price = 0, low_price = std::numeric_limits<double>::max(), close_price = 0;

	for (const auto& record : records) {
		int minutesSince2100 = MainWindow::minutesSince2100(record.time);
		int interval_index = std::floor(minutesSince2100 / 3.0); // ����3�������������
		std::string sortKey = std::to_string(interval_index);

		if (sortKey != previous_interval) {
			if (!previous_interval.empty()) {
				ohlcv_data[previous_interval] = std::make_tuple(open_price, high_price, low_price, close_price);
			}
			open_price = record.currentPrice;
			high_price = record.currentPrice;
			low_price = record.currentPrice;
			close_price = record.currentPrice;
			previous_interval = sortKey;
		}
		else {
			high_price = std::max(high_price, record.currentPrice);
			low_price = std::min(low_price, record.currentPrice);
			close_price = record.currentPrice;
		}
	}

	if (!previous_interval.empty()) {
		ohlcv_data[previous_interval] = std::make_tuple(open_price, high_price, low_price, close_price);
	}

	return ohlcv_data;
}

int MainWindow::minutesSince2100(const std::string& timeStr)
{
	std::tm tm = {};
	std::istringstream ss(timeStr);
	ss >> std::get_time(&tm, "%H:%M:%S");

	std::time_t rawtime = std::mktime(&tm);
	std::tm* now = std::localtime(&rawtime);

	// ��ȡ����21:00:00��time_t��ʾ
	std::tm startOfDay = *now;
	startOfDay.tm_hour = 21;
	startOfDay.tm_min = 0;
	startOfDay.tm_sec = 0;
	std::time_t startOfDayTime = std::mktime(&startOfDay);

	// ������Ӳ�
	double diffInSeconds = std::difftime(rawtime, startOfDayTime);
	return static_cast<int>(diffInSeconds / 60.0);
}

bool MainWindow::stringToMinutes(const std::string& str, int& minutes)
{
	try {
		minutes = stoi(str);
		return true; // ת���ɹ�
	}
	catch (const std::invalid_argument& e) {
		std::cerr << "Invalid argument: " << e.what() << std::endl;
		return false; // ת��ʧ�ܣ�������Ч
	}
	catch (const std::out_of_range& e) {
		std::cerr << "Out of range: " << e.what() << std::endl;
		return false; // ת��ʧ�ܣ���ֵ������Χ
	}
}

double MainWindow::exponentialMovingAverage(const std::vector<double>& prices, int period, int index, double multiplier)
{
	if (index < period - 1) {
		// Fallback to Simple Moving Average (SMA) for initial periods
		double sum = 0.0;
		for (int i = 0; i <= index; ++i) {
			sum += prices[i];
		}
		return sum / (index + 1);
	}
	// Use a previously calculated EMA (or SMA for the first one) as the basis
	// This example assumes you have some way to get the previous EMA values,
	// but for simplicity, we'll recalculate from the start each time (not efficient)
	double prevEMA = exponentialMovingAverage(prices, period, index - 1, multiplier);
	return ((prices[index] - prevEMA) * multiplier) + prevEMA;
	// Note: In a real-world application, you would maintain the EMA incrementally
	// to avoid recalculating it from scratch each time.
}

void MainWindow::calculateMACD(const std::vector<double>& closePrices, int shortPeriod, int longPeriod, int signalPeriod, std::vector<double>& DIF, std::vector<double>& DEA, std::vector<double>& MACDHistogram)
{
	int n = closePrices.size();
	DIF.resize(n, 0.0);
	DEA.resize(n, 0.0);
	MACDHistogram.resize(n, 0.0);

	double shortMultiplier = 2.0 / (shortPeriod + 1);
	double longMultiplier = 2.0 / (longPeriod + 1);
	double signalMultiplier = 2.0 / (signalPeriod + 1);

	for (int i = 0; i < n; ++i) {
		DIF[i] = exponentialMovingAverage(closePrices, shortPeriod, i, shortMultiplier) -
			exponentialMovingAverage(closePrices, longPeriod, i, longMultiplier);

		if (i >= signalPeriod - 1) {
			// Calculate DEA (Signal Line) as EMA of DIF
			DEA[i] = exponentialMovingAverage(DIF, signalPeriod, i, signalMultiplier);
			// Note: This recalculates the EMA of DIF from the start each time,
			// which is not efficient. In a real application, you would maintain
			// a rolling window of DIF values and update the EMA incrementally.

			// Calculate MACD Histogram
			MACDHistogram[i] = 2 * (DIF[i] - DEA[i]);
		}
	}

	// Note: The above code recalculates the EMA multiple times, which is inefficient.
	// For a more efficient implementation, you would use a deque or similar data
	// structure to maintain a rolling window of prices/DIF values and update the
	// EMA incrementally as new prices come in.

}

double MainWindow::processMACDlastMinLowWhenNegative(const std::vector<double>& lowT10, const std::vector<double>& MACDHistogram)
{
	size_t minLength = std::min(lowT10.size(), MACDHistogram.size());
	if (minLength < 30) {
		return std::numeric_limits<double>::quiet_NaN(); // ���ݲ��㣬������Чֵ
	}

	double lastMinLowWhenNegative = std::numeric_limits<double>::max();
	bool validIntervalFound = false;
	double minLowInValidInterval = std::numeric_limits<double>::max();
	bool lastWasNegative = MACDHistogram[minLength - 1] < 0;

	for (size_t i = minLength - 1; i >= 30; --i) {
		if (MACDHistogram[i] < 0 && !lastWasNegative) {
			// ��ʼһ���µĸ�MACD����
			validIntervalFound = true;
			minLowInValidInterval = lowT10[i];
			lastWasNegative = true; // ����״̬����ʾ��ǰ���ڸ�MACD����
		}
		else if (MACDHistogram[i] >= 0 && lastWasNegative) {
			// ������һ����MACD���䣬��������MACD���㣨���ߵ���������ĩβ��
			if (validIntervalFound) {
				// ���֮ǰ�Ѿ��ҵ�����Ч�ĸ�MACD���䣬����²����ظ��������СlowT10ֵ
				lastMinLowWhenNegative = minLowInValidInterval;

				// �����߼�������ֻ��Ҫ�����һ�θ����䣨������һ���Ǹ��ģ���
				// ������һ�������ģ�������Ҫ����������Ϊ������������Ҫ�ҵĸ����䡣
				// �������ǴӺ���ǰ����������ʹ����lastWasNegative������״̬��
				// ����һ������������һ����ֵ���˳�ѭ�������Ǿ�֪�������Ѿ����������һ����Ч�ĸ������ˡ�

				break; // ֹͣ��������Ϊ�����Ѿ��ҵ������һ����Ч�ĸ�MACD����
			}
			// ����״̬��Ѱ����һ����MACD���䣨��ʵ���ϣ��������ǴӺ���ǰ���������ﲻ���ٴν��������֧��
			validIntervalFound = false;
			lastWasNegative = false;
			// ע�⣺���ǲ���Ҫ����minLowInValidInterval����Ϊ��ֻӦ������Ч�ĸ�MACD�����ڸ��¡�
		}
		else if (lastWasNegative) {
			// �����ǰ��Ȼ���ڸ�MACD���䣬����¸��������СlowT10ֵ
			minLowInValidInterval = std::min(minLowInValidInterval, lowT10[i]);
		}
		// �����ǰ����MACD��֮ǰû����������Ч�ĸ�MACD���䣬������������ⲿ���߼��������else if��ʽ������
	}

	// ����Ƿ��ҵ�����Ч�ĸ�MACD���䡣ע�⣬���ﲻӦ��ʹ��std::numeric_limits<double>::lowest()���м�飬
	// ��ΪlastMinLowWhenNegative����ʼ��Ϊstd::numeric_limits<double>::max()�����������������ҵ���Ч����ʱ�����С��
	// ���ѭ������������Ȼ�����ֵ����ô˵��û���ҵ���Ч�ĸ�MACD���䡣
	if (lastMinLowWhenNegative == std::numeric_limits<double>::max()) {
		return std::numeric_limits<double>::quiet_NaN(); // ����һ����ʾ��Ч��ֵ
	}

	// ��������ܹ�ִ�е������ôlastMinLowWhenNegativeӦ���Ѿ�������Ϊ��Ч�ĸ�MACD�������СlowT10ֵ��
	return lastMinLowWhenNegative;
}



double MainWindow::processMACDlastMaxHighWhenPositive(const std::vector<double>& highT10, const std::vector<double>& MACDHistogram)
{
	size_t minLength = std::min(highT10.size(), MACDHistogram.size());
	if (minLength < 30) {
		return std::numeric_limits<double>::quiet_NaN(); // ���ݲ��㣬������Чֵ
	}

	double lastMaxHighWhenPositive = std::numeric_limits<double>::max();
	bool validIntervalFound = false;
	double maxHighInValidInterval = std::numeric_limits<double>::max();
	bool lastWasPositive = MACDHistogram[minLength - 1] > 0;

	for (size_t i = minLength - 1; i >= 30; --i) {
		if (MACDHistogram[i] > 0 && !lastWasPositive) {
			// ��ʼһ���µ���MACD����
			validIntervalFound = true;
			maxHighInValidInterval = highT10[i];
			lastWasPositive = true; // ����״̬����ʾ��ǰ������MACD����
		}
		else if (MACDHistogram[i] <= 0 && lastWasPositive) {
			// ������һ����MACD���䣬�����˸�MACD���㣨���ߵ���������ĩβ��
			if (validIntervalFound) {
				// ���֮ǰ�Ѿ��ҵ�����Ч����MACD���䣬����²����ظ���������highT10ֵ
				lastMaxHighWhenPositive = maxHighInValidInterval;

				// �����߼���������һ���Ǹ��ģ�����ֻ��Ҫ�����һ�������䣻
				// ������һ�������ģ�������Ҫ�������һ�������䣬��ǰһ�θ�����֮ǰ�������䡣
				// �������ǴӺ���ǰ������һ���ҵ���Ч�������䲢�Һ�����Ÿ����䣨���㣩��
				// ���Ǿ�Ӧ�ü���Ƿ���Ҫ�������һ�������䣨������һ�������ģ���
				// �����������Ѿ��Ӻ���ǰ��������lastWasPositive�Ѿ��������Ǽ�¼�����һ�ε�״̬��
				// �������ﲻ��Ҫ������߼����������һ�������䣨��Ϊ���Ѿ���lastWasPositive��״̬��ʽ�ش����ˣ���

				// Ȼ����������Ҫһ������ļ����ȷ�����ǲ����ڴ����������ж������򸺵������
				// ����������£�lastMaxHighWhenPositive���ܻ�û�б�����Ϊ��Ч��ֵ��
				// �����������Ѿ��Ӻ���ǰ����������ʹ����lastWasPositive������״̬��
				// ����һ������������һ����ֵ���˳�ѭ�������Ǿ�֪�������Ѿ����������һ����Ч���������ˡ�

				// ��ˣ������break���Ǳ���ģ���Ϊ������������һ��Ǳ�����������������ע�͡�
				// ������ض���ʵ���У���ʵ���ϻ��ڵ�һ��������MACDʱ�������Ӷ�����ѭ����
				break; // ֹͣ��������Ϊ�����Ѿ��ҵ������һ����Ч����MACD����
			}
			// ����״̬��Ѱ����һ����MACD���䣨��ʵ���ϣ��������ǴӺ���ǰ���������ﲻ���ٴν��������֧��
			validIntervalFound = false;
			lastWasPositive = false;
			// ע�⣺���ǲ���Ҫ����maxHighInValidInterval����Ϊ��ֻӦ������Ч����MACD�����ڸ��¡�
		}
		else if (lastWasPositive) {
			// �����ǰ��Ȼ������MACD���䣬����¸���������highT10ֵ
			maxHighInValidInterval = std::max(maxHighInValidInterval, highT10[i]);
		}
		// �����ǰ�Ǹ�MACD��֮ǰû����������Ч����MACD���䣬������������ⲿ���߼��������else if��ʽ������
	}

	// ���û���ҵ���Ч����MACD���䣨�������������ݲ��㡢�������ж��Ǹ������������������
	// ��lastMaxHighWhenPositive������Ϊ��ʼ��ֵ�����doubleֵ����������Ҫ����һ����ʾ��Ч��ֵ��
	if (lastMaxHighWhenPositive == std::numeric_limits<double>::lowest()) {
		return std::numeric_limits<double>::quiet_NaN(); // ����һ����ʾ��Ч��ֵ
	}

	// ��������ܹ�ִ�е���???����??lastMaxHighWhenPositive???����??????����Ϊ��Ч����MACD???������highT10ֵ��
	return lastMaxHighWhenPositive;
}

DataRecord MainWindow::parseLineForCurrentPrice(const string& line)
{
	DataRecord record;
	stringstream ss(line);
	string field;
	int fieldIndex = 0; // ���ڸ��ٵ�ǰ�ֶε�����

	// �����ŷָ��ֶβ�����
	while (getline(ss, field, '\t')) {
		switch (fieldIndex) {
		case 1: // ����ʱ���ǵڶ����ֶΣ�������0��ʼ������1�ǵڶ�����
			record.time = field;
			break;
		case 2: // �����ּ��ǵ������ֶ�
			record.currentPrice = stod(field); // ���ַ���ת��Ϊ double
			break;
			// �����Ҫ���������ֶΣ��������������Ӹ���� case
		default:
			// ���������ֶ�
			break;
		}
		fieldIndex++;
	}

	// ��ʵ��Ӧ���У�Ӧ�����Ӵ������߼����������Ƿ�ɹ�������ʱ��ͼ۸�
	// ����Ϊ�˼��ʡ���˴�����

	return record;
}

vector<DataRecord> MainWindow::readDataFromFileCurrentPrice(const string& filename)
{
	vector<DataRecord> records;
	ifstream file(filename);
	string line;

	if (!file.is_open()) {
		cerr << "Unable to open file: " << filename << endl;
		return records;
	}

	// ��ȡ��������һ�У������һ���ǲ���Ҫ�����ݣ�
	getline(file, line);

	// ��ȡʣ����в�����
	while (getline(file, line)) {
		records.push_back(parseLineForCurrentPrice(line));
	}

	// �ļ����� ifstream ��������ʱ�Զ��رգ��������ﲻ��Ҫ��ʽ���� file.close()
	// �����������֮���������� file ������Ӧ����ʽ�ر���

	return records;
}

int MainWindow::timeToMinutesSince1800(const std::string& timeStr)
{
	int hours, minutes, seconds;
	char colon1, colon2;
	std::istringstream ss(timeStr);
	ss >> hours >> colon1 >> minutes >> colon2 >> seconds;

	// �ж��Ƿ��ѹ���ҹ��������ʱ��Ӧ��Ϊǰһ�յ�ʱ��������
	bool isNextDay = hours < 18;
	int baseHours = isNextDay ? 30 + hours : hours - 18; // 30������00:00��18:00��Сʱ�������ڴ���ʱ��ת����

	return baseHours * 60 + minutes; // ������18:00��ķ�����
}

 bool MainWindow::customTimeCompare(const std::string& a, const std::string& b)
{
	return timeToMinutesSince1800(a) < timeToMinutesSince1800(b);
}

 bool MainWindow::compareOHLCVIntervals(const std::pair<std::string, std::tuple<double, double, double, double>>& a, const std::pair<std::string, std::tuple<double, double, double, double>>& b)
 {
	 // ���ַ���ת��Ϊ������
	 int minutesA = std::stoi(a.first);
	 int minutesB = std::stoi(b.first);

	 // ���ǿ����������������ת��Ϊ�ӵ��� 21:00 ��ʼ��ͳһ��ʾ
	 std::string timeA = minutesToTimeString(minutesA);
	 std::string timeB = minutesToTimeString(minutesB);

	 // �Ƚ�ʱ���ַ�����ʵ�����ǰ��շ���������
	 return timeA < timeB;
 }

 string MainWindow::minutesToTimeString(int minutes)
 {
	 int hours = (minutes / 60) % 24; // Сʱ�����ǿ��죩
	 int mins = minutes % 60; // ����
	 char buffer[10];
	 if (hours == 0) {
		 // ���⴦�� 21:00-23:59 �������ֱ�ӷ��ط��������� "2100", "2103", ...��
		 sprintf(buffer, "%02d%02d", 21, mins);
	 }
	 else if (hours < 3) {
		 // ���� 00:00-01:59 �������ת��Ϊ "���շ�����"���� "0000", "0003", ...��
		 sprintf(buffer, "%02d%02d", hours * 60 + 21 * 60, mins); // ע��������� 21*60 ����ʾ����
	 }
	 else {
		 // ��������������ϲ�Ӧ�ó��֣���Ϊֻ���Ǵ� 21:00 ��ʼ�� 3 �������䣩
		 sprintf(buffer, "ERROR");
	 }
	 return std::string(buffer);
 }

 bool MainWindow::compareIntervals(const std::pair<std::string, std::tuple<double, double, double, double>>& a, const std::pair<std::string, std::tuple<double, double, double, double>>& b)
 {
	 // ���ַ���ת��Ϊ������
	 int minutesA = std::stoi(a.first);
	 int minutesB = std::stoi(b.first);

	 // ���ǿ����������������ת��Ϊ�ӵ��� 21:00 ��ʼ��ͳһ��ʾ
	 std::string timeA = minutesToTimeString(minutesA);
	 std::string timeB = minutesToTimeString(minutesB);

	 // �Ƚ�ʱ���ַ�����ʵ�����ǰ��շ���������
	 return timeA < timeB;
 }


void MainWindow::on_pushButton_PlotKline_2_clicked()
{
	struct DataPoint {
		qint64 timestamp;
		double open;
		double high;
		double low;
		double close;
	};

	QVector<DataPoint> dataPoints;
	int numDataPoints = 30;

	// ģ��K������
	QDateTime dateTime = QDateTime::currentDateTime();
	for (int i = 0; i < numDataPoints; ++i) {
		double open = qrand() % 100 + 100;
		double high = open + qrand() % 10;
		double low = open - qrand() % 10;
		double close = open + qrand() % 20 - 10;
		dataPoints.append({ dateTime.toMSecsSinceEpoch(), open, high, low, close });

		dateTime = dateTime.addDays(1);
	}

	// �����ݵ㱣�浽��Ա�����У��Ա� paintEvent ���Է�������
//	dataPoints = localDataPoints;

	// �����ػ�
	update();



}

//
void MainWindow::on_pushButton_5_clicked()
{
	this->close();
}


void MainWindow::ReceiveWKFastRtn(QString WKWTTick)
{
	QStringList strlist = WKWTTick.split(",");
	if (strlist.size() < 9) {
		return;
	}
	// OnRspQryOrder Ŀǰͨ�� sendDataWKFastRtn �ش������︴�� ReceiveWT ���� tableWT_2
	ReceiveWT(strlist.mid(0, 9).join(","));
}


void MainWindow::ReceivehyWK(QString HyTick)
{
	QString Receivehy = HyTick;
	QStringList ReceivehyList = Receivehy.split(",");
	QString PriceTick = ReceivehyList.at(3);

}

void MainWindow::on_pushButton_32_clicked()
{


	QDateTime current_date_time = QDateTime::currentDateTime();
	//  QString current_date = current_date_time.toString("yyyy.MM.dd hh:mm:ss");
	const QString currentDate = current_date_time.toString("yyyy-MM-dd");
	ui->lineEdit_Date->setText(currentDate);
	QString TimeStr = current_date_time.toString("hhmmss");

	//int TimeNum = TimeStr.toInt();
	TimeNum = TimeStr.toInt();
	TimeBar = (TimeNum > 85958 && TimeNum < 101501 || TimeNum > 102958 && TimeNum < 113001 || TimeNum > 132958 && TimeNum < 150001 || TimeNum > 205958 && TimeNum <= 235959 || TimeNum >= 000000 && TimeNum < 50000);
	ui->lineEdit_Time->setText(QString::asprintf("%d", TimeNum));
	ui->lineEdit_Time_2->setText(QString::asprintf("%d", TimeBar));
	if (TimeBar == 1)
	{
		ui->lineEdit_Time_2->setText("Trading Time");

	}
	if (TimeBar == 0)

	{
		ui->lineEdit_Time_2->setText("Not in Trading Time");

	}

	// �����¼���ƣ� ��8��55�ֺ�����20��55�ֱַ���һ�� ��¼ 

	TimeBar2 = (TimeNum == 85500 || TimeNum == 102500 || TimeNum == 125500 || TimeNum == 205500 || TimeNum == 210500 || TimeNum == 110500);


	if (TimeBar2 == 1)
	{
		ui->lineEdit_Time_2->setText("click");

		ui->pushButton_4->click();
	}

	TimeBar2 = (TimeNum == 85600 || TimeNum == 102600 || TimeNum == 125600 || TimeNum == 205600);


	if (TimeBar2 == 1)
	{
		ui->lineEdit_Time_2->setText("click");

		//ui->pushButton_4->click();
		//ui->pushButton_7->click();  // ��Ҫ��ί�в�ѯ���һ�£� ��ֹ���������ˣ�pushButton_7 �� UI �в����ڣ�

	}



}

// ����״̬���º���
void MainWindow::updateNetworkStatus(bool connected)
{
	if (connected)
	{
		QString ShowStr = "";
		ShowStr = QString::fromLocal8Bit("��������");
		ui->lineEdit_28->setText(ShowStr);
		TradeLogger::instance().logSystem("Network status changed: connected.");
		if (m_wasDisconnected) {
			notifyMonitorAlert(QString::fromLocal8Bit("�����ɹ�"), QString::fromLocal8Bit("�������������ɹ�"), false);
			m_wasDisconnected = false;
		}
		else {
			notifyMonitorAlert(QString::fromLocal8Bit("���ӳɹ�"), QString::fromLocal8Bit("�����������ӳɹ�"), false);
		}
	}
	else
	{
		QString ShowStr = "";
		ShowStr = QString::fromLocal8Bit("����");
		ui->lineEdit_28->setText(ShowStr);
		TradeLogger::instance().logError("Network status changed: disconnected.");
		m_wasDisconnected = true;
		notifyMonitorAlert(QString::fromLocal8Bit("�Ͽ�����"), QString::fromLocal8Bit("��������Ͽ�"), true);
	}
}

void MainWindow::ReceiveOrderInsertRsp(QString msg)
{
	// ���︴�� lineEdit_29������չʾ��̨�ԡ��µ�/�������롱�ĳɹ�/ʧ�ܻر���
	// ����ϣ��������һ��UI��������ر��������ǿ��Ժ������� mainwindow.ui ����չ�ؼ���
	ui->lineEdit_29->setText(msg);
}

// ���Զ�����ť - �л���ʾ����״̬
void MainWindow::on_pushButton_TestNetwork_clicked()
{
	static bool isNetworkNormal = true;
	isNetworkNormal = !isNetworkNormal;

	if (isNetworkNormal)
	{
		QString ShowStr = "";
		ShowStr = QString::fromLocal8Bit("��������");
		ui->lineEdit_28->setText(ShowStr);
		TradeLogger::instance().logMonitor("Manual network test: set normal.");
	}
	else
	{
		QString ShowStr = "";
		ShowStr = QString::fromLocal8Bit("����");
		ui->lineEdit_28->setText(ShowStr);
		TradeLogger::instance().logMonitor("Manual network test: set disconnected.");
	}
}

// temp1-temp5 ��ť����¼���������
void MainWindow::on_pushButton_temp1_clicked()
{
	refreshMonitorCountersUi();
	const int threshold = getOrderAlertThreshold();
	const QString summary = QString::fromLocal8Bit("����ͳ�ƣ���ǰ=%1����ֵ=%2")
		.arg(m_orderCount).arg(threshold);
	ui->lineEdit_29->setText(summary);
	TradeLogger::instance().logMonitor("Manual check order stats: " + summary);
}

void MainWindow::on_pushButton_temp2_clicked()
{
	refreshMonitorCountersUi();
	const int threshold = getCancelAlertThreshold();
	const QString summary = QString::fromLocal8Bit("����ͳ�ƣ���ǰ=%1����ֵ=%2")
		.arg(m_cancelCount).arg(threshold);
	ui->lineEdit_29->setText(summary);
	TradeLogger::instance().logMonitor("Manual check cancel stats: " + summary);
}

void MainWindow::on_pushButton_temp3_clicked()
{
	// ֻ�����족�ʽ��㳡��������ܵ�ԭ���ɹ�̨���أ������������أ���
	ui->LotsNum->setText("999999");
	ui->lineEdit_29->setText(QString::fromLocal8Bit("�����ã��ʽ��㳡��������µ�"));
	TradeLogger::instance().logMonitor("Temp3 set: insufficient funds scenario (lots=999999).");
}

void MainWindow::on_pushButton_temp4_clicked()
{
	// ֻ�����족�ֲֲ��㳡����ѡ��ƽ�ַ��򲢰������Ŵ��ɹ�̨���ط��ء�
	// ע�⣺index �ĺ����� on_pushButton_3_clicked() �ﶨ�壬1 ��Ӧ "pd"����ͨ��ͷƽ�֣���
	ui->comboBoxxd->setCurrentIndex(1);
	ui->LotsNum->setText("999999");
	ui->lineEdit_29->setText(QString::fromLocal8Bit("�����ã��ֲֲ��㳡��������µ�"));
	TradeLogger::instance().logMonitor("Temp4 set: insufficient position scenario (offset pd, lots=999999).");
}

void MainWindow::on_pushButton_temp5_clicked()
{
	// �г�״̬����ͨ��ȡ���ڡ��Ƿ��ڿɽ���ʱ��/��Լ�Ƿ�ɽ��ס���
	// �����������أ����ڷǽ���ʱ�����µ����ù�̨���ش���
	ui->lineEdit_29->setText(QString::fromLocal8Bit("���ڷǽ���ʱ�����µ��������г�״̬�����ɹ�̨���أ�"));
	TradeLogger::instance().logMonitor("Temp5 hint: market status error should be caused by trading time.");
}

void MainWindow::on_pushButton_temp6_clicked()
{
	QMessageBox::information(this, QString::fromLocal8Bit("��ʾ"), QString::fromLocal8Bit("�ܾ�����"));
}

void MainWindow::on_pushButton_temp7_clicked()
{
	QMessageBox::information(this, QString::fromLocal8Bit("��ʾ"), QString::fromLocal8Bit("��ͣ����"));
}

void MainWindow::on_pushButton_testEmail_clicked()
{
	TradeLogger::instance().logMonitor("UI test-email button clicked.");
	const QString title = QString::fromLocal8Bit("CTP �����ʼ�");
	const QString body = QString::fromLocal8Bit("[%1] ��Ϊ�ֶ����ԣ���ȷ���ռ��䡣")
		.arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")));
	trySendEmailAlert(title, body);
	QMessageBox::information(this, QString::fromLocal8Bit("��ʾ"),
		QString::fromLocal8Bit("�ѳ��Է��Ͳ����ʼ�����鿴��־���ռ��䡣��δ���û��������������¼������������"));
}




