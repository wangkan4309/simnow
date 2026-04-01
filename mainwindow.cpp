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
// 画k线补充的头文件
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
#include <unordered_map> // 引入 unordered_map 做MACD时间排序时候
#include <limits>
#include <cmath>


// 禁用 Visual Studio 的安全警告 C4996
#define _CRT_SECURE_NO_WARNINGS


//定义全局变量部分

int TimeNum;
//定义全局时间
bool TimeBar; //控制交易时间
bool TimeBar2; // 控制到了约定时间点击登录


// 行情启动指针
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
	// 本地联调默认值：未配置环境变量时，回退到固定邮箱参数
	if (from.isEmpty()) {
		from = QStringLiteral("wangkan4309@163.com");
	}
	if (pass.isEmpty()) {
		pass = QStringLiteral("EKibKM3nvZTH9Aui");
	}
	if (to.isEmpty()) {
		to = QStringLiteral("690773540@qq.com");
	}
	if (smtp.isEmpty()) {
		smtp = QStringLiteral("smtp.163.com");
	}
	bool portOk = false;
	const int port = QString::fromLocal8Bit(qgetenv("CTP_ALERT_MAIL_PORT")).toInt(&portOk);
	const int smtpPort = (portOk && port > 0) ? port : 465;
	TradeLogger::instance().logMonitor(QStringLiteral("Email send start: host=%1 port=%2 from=%3 to=%4")
		.arg(smtp, QString::number(smtpPort), from, to));
	// QSslSocket SMTP_SSL（默认 465），与 Python smtplib.SMTP_SSL + login + sendmail 等效；后台线程发送以免阻塞界面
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
	
		//........行情表.............//
	ui->tableHQ_2->setColumnCount(9);


	QStringList headerHQ;
	headerHQ.append(QString::fromLocal8Bit("合约代码"));
	headerHQ.append(QString::fromLocal8Bit("更新时间"));
	headerHQ.append(QString::fromLocal8Bit("最新价"));
	headerHQ.append(QString::fromLocal8Bit("买一价"));
	headerHQ.append(QString::fromLocal8Bit("买一量"));
	headerHQ.append(QString::fromLocal8Bit("卖一价"));
	headerHQ.append(QString::fromLocal8Bit("卖一量"));
	headerHQ.append(QString::fromLocal8Bit("涨幅"));
	headerHQ.append(QString::fromLocal8Bit("成交量"));
	// headerHQ.append(QString::fromLocal8Bit("涨停价"));
	 //headerHQ.append(QString::fromLocal8Bit("跌停价"));

	ui->tableHQ_2->setHorizontalHeaderLabels(headerHQ);
	ui->tableHQ_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableHQ_2->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableHQ_2->setEditTriggers(QAbstractItemView::NoEditTriggers);


	// 波动率表

	QStringList headerVol;
	headerVol.append(QString::fromLocal8Bit("T-3日"));
	headerVol.append(QString::fromLocal8Bit("T-2日"));
	headerVol.append(QString::fromLocal8Bit("T-1日"));
	headerVol.append(QString::fromLocal8Bit("T日"));
	headerVol.append(QString::fromLocal8Bit("前三日波动率"));
	headerVol.append(QString::fromLocal8Bit("波动率比率"));
	headerVol.append(QString::fromLocal8Bit("波动率值"));



	//........委托表.............//
	ui->tableWT_2->setColumnCount(9);

	QStringList headerWT_2;
	headerWT_2.append(QString::fromLocal8Bit("委托时间"));
	headerWT_2.append(QString::fromLocal8Bit("合约代码"));
	headerWT_2.append(QString::fromLocal8Bit("买卖"));
	headerWT_2.append(QString::fromLocal8Bit("开平"));
	headerWT_2.append(QString::fromLocal8Bit("数量"));
	headerWT_2.append(QString::fromLocal8Bit("价格"));
	headerWT_2.append(QString::fromLocal8Bit("状态"));
	headerWT_2.append(QString::fromLocal8Bit("委托号"));
	headerWT_2.append(QString::fromLocal8Bit("交易所"));

	ui->tableWT_2->setHorizontalHeaderLabels(headerWT_2);
	ui->tableWT_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableWT_2->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableWT_2->setEditTriggers(QAbstractItemView::NoEditTriggers);
	
	//........成交表.............//
	ui->tableCJ_2->setColumnCount(8);


	QStringList headerCJ;
	headerCJ.append(QString::fromLocal8Bit("成交时间"));
	headerCJ.append(QString::fromLocal8Bit("合约代码"));
	headerCJ.append(QString::fromLocal8Bit("买卖"));
	headerCJ.append(QString::fromLocal8Bit("开平"));
	headerCJ.append(QString::fromLocal8Bit("数量"));
	headerCJ.append(QString::fromLocal8Bit("价格"));
	headerCJ.append(QString::fromLocal8Bit("委托号"));
	headerCJ.append(QString::fromLocal8Bit("交易所"));


	ui->tableCJ_2->setHorizontalHeaderLabels(headerCJ);
	ui->tableCJ_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableCJ_2->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableCJ_2->setEditTriggers(QAbstractItemView::NoEditTriggers);

	//........持仓表.............//
	ui->tableCC_2->setColumnCount(4);


	QStringList headerCC;

	headerCC.append(QString::fromLocal8Bit("合约代码"));
	headerCC.append(QString::fromLocal8Bit("持仓类型"));
	headerCC.append(QString::fromLocal8Bit("持仓数量"));
	headerCC.append(QString::fromLocal8Bit("持仓成本"));

	ui->tableCC_2->setHorizontalHeaderLabels(headerCC);
	ui->tableCC_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableCC_2->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableCC_2->setEditTriggers(QAbstractItemView::NoEditTriggers);


	//........资金表.............//
	ui->tableZJ_2->setColumnCount(5);

	QStringList headerZJ;
	headerZJ.append(QString::fromLocal8Bit("账号"));
	headerZJ.append(QString::fromLocal8Bit("总权益"));
	headerZJ.append(QString::fromLocal8Bit("占用保证金"));
	headerZJ.append(QString::fromLocal8Bit("可用资金"));
	headerZJ.append(QString::fromLocal8Bit("风险度"));

	ui->tableZJ_2->setHorizontalHeaderLabels(headerZJ);
	ui->tableZJ_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableZJ_2->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableZJ_2->setEditTriggers(QAbstractItemView::NoEditTriggers);

	//........合约表.............//
	ui->tableHY->setColumnCount(4);

	QStringList headerHY;
	headerHY.append(QString::fromLocal8Bit("合约代码"));
	headerHY.append(QString::fromLocal8Bit("合约名称"));
	headerHY.append(QString::fromLocal8Bit("合约乘数"));
	headerHY.append(QString::fromLocal8Bit("合约点数"));

	ui->tableHY->setHorizontalHeaderLabels(headerHY);
	ui->tableHY->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	ui->tableHY->setSelectionBehavior(QAbstractItemView::SelectRows);
	ui->tableHY->setEditTriggers(QAbstractItemView::NoEditTriggers);




	QStringList headerHC;
	headerHC.append(QString::fromLocal8Bit("发单时间"));
	headerHC.append(QString::fromLocal8Bit("显示信息"));
	headerHC.append(QString::fromLocal8Bit("发单现价"));
	headerHC.append(QString::fromLocal8Bit("发单代码"));
	headerHC.append(QString::fromLocal8Bit("发单信号"));
	headerHC.append(QString::fromLocal8Bit("发单手数"));
	headerHC.append(QString::fromLocal8Bit("发单委托价"));


	////////////////////////


	QStringList headerWT_3;

	headerWT_3.append(QString::fromLocal8Bit("委托时间"));
	headerWT_3.append(QString::fromLocal8Bit("合约代码"));
	headerWT_3.append(QString::fromLocal8Bit("买卖"));
	headerWT_3.append(QString::fromLocal8Bit("开平"));
	headerWT_3.append(QString::fromLocal8Bit("数量"));
	headerWT_3.append(QString::fromLocal8Bit("价格"));
	headerWT_3.append(QString::fromLocal8Bit("状态"));
	headerWT_3.append(QString::fromLocal8Bit("委托号"));
	headerWT_3.append(QString::fromLocal8Bit("交易所"));
	headerWT_3.append(QString::fromLocal8Bit("剩余数量"));


	/////////////////////////////////////////////////////////////////////
	 //........委托表4 -监控撤单再发单.............//

	QStringList headerWT_4;
	headerWT_4.append(QString::fromLocal8Bit("委托代码"));
	headerWT_4.append(QString::fromLocal8Bit("委托方向"));
	headerWT_4.append(QString::fromLocal8Bit("下单手数"));
	headerWT_4.append(QString::fromLocal8Bit("原下单价格"));
	headerWT_4.append(QString::fromLocal8Bit("最小单位"));
	headerWT_4.append(QString::fromLocal8Bit("新下单价格"));




	////////////////////////
	g_pMdUserApi = CThostFtdcMdApi::CreateFtdcMdApi();						// 创建行情实例
	MdSpi* pMdUserSpi = new MdSpi();								// 创建行情回调实例
	g_pMdUserApi->RegisterSpi(pMdUserSpi);
	// 注册事件类
	//g_pMdUserApi->RegisterFront((char*)"tcp://220.248.84.86:21213");	
//	g_pMdUserApi->RegisterFront((char*)"tcp://223.166.183.94:21313");  //兴业期货联通
 //   g_pMdUserApi->RegisterFront((char*)"tcp://114.94.59.94:21313");  //兴业期货电信
//	g_pMdUserApi->RegisterFront((char*)"tcp://114.94.59.94:21413");  //兴业期货生产
	//g_pMdUserApi->RegisterFront((char*)"tcp://223.166.183.94:21405");
	//g_pMdUserApi->RegisterFront((char*)"tcp://114.94.59.94:21413");  //兴业期货电信生产

	//g_pMdUserApi->RegisterFront((char*)"tcp://101.230.79.235:33213"); //宏远期货测试

	g_pMdUserApi->RegisterFront((char*)"tcp://182.254.243.31:30011"); //simnow白天
	//g_pMdUserApi->RegisterFront((char*)"tcp://182.254.243.31:30012"); //simnow晚上
	//g_pMdUserApi->RegisterFront((char*)"tcp://182.254.243.31:40011"); //simnow全天
	//g_pMdUserApi->RegisterFront((char*)"tcp://114.80.104.122:51213");
	g_pMdUserApi->Init();													// 连接运行
  //g_pMdUserApi->Join();
	pUserApi = CThostFtdcTraderApi::CreateFtdcTraderApi();
	ptdUserSpi = new  CTraderSpi();
	pUserApi->RegisterSpi(ptdUserSpi);
	//pUserApi->RegisterFront((char*)"tcp://220.248.84.86:21305");//正常交易时段
//	pUserApi->RegisterFront((char*)"tcp://114.94.59.94:21305");
	 pUserApi->RegisterFront((char*)"tcp://182.254.243.31:30001"); //simnow白天
	// pUserApi->RegisterFront((char*)"tcp://182.254.243.31:30002"); //simnow晚上
	//pUserApi->RegisterFront((char*)"tcp://182.254.243.31:40001");//simnow全天
	//pUserApi->RegisterFront((char*)"tcp://101.230.79.235:33205"); //宏远期货测试
	//pUserApi->RegisterFront((char*)"tcp://175.200.217.40:41207"); //飞泰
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
	
	// 初始化网络状态显示
	QString ShowStr = "";
	ShowStr = QString::fromLocal8Bit("网络正常");
	ui->lineEdit_28->setText(ShowStr);


	//定义波动率部分

	   ///////////////////////WT3右键菜单

	connect(ui->pushButton_T1, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_T1_clicked()));





	// 连接网络状态信号
	connect((const QObject*)ptdUserSpi, SIGNAL(networkStatusChanged(bool)), this, SLOT(updateNetworkStatus(bool)));
	
	// 测试断网按钮
	connect(ui->pushButton_TestNetwork, SIGNAL(clicked()), this, SLOT(on_pushButton_TestNetwork_clicked()));

	connect(ui->pushButton_logout, SIGNAL(clicked()), this, SLOT(on_pushButton_logout_clicked()));

	// 为 tableWT_2 启用右键菜单（撤单）
	ui->tableWT_2->setContextMenuPolicy(Qt::CustomContextMenu);
	connect(ui->tableWT_2, SIGNAL(customContextMenuRequested(const QPoint&)), this, SLOT(OnWTmenu(const QPoint&)));
	connect(ui->actioncd, SIGNAL(triggered()), this, SLOT(ct()));



	
	//点击导入前几日K线
	// 在Btn登录里面导入



	///////////////////////右键菜单
	Sleep(1000);
	QTimer* timerT = new QTimer;
	connect(timerT, &QTimer::timeout, this, [&]() {
		ui->pushButton_32->click();

		});
	timerT->start(50);
	QTimer* timer = new QTimer;
	connect(timer, &QTimer::timeout, this, [&]() {
		//n毫秒调用一次，想干啥都行, 但只能交易时间
		if (TimeBar == 1)
		{
			// ui->pushButton->click();
		}

		});
	timer->start(100);

    // 检查 SSL 状态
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
        QString msg = QString::fromLocal8Bit("SSL 未启用 - 邮件发送功能将不可用。请安装 OpenSSL 库 (libssl-1_1-x64.dll 和 libcrypto-1_1-x64.dll) 到程序目录。");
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
	QString buysell = strlist.at(2);  // 0 买入 1卖出
	QString openclose = strlist.at(3); // 0开仓 1平仓 3 平昨 4 平今
	int buysellI = buysell.toInt();
	int opencloseI = openclose.toInt();
	QString CJPriceQ = strlist.at(5); // 这里可要小心啊 
	QString dmT = strlist.at(1);
	int lotsT = strlist.at(4).toDouble();
	double CJPrice = CJPriceQ.toDouble();

	  //显示成交表
	if (strlist.at(2) == "0") {
		buysell = QString::fromLocal8Bit("买入");
	}
	else {
		buysell = QString::fromLocal8Bit("卖出");
	}

	if (strlist.at(3) == "0") {
		openclose = QString::fromLocal8Bit("开仓");
	}
	else if (strlist.at(3) == "4") {
		openclose = QString::fromLocal8Bit("平昨");
	}
	else {
		openclose = QString::fromLocal8Bit("平今");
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
		buysell = QString::fromLocal8Bit("买入");
	}
	else {
		buysell = QString::fromLocal8Bit("卖出");
	}
	if (strlist.at(3) == "0") {
		openclose = QString::fromLocal8Bit("开仓");
	}
	else if (strlist.at(3) == "4") {
		openclose = QString::fromLocal8Bit("平昨");
	}
	else {
		openclose = QString::fromLocal8Bit("平今");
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
	// 相关UI与计数逻辑已移除，保留空槽防止连接残留导致编译问题。
}
void MainWindow::on_pushButton_7_clicked()
{
	CThostFtdcQryOrderField req = { 0 };
	memset(&req, 0, sizeof(req));
	strcpy(req.BrokerID, "9999");
	strcpy(req.InvestorID, "094287");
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
		lx = QString::fromLocal8Bit("买");
	}
	else if (strlist.at(1) == "3") {
		lx = QString::fromLocal8Bit("卖");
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
	date.tm_year = year - 1900; // tm_year 是从 1900 年开始的年数
	date.tm_mon = month - 1;    // tm_mon 是从 0 开始的月份
	date.tm_mday = day;
	std::mktime(&date); // 规范化日期结构

	// 检查是否是周末
	bool isWeekend = (date.tm_wday == 6) || (date.tm_wday == 0);

	// 检查是否在假期列表中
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
		// 去除行尾的换行符（如果需要的话，也可以去除前导和尾随空格）
		line.erase(std::remove(line.begin(), line.end(), '\n'), line.end());
		// 直接添加到假期集合中（假设每行都是一个有效的假期日期）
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
	firstDayOfYear.tm_mon = 0; // 一月
	firstDayOfYear.tm_mday = 1;
	std::mktime(&firstDayOfYear); // 初始化日期结构

	std::tm currentDate = firstDayOfYear;
	while (currentDate.tm_year == year - 1900) {
		if (!isNonTradingDay(currentDate.tm_year + 1900, currentDate.tm_mon + 1, currentDate.tm_mday, holidays)) {
			// 格式化日期为 YYYYMMDD 并添加到结果向量中
			std::ostringstream oss;
			oss << std::put_time(&currentDate, "%Y%m%d");
			tradingDays.push_back(oss.str());
		}
		// 前进到下一天
		currentDate.tm_mday++;
		std::mktime(&currentDate); // 重新规范化日期结构以处理月份和年份的变更
	}

	return tradingDays;
}
void MainWindow::on_pushButton_4_clicked()
{
	CThostFtdcReqUserLoginField req;
	memset(&req, 0, sizeof(req));

	strcpy(req.BrokerID, "9999");
	strcpy(req.UserID, "094287");
	strcpy(req.Password, "430103wangkan~");
	int iResult = pUserApi->ReqUserLogin(&req, ++iRequestID);
	if (iResult == -1)
	{
		ui->lineEdit_22->setText(QString::fromLocal8Bit("账户没有登录"));
		TradeLogger::instance().logError("UI login button pressed, ReqUserLogin failed to send.");
	}
	if (iResult == 0)
	{
		ui->lineEdit_22->setText(QString::fromLocal8Bit("账户登录成功"));
		TradeLogger::instance().logSystem("UI login button pressed, ReqUserLogin sent.");
	}
	
}

void MainWindow::on_pushButton_logout_clicked()
{
	if (pUserApi == nullptr)
	{
		ui->lineEdit_22->setText(QString::fromLocal8Bit("账户登出失败"));
		TradeLogger::instance().logError("Logout failed: trader api is null.");
		return;
	}

	CThostFtdcUserLogoutField req;
	memset(&req, 0, sizeof(req));
	strcpy(req.BrokerID, "9999");
	strcpy(req.UserID, "094287");

	int iResult = pUserApi->ReqUserLogout(&req, ++iRequestID);
	if (iResult == 0)
	{
		ui->lineEdit_22->setText(QString::fromLocal8Bit("账户登出"));
		TradeLogger::instance().logSystem("ReqUserLogout sent.");
	}
	else
	{
		ui->lineEdit_22->setText(QString::fromLocal8Bit("账户登出失败"));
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
		notifyMonitorAlert(QString::fromLocal8Bit("报单笔数超过阈值"),
			QString::fromLocal8Bit("报单笔数=%1，阈值=%2").arg(m_orderCount).arg(threshold),
			false);
	}

}

void MainWindow::on_pushButton_29_clicked()
{
	if (ptdUserSpi == nullptr) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("未连接"));
		TradeLogger::instance().logError("Cancel order failed: trader spi is null.");
		return;
	}
	const int rowCount = ui->tableWT_2->rowCount();
	if (rowCount <= 0) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("无委托"));
		TradeLogger::instance().logMonitor("Cancel order skipped: no order rows.");
		return;
	}
	int targetRow = ui->tableWT_2->currentRow();
	if (targetRow < 0 || targetRow >= rowCount) {
		targetRow = rowCount - 1; // 默认撤最后一条委托
	}
	QTableWidgetItem* statusItem = ui->tableWT_2->item(targetRow, 6);
	QTableWidgetItem* orderSysItem = ui->tableWT_2->item(targetRow, 7);
	QTableWidgetItem* exchangeItem = ui->tableWT_2->item(targetRow, 8);
	if (statusItem == nullptr || orderSysItem == nullptr || exchangeItem == nullptr) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("委托数据缺失"));
		TradeLogger::instance().logError("Cancel order failed: selected row data missing.");
		return;
	}
	const QString status = statusItem->text().trimmed();
	if (status == QString::fromLocal8Bit("已撤单")) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("已撤"));
		TradeLogger::instance().logMonitor("Cancel order skipped: order already canceled.");
		return;
	}
	if (status == QString::fromLocal8Bit("全部成交")) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("已成"));
		TradeLogger::instance().logMonitor("Cancel order skipped: order already fully traded.");
		return;
	}
	// CTP 的 OrderSysID 可能包含前导空格，不能 trim，否则会导致“找不到对应报单”。
	const QString orderSysID = orderSysItem->text();
	const QString exchangeID = exchangeItem->text().trimmed();
	if (orderSysID.trimmed().isEmpty() || exchangeID.isEmpty()) {
		ui->lineEdit_29->setText(QString::fromLocal8Bit("委托号为空"));
		TradeLogger::instance().logError("Cancel order failed: orderSysId or exchange empty.");
		return;
	}
	ptdUserSpi->ReqOrderAction("9999", orderSysID, exchangeID);
	ui->lineEdit_29->setText(QString::fromLocal8Bit("已发撤单"));
	TradeLogger::instance().logTrade(QString("UI send cancel, orderSysId=%1, exchange=%2").arg(orderSysID).arg(exchangeID));
	++m_cancelCount;
	refreshMonitorCountersUi();
	const int threshold = getCancelAlertThreshold();
	if (m_cancelCount > threshold) {
		notifyMonitorAlert(QString::fromLocal8Bit("撤单笔数超过阈值"),
			QString::fromLocal8Bit("撤单笔数=%1，阈值=%2").arg(m_cancelCount).arg(threshold),
			false);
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
	double open_price = 0, high_price = 0, low_price = DBL_MAX, close_price = 0; // 初始化价格变量

	for (const auto& record : records) {
		string minute = minuteKey(record.time);

		if (minute != previous_minute) {
			// 如果分钟改变了，保存前一个分钟的数据（如果有的话）
			if (!previous_minute.empty()) {
				ohlcv_data[previous_minute] = make_tuple(open_price, high_price, low_price, close_price);
			}
			// 初始化新分钟的数据
			open_price = record.currentPrice;
			high_price = record.currentPrice;
			low_price = record.currentPrice;
			close_price = record.currentPrice;
			previous_minute = minute;
		}
		else {
			// 更新当前分钟的数据
			high_price = max(high_price, record.currentPrice);
			low_price = min(low_price, record.currentPrice);
			close_price = record.currentPrice;
		}
	}

	// 保存最后一个分钟的数据
	if (!previous_minute.empty()) {
		ohlcv_data[previous_minute] = make_tuple(open_price, high_price, low_price, close_price);
	}

	return ohlcv_data;
}

tuple<double, double> MainWindow::calculateOHLC(const string& filename)
{
	// 用于存储总体OHLC数据的变量
	double overall_open_price = 0.0;
	double overall_high_price = numeric_limits<double>::lowest();
	double overall_low_price = numeric_limits<double>::max();
	double overall_close_price = 0.0;
	bool first_valid_line = true; // 标记是否为文件的第一行有效数据（用于设置开盘价）

	// 创建输入文件流对象
	std::ifstream inputFile(filename);

	// 检查文件是否成功打开
	if (!inputFile.is_open()) {
		std::cerr << "无法打开文件: " << filename << std::endl;
		// 这里我们可以选择抛出异常或返回特定的错误值
		// 为了简化，这里仅返回最低和最高的可能double值作为错误标志
		return make_tuple(numeric_limits<double>::lowest(), numeric_limits<double>::max());
	}

	// 读取并丢弃第一行（假设它是无效数据）
	string firstInvalidLine;
	getline(inputFile, firstInvalidLine);

	// 读取文件内容并解析
	std::string line;
	while (std::getline(inputFile, line)) {
		// 使用字符串流解析每一行
		std::stringstream ss(line);
		std::string instrumentID, time, lastPrice, bid1Price, bid1Vol, ask1Price, ask1Vol;

		// 读取字段（注意：这里假设字段之间是由空格分隔的）
		if (ss >> instrumentID >> time >> lastPrice >> bid1Price >> bid1Vol >> ask1Price >> ask1Vol) {
			// 将lastPrice转换为double类型
			double currentPrice = stod(lastPrice);

			// 如果是文件的第一行有效数据，设置开盘价
			if (first_valid_line) {
				overall_open_price = currentPrice;
				overall_high_price = currentPrice;
				overall_low_price = currentPrice;
				first_valid_line = false;
			}
			else {
				// 更新最高价和最低价
				overall_high_price = max(overall_high_price, currentPrice);
				overall_low_price = min(overall_low_price, currentPrice);
			}

			// 更新收盘价（在循环的最后一次迭代中，它将是文件的最后一笔交易价格）
			overall_close_price = currentPrice;
		}
		else {
			std::cerr << "解析错误: 无法从行中读取所有字段" << std::endl;
		}
	}

	// 关闭文件
	inputFile.close();

	// 返回最高价和最低价
	return make_tuple(overall_high_price, overall_low_price);
}

tuple<double, double> MainWindow::calculateOHLCDOC(const string& filename)
{
	// 用于存储总体OHLC数据的变量
	double overall_open_price = 0.0;
	double overall_high_price = numeric_limits<double>::lowest();
	double overall_low_price = numeric_limits<double>::max();
	double overall_close_price = 0.0;
	bool first_valid_line = true; // 标记是否为文件的第一行有效数据（用于设置开盘价）

	// 创建输入文件流对象
	std::ifstream inputFile(filename);

	// 检查文件是否成功打开
	if (!inputFile.is_open()) {
		std::cerr << "无法打开文件: " << filename << std::endl;
		// 这里我们可以选择抛出异常或返回特定的错误值
		// 为了简化，这里仅返回最低和最高的可能double值作为错误标志
		return make_tuple(numeric_limits<double>::lowest(), numeric_limits<double>::max());
	}

	// 读取并丢弃第一行（假设它是无效数据）
	string firstInvalidLine;
	getline(inputFile, firstInvalidLine);

	// 读取文件内容并解析
	std::string line;
	while (std::getline(inputFile, line)) {
		// 使用字符串流解析每一行
		std::stringstream ss(line);
		std::string instrumentID, time, lastPrice, bid1Price, bid1Vol, ask1Price, ask1Vol;

		// 读取字段（注意：这里假设字段之间是由空格分隔的）
		if (ss >> instrumentID >> time >> lastPrice >> bid1Price >> bid1Vol >> ask1Price >> ask1Vol) {
			// 将lastPrice转换为double类型
			double currentPrice = stod(lastPrice);

			// 如果是文件的第一行有效数据，设置开盘价
			if (first_valid_line) {
				overall_open_price = currentPrice;
				overall_high_price = currentPrice;
				overall_low_price = currentPrice;
				first_valid_line = false;
			}
			else {
				// 更新最高价和最低价
				overall_high_price = max(overall_high_price, currentPrice);
				overall_low_price = min(overall_low_price, currentPrice);
			}

			// 更新收盘价（在循环的最后一次迭代中，它将是文件的最后一笔交易价格）
			overall_close_price = currentPrice;
		}
		else {
			std::cerr << "解析错误: 无法从行中读取所有字段" << std::endl;
		}
	}

	// 关闭文件
	inputFile.close();

	// 返回最高价和最低价
	return make_tuple(overall_open_price, overall_close_price);
}

tuple<double, double, double> MainWindow::ShowSpecialData(const string& filename)
{
	double LastPrice900 = numeric_limits<double>::lowest();
	double LastPrice1500 = numeric_limits<double>::lowest();
	double LastPrice230 = numeric_limits<double>::lowest();

	ifstream inputFile(filename);
	if (!inputFile.is_open()) {
		cerr << "无法打开文件: " << filename << endl;
		// 返回特殊值表示错误（这里使用最低可能的double值作为占位符）
		return make_tuple(LastPrice900, LastPrice1500, LastPrice230);
	}

	string line;
	while (getline(inputFile, line)) {
		stringstream ss(line);
		string instrumentID, time, lastPrice, bid1Price, bid1Vol, ask1Price, ask1Vol;

		// 假设字段之间由制表符分隔（如果是空格，请相应地更改）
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
			cerr << "解析错误: 无法从行中读取所有字段" << endl;
		}
	}

	inputFile.close();

	// 返回包含三个特定时间点的现价记录的元组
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
	// 读取并丢弃第一行
	if (getline(file, firstLine)) {
		string line;
		// 从第二行开始读取
		while (getline(file, line)) {
			if (line.empty() || line[0] == '#') { // 跳过空行或注释行（如果有的话）
				continue;
			}

			TickData tickData;
			istringstream iss(line);

			// 假设字段之间由空格或制表符分隔，并且字段宽度是固定的（这里需要根据实际情况调整）
			// 注意：setw 在这里可能不是必要的，除非你知道每个字段的确切宽度，并且希望截断它们
			// 在实际应用中，更好的做法可能是使用更灵活的解析方法，比如按分隔符分割字符串
			// 但由于我们没有具体的字段宽度和分隔符信息，这里只是保留了你原来的代码结构
			// 你可能需要根据实际数据格式进行调整
			iss >> tickData.instrumentID
				>> tickData.time
				>> tickData.lastPrice
				>> tickData.bid1Price
				>> tickData.bid1Vol
				>> tickData.ask1Price
				>> tickData.ask1Vol
				>> tickData.volumeD;

			// 将解析后的数据添加到列表中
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
			// 如果有其他字段，可以在这里添加 case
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

	// 读取并丢弃第一行 第一行是交易所18点30左右的一个推送数据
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
		string minute = record.time.substr(0, 5); // 假设时间格式为 HH:MM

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
		string minute = record.time.substr(0, 5); // 假设时间格式为 HH:MM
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

	// 如果给定时间在21:00之前，则将其视为次日的时间（但不需要标记为负数）
	// 我们可以通过简单地添加一个偏移量（一天的分钟数）来实现这一点
	if (givenDateTime < baseDateTime) {
		minutesDifference += 24 * 60; // 添加一天的分钟数作为偏移量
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
		int interval_index = std::floor(minutesSince2100 / 3.0); // 计算3分钟区间的索引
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

	// 获取当天21:00:00的time_t表示
	std::tm startOfDay = *now;
	startOfDay.tm_hour = 21;
	startOfDay.tm_min = 0;
	startOfDay.tm_sec = 0;
	std::time_t startOfDayTime = std::mktime(&startOfDay);

	// 计算分钟差
	double diffInSeconds = std::difftime(rawtime, startOfDayTime);
	return static_cast<int>(diffInSeconds / 60.0);
}

bool MainWindow::stringToMinutes(const std::string& str, int& minutes)
{
	try {
		minutes = stoi(str);
		return true; // 转换成功
	}
	catch (const std::invalid_argument& e) {
		std::cerr << "Invalid argument: " << e.what() << std::endl;
		return false; // 转换失败，参数无效
	}
	catch (const std::out_of_range& e) {
		std::cerr << "Out of range: " << e.what() << std::endl;
		return false; // 转换失败，数值超出范围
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
		return std::numeric_limits<double>::quiet_NaN(); // 数据不足，返回无效值
	}

	double lastMinLowWhenNegative = std::numeric_limits<double>::max();
	bool validIntervalFound = false;
	double minLowInValidInterval = std::numeric_limits<double>::max();
	bool lastWasNegative = MACDHistogram[minLength - 1] < 0;

	for (size_t i = minLength - 1; i >= 30; --i) {
		if (MACDHistogram[i] < 0 && !lastWasNegative) {
			// 开始一个新的负MACD区间
			validIntervalFound = true;
			minLowInValidInterval = lowT10[i];
			lastWasNegative = true; // 更新状态，表示当前处于负MACD区间
		}
		else if (MACDHistogram[i] >= 0 && lastWasNegative) {
			// 结束了一个负MACD区间，遇到了正MACD或零（或者到达了序列末尾）
			if (validIntervalFound) {
				// 如果之前已经找到了有效的负MACD区间，则更新并返回该区间的最小lowT10值
				lastMinLowWhenNegative = minLowInValidInterval;

				// 根据逻辑，我们只需要看最后一段负区间（如果最后一项是负的）。
				// 如果最后一项是正的，我们需要忽略它，因为它不属于我们要找的负区间。
				// 由于我们从后向前遍历，并且使用了lastWasNegative来跟踪状态，
				// 所以一旦我们遇到第一个正值并退出循环，我们就知道我们已经处理过最后一个有效的负区间了。

				break; // 停止搜索，因为我们已经找到了最后一个有效的负MACD区间
			}
			// 重置状态以寻找下一个负MACD区间（但实际上，由于我们从后向前遍历，这里不会再次进入这个分支）
			validIntervalFound = false;
			lastWasNegative = false;
			// 注意：我们不需要更新minLowInValidInterval，因为它只应该在有效的负MACD区间内更新。
		}
		else if (lastWasNegative) {
			// 如果当前仍然处于负MACD区间，则更新该区间的最小lowT10值
			minLowInValidInterval = std::min(minLowInValidInterval, lowT10[i]);
		}
		// 如果当前是正MACD且之前没有遇到过有效的负MACD区间，则继续搜索（这部分逻辑由上面的else if隐式处理）
	}

	// 检查是否找到了有效的负MACD区间。注意，这里不应该使用std::numeric_limits<double>::lowest()进行检查，
	// 因为lastMinLowWhenNegative被初始化为std::numeric_limits<double>::max()，并且我们期望在找到有效区间时它会变小。
	// 如果循环结束后它仍然是最大值，那么说明没有找到有效的负MACD区间。
	if (lastMinLowWhenNegative == std::numeric_limits<double>::max()) {
		return std::numeric_limits<double>::quiet_NaN(); // 返回一个表示无效的值
	}

	// 如果函数能够执行到这里，那么lastMinLowWhenNegative应该已经被更新为有效的负MACD区间的最小lowT10值。
	return lastMinLowWhenNegative;
}



double MainWindow::processMACDlastMaxHighWhenPositive(const std::vector<double>& highT10, const std::vector<double>& MACDHistogram)
{
	size_t minLength = std::min(highT10.size(), MACDHistogram.size());
	if (minLength < 30) {
		return std::numeric_limits<double>::quiet_NaN(); // 数据不足，返回无效值
	}

	double lastMaxHighWhenPositive = std::numeric_limits<double>::max();
	bool validIntervalFound = false;
	double maxHighInValidInterval = std::numeric_limits<double>::max();
	bool lastWasPositive = MACDHistogram[minLength - 1] > 0;

	for (size_t i = minLength - 1; i >= 30; --i) {
		if (MACDHistogram[i] > 0 && !lastWasPositive) {
			// 开始一个新的正MACD区间
			validIntervalFound = true;
			maxHighInValidInterval = highT10[i];
			lastWasPositive = true; // 更新状态，表示当前处于正MACD区间
		}
		else if (MACDHistogram[i] <= 0 && lastWasPositive) {
			// 结束了一个正MACD区间，遇到了负MACD或零（或者到达了序列末尾）
			if (validIntervalFound) {
				// 如果之前已经找到了有效的正MACD区间，则更新并返回该区间的最大highT10值
				lastMaxHighWhenPositive = maxHighInValidInterval;

				// 根据逻辑，如果最后一项是负的，我们只需要看最后一段正区间；
				// 如果最后一项是正的，我们需要忽略最后一段正区间，看前一段负区间之前的正区间。
				// 由于我们从后向前遍历，一旦找到有效的正区间并且后面跟着负区间（或零），
				// 我们就应该检查是否需要跳过最后一段正区间（如果最后一项是正的）。
				// 但由于我们已经从后向前遍历，且lastWasPositive已经帮助我们记录了最后一段的状态，
				// 所以这里不需要额外的逻辑来跳过最后一段正区间（因为它已经被lastWasPositive的状态隐式地处理了）。

				// 然而，我们需要一个额外的检查来确保我们不是在处理整个序列都是正或负的情况，
				// 在这种情况下，lastMaxHighWhenPositive可能还没有被更新为有效的值。
				// 但由于我们已经从后向前遍历，并且使用了lastWasPositive来跟踪状态，
				// 所以一旦我们遇到第一个负值并退出循环，我们就知道我们已经处理过最后一个有效的正区间了。

				// 因此，这里的break不是必需的，但为了清晰起见，我还是保留了它，并添加了注释。
				// 在这个特定的实现中，它实际上会在第一次遇到负MACD时触发，从而结束循环。
				break; // 停止搜索，因为我们已经找到了最后一个有效的正MACD区间
			}
			// 重置状态以寻找下一个正MACD区间（但实际上，由于我们从后向前遍历，这里不会再次进入这个分支）
			validIntervalFound = false;
			lastWasPositive = false;
			// 注意：我们不需要更新maxHighInValidInterval，因为它只应该在有效的正MACD区间内更新。
		}
		else if (lastWasPositive) {
			// 如果当前仍然处于正MACD区间，则更新该区间的最大highT10值
			maxHighInValidInterval = std::max(maxHighInValidInterval, highT10[i]);
		}
		// 如果当前是负MACD且之前没有遇到过有效的正MACD区间，则继续搜索（这部分逻辑由上面的else if隐式处理）
	}

	// 如果没有找到有效的正MACD区间（可能是由于数据不足、整个序列都是负或正等其他情况），
	// 则lastMaxHighWhenPositive将保持为初始化值（最低double值），我们需要返回一个表示无效的值。
	if (lastMaxHighWhenPositive == std::numeric_limits<double>::lowest()) {
		return std::numeric_limits<double>::quiet_NaN(); // 返回一个表示无效的值
	}

	// 如果函数能够执行到这???，那??lastMaxHighWhenPositive???该已??????更新为有效的正MACD???间的最大highT10值。
	return lastMaxHighWhenPositive;
}

DataRecord MainWindow::parseLineForCurrentPrice(const string& line)
{
	DataRecord record;
	stringstream ss(line);
	string field;
	int fieldIndex = 0; // 用于跟踪当前字段的索引

	// 按逗号分隔字段并解析
	while (getline(ss, field, '\t')) {
		switch (fieldIndex) {
		case 1: // 假设时间是第二个字段（索引从0开始，所以1是第二个）
			record.time = field;
			break;
		case 2: // 假设现价是第三个字段
			record.currentPrice = stod(field); // 将字符串转换为 double
			break;
			// 如果需要解析更多字段，可以在这里添加更多的 case
		default:
			// 忽略其他字段
			break;
		}
		fieldIndex++;
	}

	// 在实际应用中，应该添加错误处理逻辑，比如检查是否成功解析了时间和价格
	// 这里为了简洁省略了错误处理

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

	// 读取并丢弃第一行（假设第一行是不需要的数据）
	getline(file, line);

	// 读取剩余的行并解析
	while (getline(file, line)) {
		records.push_back(parseLineForCurrentPrice(line));
	}

	// 文件会在 ifstream 对象析构时自动关闭，所以这里不需要显式调用 file.close()
	// 但如果您想在之后立即重用 file 对象，则应该显式关闭它

	return records;
}

int MainWindow::timeToMinutesSince1800(const std::string& timeStr)
{
	int hours, minutes, seconds;
	char colon1, colon2;
	std::istringstream ss(timeStr);
	ss >> hours >> colon1 >> minutes >> colon2 >> seconds;

	// 判断是否已过午夜（即次日时间应视为前一日的时间延续）
	bool isNextDay = hours < 18;
	int baseHours = isNextDay ? 30 + hours : hours - 18; // 30代表从00:00至18:00的小时数（用于次日时间转换）

	return baseHours * 60 + minutes; // 返回自18:00起的分钟数
}

 bool MainWindow::customTimeCompare(const std::string& a, const std::string& b)
{
	return timeToMinutesSince1800(a) < timeToMinutesSince1800(b);
}

 bool MainWindow::compareOHLCVIntervals(const std::pair<std::string, std::tuple<double, double, double, double>>& a, const std::pair<std::string, std::tuple<double, double, double, double>>& b)
 {
	 // 将字符串转换为分钟数
	 int minutesA = std::stoi(a.first);
	 int minutesB = std::stoi(b.first);

	 // 考虑跨天情况，将分钟数转换为从当天 21:00 开始的统一表示
	 std::string timeA = minutesToTimeString(minutesA);
	 std::string timeB = minutesToTimeString(minutesB);

	 // 比较时间字符串（实际上是按照分钟数排序）
	 return timeA < timeB;
 }

 string MainWindow::minutesToTimeString(int minutes)
 {
	 int hours = (minutes / 60) % 24; // 小时（考虑跨天）
	 int mins = minutes % 60; // 分钟
	 char buffer[10];
	 if (hours == 0) {
		 // 特殊处理 21:00-23:59 的情况，直接返回分钟数（如 "2100", "2103", ...）
		 sprintf(buffer, "%02d%02d", 21, mins);
	 }
	 else if (hours < 3) {
		 // 次日 00:00-01:59 的情况，转换为 "次日分钟数"（如 "0000", "0003", ...）
		 sprintf(buffer, "%02d%02d", hours * 60 + 21 * 60, mins); // 注意这里加了 21*60 来表示次日
	 }
	 else {
		 // 其他情况（理论上不应该出现，因为只考虑从 21:00 开始的 3 分钟区间）
		 sprintf(buffer, "ERROR");
	 }
	 return std::string(buffer);
 }

 bool MainWindow::compareIntervals(const std::pair<std::string, std::tuple<double, double, double, double>>& a, const std::pair<std::string, std::tuple<double, double, double, double>>& b)
 {
	 // 将字符串转换为分钟数
	 int minutesA = std::stoi(a.first);
	 int minutesB = std::stoi(b.first);

	 // 考虑跨天情况，将分钟数转换为从当天 21:00 开始的统一表示
	 std::string timeA = minutesToTimeString(minutesA);
	 std::string timeB = minutesToTimeString(minutesB);

	 // 比较时间字符串（实际上是按照分钟数排序）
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

	// 模拟K线数据
	QDateTime dateTime = QDateTime::currentDateTime();
	for (int i = 0; i < numDataPoints; ++i) {
		double open = qrand() % 100 + 100;
		double high = open + qrand() % 10;
		double low = open - qrand() % 10;
		double close = open + qrand() % 20 - 10;
		dataPoints.append({ dateTime.toMSecsSinceEpoch(), open, high, low, close });

		dateTime = dateTime.addDays(1);
	}

	// 将数据点保存到成员变量中，以便 paintEvent 可以访问它们
//	dataPoints = localDataPoints;

	// 触发重绘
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
	// OnRspQryOrder 目前通过 sendDataWKFastRtn 回传，这里复用 ReceiveWT 更新 tableWT_2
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

	// 点击登录控制， 在8点55分和晚上20点55分分别点击一下 登录 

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
		//ui->pushButton_7->click();  // 需要对委托查询点击一下， 防止撤单撤不了（pushButton_7 在 UI 中不存在）

	}



}

// 网络状态更新函数
void MainWindow::updateNetworkStatus(bool connected)
{
	if (connected)
	{
		QString ShowStr = "";
		ShowStr = QString::fromLocal8Bit("网络正常");
		ui->lineEdit_28->setText(ShowStr);
		TradeLogger::instance().logSystem("Network status changed: connected.");
		if (m_wasDisconnected) {
			notifyMonitorAlert(QString::fromLocal8Bit("重连成功"), QString::fromLocal8Bit("交易网络重连成功"), false);
			m_wasDisconnected = false;
		}
		else {
			notifyMonitorAlert(QString::fromLocal8Bit("连接成功"), QString::fromLocal8Bit("交易网络连接成功"), false);
		}
	}
	else
	{
		QString ShowStr = "";
		ShowStr = QString::fromLocal8Bit("断网");
		ui->lineEdit_28->setText(ShowStr);
		TradeLogger::instance().logError("Network status changed: disconnected.");
		m_wasDisconnected = true;
		notifyMonitorAlert(QString::fromLocal8Bit("断开连接"), QString::fromLocal8Bit("交易网络断开"), true);
	}
}

void MainWindow::ReceiveOrderInsertRsp(QString msg)
{
	// 这里复用 lineEdit_29：用于展示柜台对“下单/报单插入”的成功/失败回报。
	// 若你希望单独留一块UI给“错误回报”，我们可以后续再在 mainwindow.ui 上扩展控件。
	ui->lineEdit_29->setText(msg);
}

// 测试断网按钮 - 切换显示网络状态
void MainWindow::on_pushButton_TestNetwork_clicked()
{
	static bool isNetworkNormal = true;
	isNetworkNormal = !isNetworkNormal;

	if (isNetworkNormal)
	{
		QString ShowStr = "";
		ShowStr = QString::fromLocal8Bit("网络正常");
		ui->lineEdit_28->setText(ShowStr);
		TradeLogger::instance().logMonitor("Manual network test: set normal.");
	}
	else
	{
		QString ShowStr = "";
		ShowStr = QString::fromLocal8Bit("断网");
		ui->lineEdit_28->setText(ShowStr);
		TradeLogger::instance().logMonitor("Manual network test: set disconnected.");
	}
}

// temp1-temp5 按钮点击事件处理函数
void MainWindow::on_pushButton_temp1_clicked()
{
	refreshMonitorCountersUi();
	const int threshold = getOrderAlertThreshold();
	const QString summary = QString::fromLocal8Bit("报单统计：当前=%1，阈值=%2")
		.arg(m_orderCount).arg(threshold);
	ui->lineEdit_29->setText(summary);
	TradeLogger::instance().logMonitor("Manual check order stats: " + summary);
}

void MainWindow::on_pushButton_temp2_clicked()
{
	refreshMonitorCountersUi();
	const int threshold = getCancelAlertThreshold();
	const QString summary = QString::fromLocal8Bit("撤单统计：当前=%1，阈值=%2")
		.arg(m_cancelCount).arg(threshold);
	ui->lineEdit_29->setText(summary);
	TradeLogger::instance().logMonitor("Manual check cancel stats: " + summary);
}

void MainWindow::on_pushButton_temp3_clicked()
{
	// 只“制造”资金不足场景，具体拒单原因由柜台返回（不做本地拦截）。
	ui->LotsNum->setText("999999");
	ui->lineEdit_29->setText(QString::fromLocal8Bit("已设置：资金不足场景，点击下单"));
	TradeLogger::instance().logMonitor("Temp3 set: insufficient funds scenario (lots=999999).");
}

void MainWindow::on_pushButton_temp4_clicked()
{
	// 只“制造”持仓不足场景：选择平仓方向并把手数放大，由柜台拦截返回。
	// 注意：index 的含义在 on_pushButton_3_clicked() 里定义，1 对应 "pd"（普通多头平仓）。
	ui->comboBoxxd->setCurrentIndex(1);
	ui->LotsNum->setText("999999");
	ui->lineEdit_29->setText(QString::fromLocal8Bit("已设置：持仓不足场景，点击下单"));
	TradeLogger::instance().logMonitor("Temp4 set: insufficient position scenario (offset pd, lots=999999).");
}

void MainWindow::on_pushButton_temp5_clicked()
{
	// 市场状态错误通常取决于“是否处于可交易时段/合约是否可交易”。
	// 不做本地拦截：请在非交易时间点击下单，让柜台返回错误。
	ui->lineEdit_29->setText(QString::fromLocal8Bit("请在非交易时间点击下单：触发市场状态错误（由柜台拦截）"));
	TradeLogger::instance().logMonitor("Temp5 hint: market status error should be caused by trading time.");
}

void MainWindow::on_pushButton_temp6_clicked()
{
	QMessageBox::information(this, QString::fromLocal8Bit("提示"), QString::fromLocal8Bit("拒绝报单"));
}

void MainWindow::on_pushButton_temp7_clicked()
{
	QMessageBox::information(this, QString::fromLocal8Bit("提示"), QString::fromLocal8Bit("暂停交易"));
}

void MainWindow::on_pushButton_testEmail_clicked()
{
	TradeLogger::instance().logMonitor("UI test-email button clicked.");
	const QString title = QString::fromLocal8Bit("CTP 测试邮件");
	const QString body = QString::fromLocal8Bit("[%1] 此为手动测试，请确认收件箱。")
		.arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")));
	trySendEmailAlert(title, body);
	QMessageBox::information(this, QString::fromLocal8Bit("提示"),
		QString::fromLocal8Bit("已尝试发送测试邮件，请查看日志与收件箱。若未配置环境变量，仅会记录“已跳过”。"));
}




