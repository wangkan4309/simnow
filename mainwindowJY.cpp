#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QtNetwork>
#include<QMenu>
#pragma comment (lib, "thostmduserapi_se.lib")
#pragma comment (lib, "thosttraderapi_se.lib")
#include <QSqlError>
#include "MdSpi.h"
#include<qsqlquery.h>
#include<QTimer>
#include "env.h"
//定义全局时间



bool TimeBar; //控制交易时间
bool TimeBar2; // 控制到了约定时间点击登录

int cishu1kai = 0;
int cishu1pin = 0;





int cishu3 = 0;
int cishu4 = 0;
int cishu3pin = 0;
int cishu4pin = 0;

int cishu5 = 0;
int cishu6 = 0;
int cishu5pin = 0;
int cishu6pin = 0;

//yq/*
int cishu7 = 0;
int cishu8 = 0;
int cishu7pin = 0;
int cishu8pin = 0;

int cishu9 = 0;
int cishu10 = 0;
int cishu9pin = 0;
int cishu10pin = 0;

int cishu11 = 0;
int cishu12 = 0;
int cishu11pin = 0;
int cishu12pin = 0;

int cishu13 = 0;
int cishu14 = 0;
int cishu13pin = 0;
int cishu14pin = 0;

int cishu15 = 0;
int cishu16 = 0;
int cishu15pin = 0;
int cishu16pin = 0;

int cishu17 = 0;
int cishu18 = 0;
int cishu17pin = 0;
int cishu18pin = 0;

int cishu19 = 0;
int cishu20 = 0;
int cishu19pin = 0;
int cishu20pin = 0;

int cishu21 = 0;
int cishu22 = 0;
int cishu21pin = 0;
int cishu22pin = 0;

int cishu23 = 0;
int cishu24 = 0;
int cishu23pin = 0;
int cishu24pin = 0;




int XianCang2 = 10;
int XianCangPin2 = 10;

int XianCang3 = 10;
int XianCangPin3 = 10;



//yq/*
int XianCang4 = 10;
int XianCangPin4 = 10;

int XianCang5 = 10;
int XianCangPin5 = 10;

int XianCang6 = 10;
int XianCangPin6 = 10;

int XianCang7 = 10;
int XianCangPin7 = 10;

int XianCang8 = 10;
int XianCangPin8 = 10;

int XianCang9 = 10;
int XianCangPin9 = 10;

int XianCang10 = 10;
int XianCangPin10 = 10;

int XianCang11 = 10;
int XianCangPin11 = 10;

int XianCang12 = 10;
int XianCangPin12 = 10;
//yq*/

//补充止损
//品种一
int cishu1Zhisun = 0;
int XianCang1Zhisun = 1;



//yq4.24
//品种2
int cishu2Zhisun = 0;
int XianCang2Zhisun = 1;

//品种3
int cishu3Zhisun = 0;
int XianCang3Zhisun = 1;

//品种4
int cishu4Zhisun = 0;
int XianCang4Zhisun = 1;

//品种5
int cishu5Zhisun = 0;
int XianCang5Zhisun = 1;

//品种6
int cishu6Zhisun = 0;
int XianCang6Zhisun = 1;

//品种7
int cishu7Zhisun = 0;
int XianCang7Zhisun = 1;

//品种8
int cishu8Zhisun = 0;
int XianCang8Zhisun = 1;

//品种9
int cishu9Zhisun = 0;
int XianCang9Zhisun = 1;

//品种10
int cishu10Zhisun = 0;
int XianCang10Zhisun = 1;

//品种11
int cishu11Zhisun = 0;
int XianCang11Zhisun = 1;

//品种12
int cishu12Zhisun = 0;
int XianCang12Zhisun = 1;







int WaitSeconds = 1000;  // 控制如果下单， 一单与另一单的间隔。


CThostFtdcMdApi* g_pMdUserApi = nullptr;
CThostFtdcTraderApi* pUserApi = nullptr;

MainWindow::MainWindow(QWidget *parent) :

    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
 
    db = QSqlDatabase::addDatabase("QODBC");
    db.setHostName("127.0.0.1");
    db.setPort(3306);
    db.setDatabaseName("2");
    db.setUserName("root");
    db.setPassword("password");

    if(db.open()){

        qDebug()<<"111!";
    }

  //  QStringList tables = db.tables();
  //      foreach(QString table, tables)
  //          qDebug()<<table;


 //   manager = new QNetworkAccessManager(this);
 //   getSinaData();

    //........行情表.............//
    ui->tableHQ_2->setColumnCount(11);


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
    headerHQ.append(QString::fromLocal8Bit("涨停价"));
    headerHQ.append(QString::fromLocal8Bit("跌停价"));

    ui->tableHQ_2->setHorizontalHeaderLabels(headerHQ);
    ui->tableHQ_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableHQ_2->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableHQ_2->setEditTriggers(QAbstractItemView::NoEditTriggers);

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
    ui->tableCC_3->setColumnCount(4);

    QStringList headerCC;

    headerCC.append(QString::fromLocal8Bit("合约代码"));
    headerCC.append(QString::fromLocal8Bit("持仓类型"));
    headerCC.append(QString::fromLocal8Bit("持仓数量"));
    headerCC.append(QString::fromLocal8Bit("持仓成本"));

    ui->tableCC_2->setHorizontalHeaderLabels(headerCC);
    ui->tableCC_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableCC_2->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableCC_2->setEditTriggers(QAbstractItemView::NoEditTriggers);


    ui->tableCC_3->setHorizontalHeaderLabels(headerCC);
    ui->tableCC_3->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableCC_3->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableCC_3->setEditTriggers(QAbstractItemView::NoEditTriggers);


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


    //........WK.............//
     ui->tableWT_3->setColumnCount(10);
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

    ui->tableWT_3->setHorizontalHeaderLabels(headerWT_3);
    ui->tableWT_3->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWT_3->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWT_3->setEditTriggers(QAbstractItemView::NoEditTriggers);

    /////////////////////////////////////////////////////////////////////
     //........委托表4 -监控撤单再发单.............//
    ui->tableWT_4->setColumnCount(6);
    QStringList headerWT_4;
    headerWT_4.append(QString::fromLocal8Bit("委托代码"));
    headerWT_4.append(QString::fromLocal8Bit("委托方向"));
    headerWT_4.append(QString::fromLocal8Bit("下单手数"));
    headerWT_4.append(QString::fromLocal8Bit("原下单价格"));
    headerWT_4.append(QString::fromLocal8Bit("最小单位"));
    headerWT_4.append(QString::fromLocal8Bit("新下单价格"));

    ui->tableWT_4->setHorizontalHeaderLabels(headerWT_4);
    ui->tableWT_4->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWT_4->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWT_4->setEditTriggers(QAbstractItemView::NoEditTriggers);

   
   

    ////////////////////////

    g_pMdUserApi = CThostFtdcMdApi::CreateFtdcMdApi();						// 创建行情实例
    MdSpi* pMdUserSpi = new MdSpi();								// 创建行情回调实例
    g_pMdUserApi->RegisterSpi(pMdUserSpi);
    // 注册事件类

  g_pMdUserApi->RegisterFront((char*)env.get("CTP_Market_Url"));		// 设置行情前置地址
  // g_pMdUserApi->RegisterFront((char*)"tcp://180.168.146.187:10212");
 // g_pMdUserApi->RegisterFront((char*)"tcp://180.168.146.187:10131");		// 设置行情前置地址
    
   
   g_pMdUserApi->Init();													// 连接运行
    //g_pMdUserApi->Join();
    pUserApi = CThostFtdcTraderApi::CreateFtdcTraderApi();
    ptdUserSpi = new  CTraderSpi();
    pUserApi->RegisterSpi(ptdUserSpi);
   pUserApi->RegisterFront((char*)env.get("CTP_Trade_Url")); 
   // pUserApi->RegisterFront((char*)"tcp://180.168.146.187:10202"); 
 //pUserApi->RegisterFront((char*)"tcp://180.168.146.187:10130");
    pUserApi->SubscribePrivateTopic(THOST_TERT_QUICK);
    pUserApi->SubscribePublicTopic(THOST_TERT_QUICK);
    pUserApi->Init();



    connect((const QObject *)pMdUserSpi,SIGNAL(sendData(QString)),this,SLOT(ReceiveHQ(QString)));
    connect((const QObject *)ptdUserSpi,SIGNAL(sendDataCJ(QString)),this,SLOT(ReceiveCJ(QString)));
    connect((const QObject *)ptdUserSpi,SIGNAL(sendDataWT(QString)),this,SLOT(ReceiveWT(QString)));
    connect((const QObject *)ptdUserSpi,SIGNAL(sendDataHY(QString)),this,SLOT(ReceiveHY(QString)));
    connect((const QObject *)ptdUserSpi,SIGNAL(sendDataCC(QString)),this,SLOT(ReceiveCC(QString)));
    connect((const QObject *)ptdUserSpi,SIGNAL(sendDataZJ(QString)),this,SLOT(ReceiveZJ(QString)));

    //wk
    connect((const QObject*)ptdUserSpi, SIGNAL(sendDataWKFastRtn(QString)), this, SLOT(ReceiveWKFastRtn(QString)));
    connect((const QObject*)ptdUserSpi, SIGNAL(sendDataWKActionRtn(QString)), this, SLOT(ReceiveWKActionRtn(QString)));
    connect((const QObject*)ptdUserSpi, SIGNAL(sendDataWKSecondOrder(QString)), this, SLOT(ReceiveWKSecondOrder(QString)));
    connect((const QObject*)ptdUserSpi, SIGNAL(sendDatahyWK(QString)), this, SLOT(ReceivehyWK(QString)));

    connect((const QObject*)ptdUserSpi, SIGNAL(sendDataWT_4(QString)), this, SLOT(ReceiveDataWT_4(QString)));




   // QObject::connect(manager,SIGNAL(finished(QNetworkReply*)),this,SLOT(finishedSlot(QNetworkReply*)));
    ui->tableHQ_2->horizontalHeader()->setVisible(true);
    ui->tableWT_2->horizontalHeader()->setVisible(true);
    ui->tableWT_3->horizontalHeader()->setVisible(true);
    ui->tableWT_4->horizontalHeader()->setVisible(true);/// 这里要注意啊， 不然不显示


    ui->tableZJ_2->horizontalHeader()->setVisible(true);
    ui->tableCJ_2->horizontalHeader()->setVisible(true);
    ui->tableCC_2->horizontalHeader()->setVisible(true);
    ui->tableCC_3->horizontalHeader()->setVisible(true);
    ui->tableHY->horizontalHeader()->setVisible(true);


    ui->lineEditDm->setText("ao2312");
    ui->lineEditSl->setText("1");


    ///////////////////////右键菜单
 //   ui->tableWT_2->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->tableWT_3->setContextMenuPolicy(Qt::CustomContextMenu);
   // connect(ui->tableWT_2,SIGNAL(customContextMenuRequested(const QPoint&)),this,SLOT(OnWTmenu(const QPoint&)));
    connect(ui->tableWT_3, SIGNAL(customContextMenuRequested(const QPoint&)), this, SLOT(OnWTmenu(const QPoint&)));
    connect(ui->actioncd,SIGNAL(triggered()),this,SLOT(ct()));
   connect(ui->actioncdbu, SIGNAL(triggered()), this, SLOT(cdbu()));//
    
       ///////////////////////WT3右键菜单
   ui->tableWT_3->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(ui->tableWT_3, SIGNAL(customContextMenuRequested(const QPoint&)), this, SLOT(OnWTmenu(const QPoint&)));

    //WK
    connect(ui->pushButton, SIGNAL(clicked(bool)),this,SLOT(on_pushButton_clicked));
    //connect(ui->pushButton_2, SIGNAL(clicked()), this,SLOT(on_pushButton_2_clicked));
    connect(ui->pushButton_6, SIGNAL(clicked(bool)), this,SLOT(on_pushButton_6_clicked));
    connect(ui->pushButton_7, SIGNAL(clicked(bool)), this,SLOT(on_pushButton_7_clicked));
   // connect(ui->pushButton_8, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_8_clicked));
   // connect(ui->pushButton_9, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_9_clicked));
  //  connect(ui->pushButton_10, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_10_clicked));
  //  connect(ui->pushButton_11, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_11_clicked));
  //  connect(ui->pushButton_12, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_12_clicked));
   // connect(ui->pushButton_13, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_13_clicked));
  //  connect(ui->pushButton_14, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_14_clicked));
   // connect(ui->pushButton_15, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_15_clicked));

  //  connect(ui->pushButton_16, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_16_clicked));
 //   connect(ui->pushButton_17, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_17_clicked));

    //connect(ui->pushButton_18, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_18_clicked));
    //connect(ui->pushButton_20, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_20_clicked));
    //connect(ui->pushButton_21, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_21_clicked));

    //connect(ui->pushButton_22, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_22_clicked));
    //connect(ui->pushButton_23, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_23_clicked));
    //connect(ui->pushButton_24, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_24_clicked));


   // connect(ui->pushButton_25, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_25_clicked));
  //  connect(ui->pushButton_26, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_26_clicked));
   // connect(ui->pushButton_27, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_27_clicked));

    connect(ui->pushButton_28, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_28_clicked));
    connect(ui->pushButton_29, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_29_clicked));


   // connect(ui->pushButton_30, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_30_clicked));
   // connect(ui->pushButton_31, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_31_clicked));


    // 32是时间控制，有用的。 
    connect(ui->pushButton_32, SIGNAL(clicked(bool)), this, SLOT(on_pushButton_32_clicked));
    //
    //   控制时间部分


    //

    /// <param name="parent"></param>

    Sleep(1000);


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
             ui->pushButton->click();
        //     ui->pushButton_8->click();
          //   ui->pushButton_10->click();

            // ui->pushButton_18->click();
            // ui->pushButton_20->click();
           //  ui->pushButton_21->click();

          //   ui->pushButton_22->click();
          //   ui->pushButton_23->click();
          //   ui->pushButton_24->click();

           //  ui->pushButton_25->click();
          //  ui->pushButton_26->click();
          //   ui->pushButton_27->click();


         }

        });
    timer->start(100);
 
}

MainWindow::~MainWindow()
{
    delete ui;
}

////品种3
//void MainWindow::on_pushButton_10_clicked()
//
//{
//
//    double UpperPrice;
//    double LowerPrice;
//    int StopSeconds;
//
//    XianCang3 = ui->lineEdit_35->text().toInt();
//    XianCangPin3 = ui->lineEdit_36->text().toInt();
//  
//    StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 
//    
//                                                   
//                                                   
//    //yq
//    double  UpperPriceZhiSun;
//    double  LowerPriceZhiSun;
//
//
//    int XianCangDuo3 = XianCang3;
//    int XianCangKong3 = XianCang3;
//    int XianCangDuoPin3 = XianCangPin3;
//    int XianCangKongPin3 = XianCangPin3;
//
//    double FuturePrice1Bid1 = ui->tableHQ_2->item(4, 3)->text().toDouble();
//    double FuturePrice2Ask1 = ui->tableHQ_2->item(5, 5)->text().toDouble();
//
//    double FuturePrice1Ask1 = ui->tableHQ_2->item(4, 5)->text().toDouble(); //期货1的卖1
//    double  FuturePrice2Bid1 = ui->tableHQ_2->item(5, 3)->text().toDouble(); //期货2的买1
//
//    QString Name1 = ui->tableHQ_2->item(4, 0)->text();
//    QString Name2 = ui->tableHQ_2->item(5, 0)->text();
//
//    double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
//    double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;
//
//    UpperPrice = ui->lineEdit_15->text().toDouble();
//    LowerPrice = ui->lineEdit_16->text().toDouble();
//
//    ui->lineEdit_21->setText(QString::asprintf("%.1f", Gap1));
//    ui->lineEdit_23->setText(QString::asprintf("%.1f", Gap2));
//
//    ui->lineEdit_13->setText(Name1);  //Name1 就是期货品种1
//    ui->lineEdit_14->setText(Name2);
//
//
//    //yq
//    XianCang3Zhisun = ui->qiangpinnum_3->text().toInt();
//
//    UpperPriceZhiSun = ui->uppernum_3->text().toDouble();
//    LowerPriceZhiSun = ui->downnum_3->text().toDouble();
//
//    if (ui->radioButtonStart1_4->isChecked())
//    {
//        if (Gap1 > UpperPrice && cishu5 < XianCangDuo3)
//        {
//
//            QString dm1 = Name1;
//            QString lx1P = "kk";  //开空
//            int lots1 = 1;
//
//            //解决报单不规整的问题。 
//            // 
//            double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
//            QString dm2 = Name2;//开多。  
//            QString lx2P = "kd";
//            int lots2 = 1;
//
//
//            double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//            ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
//            ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
//            cishu5 = cishu5 + 1;  //开多后 + 1
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//    }
//
//    //底边平仓 
//
//    if (ui->radioButtonStartPingDown_4->isChecked())
//    {
//
//        if (Gap2 < LowerPrice && cishu5pin < XianCangDuoPin3)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pdj";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//            int lots1 = 1;
//
//
//
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//            QString dm2 = Name2;//
//            QString lx2 = "pkj";
//            int lots2 = 1;
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu5pin = cishu5pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//
//    }
//
//
//
//
//
//    // 底边开仓
//
//    if (ui->radioButtonStart2_6->isChecked())
//    {
//       if (Gap2 < LowerPrice && cishu6 < XianCang3 )
//        {
//            QString dm1 = Name1;
//            QString lx1 = "kd";  // 
//            int lots1 = 1;
//
//
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
//            QString dm2 = Name2;//
//            QString lx2 = "kk";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                cishu6 = cishu6 + 1;                            // 
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//        }
//
//    }
//
//    // 顶边平今
//   if (ui->radioButtonStartPingUp_8->isChecked())
//    {
//      if (Gap1 > UpperPrice && cishu6pin < XianCangKongPin3)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "pkj";  // 
//            int lots1 = 1;
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//            QString dm2 = Name2;//
//            QString lx2 = "pdj";
//            int lots2 = 1;
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu6pin = cishu6pin + 1;                         // 
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//        }
//
//    }
//    //顶平昨1
//
//    if (ui->radioButtonStartPingUp_9->isChecked())
//    {
//        if (Gap1 > UpperPrice && cishu6pin < XianCangKongPin3)
//        {
//            QString dm1 = Name1;
//
//
//            QString lx1 = "pkz";  // 
//            int lots1 = 1;
//
//
//
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//            QString dm2 = Name2;//
//            QString lx2 = "pdz";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//            cishu6pin = cishu6pin + 1;                            // 
//              Sleep(StopSeconds);
//
//              if (ui->RadioCheDanBuDan->isChecked())
//              {
//                  QTimer* timer2 = new QTimer;
//                  connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                      ui->pushButton_29->click();
//                      });
//                  int  CDSeconds = ui->lineEdit_30->text().toInt();
//                  timer2->setSingleShot(true);
//                  timer2->start(CDSeconds);
//              }
//
//
//
//        }
//
//    }
//
//
//
//
//
//    // 底边平昨
//    if (ui->radioButtonStartPingDown2_13->isChecked())
//    {
//        if (Gap2 < LowerPrice && cishu5pin < XianCangDuoPin3)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//            int lots1 = 1;
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//            QString dm2 = Name2;//
//            QString lx2 = "pkz";
//            int lots2 = 1;
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu3pin = cishu3pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//
//    }
//
//
//
//
//
//
//
//    // 顶止损平仓
//      //copy by 底边平仓 
//    if (ui->dingzhisunrbtn_3->isChecked())
//    {
//
//        if (Gap1 > UpperPriceZhiSun && cishu3Zhisun < XianCang3Zhisun)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//            int lots1 = 1;
//
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//            QString dm2 = Name2;//
//            QString lx2 = "pkz";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu3Zhisun = cishu3Zhisun + 1;     // 
//
//
//
//            Sleep(StopSeconds);
//            //也加了撤单再补
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//
//    }
//
//
//    // 底止损平仓
// //copy by 顶边平仓 
//     // 顶边平仓
//
//    if (ui->dibianzhisunbtn_3->isChecked())
//    {
//
//        if (Gap2 < LowerPriceZhiSun && cishu3Zhisun < XianCang3Zhisun)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "pkz";  // 
//            int lots1 = 1;
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//            QString dm2 = Name2;//
//            QString lx2 = "pdz";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//
//
//            cishu3Zhisun = cishu3Zhisun + 1;                         // 
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//
//        }
//
//    }
//
//
//
//
//
//}

////品种2
//void MainWindow::on_pushButton_8_clicked()
//
//{
//
//    double UpperPrice;
//    double LowerPrice;
//    int StopSeconds;
//
//    //yq
//    double  UpperPriceZhiSun;
//    double  LowerPriceZhiSun;
//
//    int LotsNum = ui->lineEdit_LotsNum2->text().toInt();
//    int VolYu = ui->lineEdit_MinVol2YuZhi->text().toInt();
//
//    XianCang2 = ui->lineEdit_33->text().toInt();
//    XianCangPin2 = ui->lineEdit_34->text().toInt();
//    StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 
//
//    int XianCangDuo = XianCang2;
//    int XianCangKong = XianCang2;
//    int XianCangDuoPin = XianCangPin2;
//    int XianCangKongPin = XianCangPin2;
//
//    double FuturePrice1Bid1 = ui->tableHQ_2->item(2, 3)->text().toDouble();
//    double FuturePrice2Ask1 = ui->tableHQ_2->item(3, 5)->text().toDouble();
//    double FuturePrice1Ask1 = ui->tableHQ_2->item(2, 5)->text().toDouble(); 
//    double  FuturePrice2Bid1 = ui->tableHQ_2->item(3, 3)->text().toDouble(); 
//
//    int FuturePrice1Bid1Vol = ui->tableHQ_2->item(2, 4)->text().toDouble();
//    int FuturePrice2Ask1Vol = ui->tableHQ_2->item(3, 6)->text().toDouble();
//    int FuturePrice1Ask1Vol = ui->tableHQ_2->item(2, 6)->text().toDouble();
//    int  FuturePrice2Bid1Vol = ui->tableHQ_2->item(3, 4)->text().toDouble();
//
//    int MinVol1 = min(FuturePrice1Bid1Vol, FuturePrice2Ask1Vol);
//    int MinVol2 = min(FuturePrice1Ask1Vol, FuturePrice2Bid1Vol);
//    int MinVol = min(MinVol1, MinVol2);
//    //VolYu;  && MinVol > VolYu
//    ui->lineEdit_MinVol2->setText(QString::asprintf("%d", MinVol));
//
//
//    QString Name1 = ui->tableHQ_2->item(2, 0)->text();
//    QString Name2 = ui->tableHQ_2->item(3, 0)->text();
//
//    double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
//    double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;
//
//
//
//    UpperPrice = ui->lineEdit_11->text().toDouble();
//    LowerPrice = ui->lineEdit_12->text().toDouble();
//
//
//    //注意：强平 暂时没啥上线，代码里没有。 
//  //  XianCang2Zhisun = ui->qiangpinnum_2->text().toInt();
//
//    UpperPriceZhiSun = ui->uppernum_2->text().toDouble();
//    LowerPriceZhiSun = ui->downnum_2->text().toDouble();
//
//
//
//
//    ui->lineEdit_4->setText(QString::asprintf("%.1f", Gap1));
//    ui->lineEdit_20->setText(QString::asprintf("%.1f", Gap2));        
//
//    ui->lineEdit_9->setText(Name1);  //Name1 就是期货品种1
//    ui->lineEdit_10->setText(Name2);
//
//    if (ui->radioButtonStart1_2->isChecked())
//    {
//        if (Gap1 > UpperPrice && cishu3 < XianCangDuo && MinVol > VolYu)
//        {
//
//            QString dm1 = Name1;
//            QString lx1P = "kk";  //开空
//            int lots1 = LotsNum;
//
//            double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
//
//            QString dm2 = Name2;//开多。  
//            QString lx2P = "kd";
//            int lots2 = LotsNum;
//            double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
//            ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
//            cishu3 = cishu3 + 1;  //开多后 + 1
//                Sleep(StopSeconds);
//
//                if (ui->RadioCheDanBuDan->isChecked())
//                {
//                    QTimer* timer2 = new QTimer;
//                    connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                        ui->pushButton_29->click();
//                        });
//                    int  CDSeconds = ui->lineEdit_30->text().toInt();
//                    timer2->setSingleShot(true);
//                    timer2->start(CDSeconds);
//                }
//        }
//    }
//
//    //底边平仓  //这里要区分平今平昨
//
//    if (ui->radioButtonStartPingDown_2->isChecked())
//    {
//        if (Gap2 < LowerPrice && cishu3pin < XianCangDuoPin && MinVol > VolYu)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pdj";  //   买入平仓 今
//            int lots1 = LotsNum;
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//            QString dm2 = Name2;//
//            QString lx2 = "pkj";
//            int lots2 = LotsNum;
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu3pin = cishu3pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//              Sleep(StopSeconds);
//
//              if (ui->RadioCheDanBuDan->isChecked())
//              {
//                  QTimer* timer2 = new QTimer;
//                  connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                      ui->pushButton_29->click();
//                      });
//                  int  CDSeconds = ui->lineEdit_30->text().toInt();
//                  timer2->setSingleShot(true);
//                  timer2->start(CDSeconds);
//              }
//         }
//
//    }
//
//
//    if (ui->radioButtonStart2_4->isChecked()) //第二个底边开仓
//    {
//     
//        if (Gap2 < LowerPrice && cishu4 < XianCangKong && MinVol > VolYu)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "kd";  // 
//            int lots1 = LotsNum;
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
//
//            QString dm2 = Name2;//
//            QString lx2 = "kk";
//            int lots2 = LotsNum;
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//            cishu4 = cishu4 + 1;                            // 
//
//           
//            Sleep(StopSeconds);
//
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//
//        }
//
//    }
//
//
//    // 顶边平仓
//
//    if (ui->radioButtonStartPingUp_5->isChecked())
//    {
//      
//        if (Gap1 > UpperPrice && cishu4pin < XianCangKongPin && MinVol > VolYu)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "pkj";  // 
//            int lots1 = LotsNum;
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//            QString dm2 = Name2;//
//            QString lx2 = "pdj";
//            int lots2 = LotsNum;
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu4pin = cishu4pin + 1;                         // 
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//         }
//
//    }
//    //顶平昨1
//
//    if (ui->radioButtonStartPingUp_6->isChecked())
//    {
//      
//        if (Gap1 > UpperPrice && cishu4pin < XianCangKongPin && MinVol > VolYu)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "pkz";  // 
//            int lots1 = LotsNum;
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//            QString dm2 = Name2;//
//            QString lx2 = "pdz";
//            int lots2 = LotsNum;
//
//
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//             cishu4pin = cishu4pin + 1;                            // 
//                     Sleep(StopSeconds);
//
//                     if (ui->RadioCheDanBuDan->isChecked())
//                     {
//                         QTimer* timer2 = new QTimer;
//                         connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                             ui->pushButton_29->click();
//                             });
//                         int  CDSeconds = ui->lineEdit_30->text().toInt();
//                         timer2->setSingleShot(true);
//                         timer2->start(CDSeconds);
//                     }
//        }
//     }
//
//    // 底边平昨
//    if (ui->radioButtonStartPingDown_7->isChecked())
//    {
//
//      
//        if (Gap2 < LowerPrice && cishu3pin < XianCangDuoPin && MinVol > VolYu)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pdz";  // 平多      
//            int lots1 = LotsNum;
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//            QString dm2 = Name2;//
//            QString lx2 = "pkz";
//            int lots2 = LotsNum;
//             double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu4pin = cishu4pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//        }
//
//    }
//
//
//
//    // 顶止损平仓
//       //copy by 底边平仓 
//    if (ui->dingzhisunrbtn_2->isChecked())
//    {
//
//        if (Gap1 > UpperPriceZhiSun && cishu2Zhisun < XianCang2Zhisun && MinVol > VolYu)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//            int lots1 = LotsNum;
//
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//            QString dm2 = Name2;//
//            QString lx2 = "pkz";
//            int lots2 = LotsNum;
//
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu2Zhisun = cishu2Zhisun + 1;     // 
//
//
//
//            Sleep(StopSeconds);
//            //也加了撤单再补
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//
//    }
//
//
//    // 底止损平仓
// //copy by 顶边平仓 
//     // 顶边平仓
//
//    if (ui->dibianzhisunbtn_2->isChecked())
//    {
//
//        if (Gap2 < LowerPriceZhiSun && cishu2Zhisun < XianCang2Zhisun && MinVol > VolYu)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "pkz";  // 
//            int lots1 = LotsNum;
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//            QString dm2 = Name2;//
//            QString lx2 = "pdz";
//            int lots2 = LotsNum;
//
//
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//
//
//            cishu2Zhisun = cishu2Zhisun + 1;                         // 
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//
//        }
//
//    }
//
//
//
//
//
//
//
//}

void MainWindow::on_pushButton_clicked()

{
    int StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 
    double UpperPrice;
    double LowerPrice;
    double  UpperPriceZhiSun;
    double LowerPriceZhiSun;
  
         

    int LotsNum = ui->lineEdit_LotsNum1->text().toInt();

    int LotsNumPin = ui->lineEdit_LotsNum1Pin->text().toInt();
    int VolYu = ui->lineEdit_MinVol1YuZhi->text().toInt();
    int XianCangKai1;
    int XianCangPin1;

    //限仓重做， 只有两个限仓，就是 XianCangKai1 和 XianCangPin1
    XianCangKai1 = ui->lineEdit_31->text().toInt();
    XianCangPin1 = ui->lineEdit_32->text().toInt();
   


    XianCang1Zhisun = ui->lineEdit_119->text().toInt();
    
    double FuturePrice1Bid1 = ui->tableHQ_2->item(0,3)->text().toDouble();
    double FuturePrice2Ask1 = ui->tableHQ_2->item(1,5)->text().toDouble();
    double FuturePrice1Ask1 = ui->tableHQ_2->item(0,5)->text().toDouble(); //期货1的卖1
    double  FuturePrice2Bid1 = ui->tableHQ_2->item(1,3)->text().toDouble(); //期货2的买1


    int FuturePrice1Bid1Vol = ui->tableHQ_2->item(0, 4)->text().toDouble();
    int FuturePrice2Ask1Vol = ui->tableHQ_2->item(1, 6)->text().toDouble();
    int FuturePrice1Ask1Vol = ui->tableHQ_2->item(0, 6)->text().toDouble(); //
    int  FuturePrice2Bid1Vol = ui->tableHQ_2->item(1, 4)->text().toDouble(); //

   // int MinVol = min(FuturePrice1Bid1Vol, FuturePrice2Ask1Vol, FuturePrice1Ask1Vol, FuturePrice2Bid1Vol);
    int MinVol1 = min(FuturePrice1Bid1Vol, FuturePrice2Ask1Vol);
    int MinVol2 = min(FuturePrice1Ask1Vol, FuturePrice2Bid1Vol);
    int MinVol = min(MinVol1, MinVol2);
    //VolYu;  && MinVol > VolYu
    ui->lineEdit_MinVol1->setText(QString::asprintf("%d", MinVol));

    QString Name1 = ui->tableHQ_2->item(0, 0)->text();
    QString Name2 = ui->tableHQ_2->item(1, 0)->text();

    double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
    double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;

    UpperPrice = ui->lineEdit_7->text().toDouble();
    LowerPrice = ui->lineEdit_8->text().toDouble();

    UpperPriceZhiSun = ui->lineEdit_112->text().toDouble();
    LowerPriceZhiSun = ui->lineEdit_113->text().toDouble();
  
   


    ui->lineEdit_3->setText(QString::asprintf("%.1f", Gap1));
    ui->lineEdit_17->setText(QString::asprintf("%.1f", Gap2));

    ui->lineEdit_5->setText(Name1);  //Name1 就是期货品种1
    ui->lineEdit_6->setText(Name2);

    //顶边开仓 

    if (ui->radioButtonStart1->isChecked())
    {
      
        if (Gap1 > UpperPrice && cishu1kai < XianCangKai1 && MinVol > VolYu  )
        {

            QString dm1 = Name1;
            QString lx1P = "kk";  //开空
            int lots1 = LotsNum;
            
            //解决报单不规整的问题。 
      
            double  Wtprice1 =(round( FuturePrice1Bid1 *100)/100);
      
            QString dm2 = Name2;//开多。  
            QString lx2P = "kd";
            int lots2 = LotsNum;
            double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);

            ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1); 
            ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
            cishu1kai = cishu1kai + 1 ;  //开多后 + 1
 

               if (ui->RadioCheDanBuDan->isChecked())
               {
                   QTimer* timer2 = new QTimer;
                   connect(timer2, &QTimer::timeout, this, [&]() {


                       ui->pushButton_29->click();
                      

                       });
                   int  CDSeconds = ui->lineEdit_30->text().toInt();
                   timer2->setSingleShot(true);
                   timer2->start(CDSeconds);

               }

        }
    }

    //底边平仓 平今

    if (ui->radioButtonStartPingDown->isChecked())
    {
      
        if (Gap2 < LowerPrice && cishu1pin< XianCangPin1 && MinVol > VolYu)                      // 这里要用Gap2 
        {
            QString dm1 = Name1;
            QString lx1 = "pdj";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
            int lots1 = LotsNumPin;

           double Wtprice1 = (round(FuturePrice1Ask1*100)/100);

            QString dm2 = Name2;//
            QString lx2 = "pkj";
            int lots2 = LotsNumPin;

 


            double Wtprice2 =(round( FuturePrice2Bid1*100)/100);

            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
            cishu1pin = cishu1pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据


           
          

            if (ui->RadioCheDanBuDan->isChecked())
            {
                QTimer* timer2 = new QTimer;
                connect(timer2, &QTimer::timeout, this, [&]() {


                    ui->pushButton_29->click();
                    });
                int  CDSeconds = ui->lineEdit_30->text().toInt();
                timer2->setSingleShot(true);
                timer2->start(CDSeconds);
            }
        }

    }





    // 底边开仓

    if (ui->radioButtonStart2->isChecked())
    {
    
             if (Gap2 < LowerPrice  && cishu1kai < XianCangKai1 && MinVol > VolYu)
             {
                 QString dm1 = Name1;
                 QString lx1 = "kd";  // 
                 int lots1 = LotsNum;

                 
                double Wtprice1 = (round(FuturePrice1Ask1*100)/100);// 
                  QString dm2 = Name2;//
                 QString lx2 = "kk";
                 int lots2 = LotsNum;

  
                double Wtprice2 = (round( FuturePrice2Bid1 * 100)/100);

                 ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
                 ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);



                 cishu1kai = cishu1kai + 1 ;                            // 
                

                 if (ui->RadioCheDanBuDan->isChecked())
                 {
                     QTimer* timer2 = new QTimer;
                     connect(timer2, &QTimer::timeout, this, [&]() {


                         ui->pushButton_29->click();
                         });
                     int  CDSeconds = ui->lineEdit_30->text().toInt();
                     timer2->setSingleShot(true);
                     timer2->start(CDSeconds);
                 }
              }

    }


    // 顶边平仓

    if (ui->radioButtonStartPingUp->isChecked())
    {
   
        if (Gap1 > UpperPrice && cishu1pin < XianCangPin1 && MinVol > VolYu)
        {
            QString dm1 = Name1;
            QString lx1 = "pkj";  // 
            int lots1 = LotsNumPin;
             double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
            QString dm2 = Name2;//
            QString lx2 = "pdj";
            int lots2 = LotsNumPin;


            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);

            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);



            cishu1pin = cishu1pin + 1;                         // 
   
           

             if (ui->RadioCheDanBuDan->isChecked())
             {
                 QTimer* timer2 = new QTimer;
                 connect(timer2, &QTimer::timeout, this, [&]() {


                     ui->pushButton_29->click();
                     });
                 int  CDSeconds = ui->lineEdit_30->text().toInt();
                 timer2->setSingleShot(true);
                 timer2->start(CDSeconds);
             }


        }

    }
   //顶平昨1
      
    if (ui->DingPinZuo1->isChecked())
    {
       
        if (Gap1 > UpperPrice && cishu1pin < XianCangPin1 && MinVol > VolYu)
        {
            QString dm1 = Name1;


            QString lx1 = "pkz";  // 
            int lots1 = LotsNumPin;
            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
            QString dm2 = Name2;//
            QString lx2 = "pdz";
            int lots2 = LotsNumPin;
            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);



            cishu1pin = cishu1pin + 1;                            // 


          

          

            if (ui->RadioCheDanBuDan->isChecked())
            {
                QTimer* timer2 = new QTimer;
                connect(timer2, &QTimer::timeout, this, [&]() {


                    ui->pushButton_29->click();
                    });
                int  CDSeconds = ui->lineEdit_30->text().toInt();
                timer2->setSingleShot(true);
                timer2->start(CDSeconds);
            }


        }

    }





// 底边平昨
        if (ui->DiPinZuo1->isChecked())
        {
           if (Gap2 < LowerPrice && cishu1pin < XianCangPin1 && MinVol > VolYu)                      // 这里要用Gap2 
            {
                QString dm1 = Name1;
                QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
                int lots1 = LotsNumPin;
                double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
                QString dm2 = Name2;//
                QString lx2 = "pkz";
                int lots2 = LotsNumPin;
                double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);

                ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
                ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
                cishu1pin = cishu1pin + 1;                            // 
               

                  if (ui->RadioCheDanBuDan->isChecked())
                  {
                      QTimer* timer2 = new QTimer;
                      connect(timer2, &QTimer::timeout, this, [&]() {


                          ui->pushButton_29->click();
                          });
                      int  CDSeconds = ui->lineEdit_30->text().toInt();
                      timer2->setSingleShot(true);
                      timer2->start(CDSeconds);
                  }
            }

        }




       


        
   }


//
////行情二、品种4
//void MainWindow::on_pushButton_18_clicked()
//
//{
//    double UpperPrice;
//    double LowerPrice;
//    int StopSeconds;
//
//    //yq
//    double  UpperPriceZhiSun;
//    double  LowerPriceZhiSun;
//
//
//    XianCang4 = ui->lineEdit_37->text().toInt();
//    XianCangPin4 = ui->lineEdit_38->text().toInt();
//
//    StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 
//
//
//    int XianCangDuo4 = XianCang4;
//    int XianCangKong4 = XianCang4;
//    int XianCangDuoPin4 = XianCangPin4;
//    int XianCangKongPin4 = XianCangPin4;
//
//    double FuturePrice1Bid1 = ui->tableHQ_2->item(6, 3)->text().toDouble();
//    double FuturePrice2Ask1 = ui->tableHQ_2->item(7, 5)->text().toDouble();
//
//    double FuturePrice1Ask1 = ui->tableHQ_2->item(6, 5)->text().toDouble(); //期货1的卖1
//    double  FuturePrice2Bid1 = ui->tableHQ_2->item(7, 3)->text().toDouble(); //期货2的买1
//
//    QString Name1 = ui->tableHQ_2->item(6, 0)->text();
//    QString Name2 = ui->tableHQ_2->item(7, 0)->text();
//
//    double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
//    double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;
//
//    UpperPrice = ui->lineEdit_26->text().toDouble();
//    LowerPrice = ui->lineEdit_27->text().toDouble();
//
//    ui->lineEdit_29->setText(QString::asprintf("%.1f", Gap1));
//    ui->lineEdit_28->setText(QString::asprintf("%.1f", Gap2));
//
//    ui->lineEdit_18->setText(Name1);  //Name1 就是期货品种1
//    ui->lineEdit_19->setText(Name2);
//
//
//
//    //yq
//    XianCang4Zhisun = ui->qiangpinnum_4->text().toInt();
//
//    UpperPriceZhiSun = ui->uppernum_4->text().toDouble();
//    LowerPriceZhiSun = ui->downnum_4->text().toDouble();
//
//
//    //顶边开仓
//    if (ui->radioButtonStart1_3->isChecked())
//    {
//        if (Gap1 > UpperPrice && cishu7 < XianCangDuo4)
//        {
//
//            QString dm1 = Name1;
//            QString lx1P = "kk";  //开空
//            int lots1 = 1;
//
//            //解决报单不规整的问题。 
//            // 
//            double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
//            QString dm2 = Name2;//开多。  
//            QString lx2P = "kd";
//            int lots2 = 1;
//
//
//            double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//            ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
//            ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
//            cishu7 = cishu7 + 1;  //开多后 + 1
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//    } 
//
//
//    //底边平仓 
//    if (ui->radioButtonStartPingDown_3->isChecked())
//    {
//
//        if (Gap2 < LowerPrice && cishu7pin < XianCangDuoPin4)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//            int lots1 = 1;
//
//
//
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//            QString dm2 = Name2;//
//            QString lx2 = "pk";
//            int lots2 = 1;
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu7pin = cishu7pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//
//    }
//
//
//    // 底边开仓
//    if (ui->radioButtonStart2_2->isChecked())
//    {
//        if (Gap2 < LowerPrice && cishu8 < XianCang4)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "kd";  // 
//            int lots1 = 1;
//
//
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
//            QString dm2 = Name2;//
//            QString lx2 = "kk";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu8 = cishu8 + 1;                            // 
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//        }
//
//    }
//
//
//    // 顶边平仓
//    if (ui->radioButtonStartPingUp_2->isChecked())
//    {
//        if (Gap1 > UpperPrice && cishu8pin < XianCangKongPin4)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "pk";  // 
//            int lots1 = 1;
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//            QString dm2 = Name2;//
//            QString lx2 = "pd";
//            int lots2 = 1;
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu8pin = cishu8pin + 1;                         // 
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//        }
//
//    }
//   
//
//    //顶平昨1
//    if (ui->DingPinZuo1_2->isChecked())
//    {
//        if (Gap1 > UpperPrice && cishu8pin < XianCangKongPin4)
//        {
//            QString dm1 = Name1;
//
//
//            QString lx1 = "pkz";  // 
//            int lots1 = 1;
//
//
//
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//            QString dm2 = Name2;//
//            QString lx2 = "pdz";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//            cishu8pin = cishu8pin + 1;                            // 
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//
//
//        }
//
//    }
//
//
//    // 底边平昨
//    if (ui->DiPinZuo1_2->isChecked())
//    {
//        if (Gap2 < LowerPrice && cishu7pin < XianCangDuoPin4)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//            int lots1 = 1;
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//            QString dm2 = Name2;//
//            QString lx2 = "pkz";
//            int lots2 = 1;
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu7pin = cishu7pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//
//    }
//
//
//    //yq
//     // 顶止损平仓
//       //copy by 底边平仓 
//    if (ui->dingzhisunrbtn_4->isChecked())
//    {
//
//        if (Gap1 > UpperPriceZhiSun && cishu4Zhisun < XianCang4Zhisun)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//            int lots1 = 1;
//
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//            QString dm2 = Name2;//
//            QString lx2 = "pk";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu4Zhisun = cishu4Zhisun + 1;     // 
//
//
//
//            Sleep(StopSeconds);
//            //也加了撤单再补
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//
//    }
//
//
//    // 底止损平仓
// //copy by 顶边平仓 
//     // 顶边平仓
//
//    if (ui->dibianzhisunbtn_4->isChecked())
//    {
//
//        if (Gap2 < LowerPriceZhiSun && cishu4Zhisun < XianCang4Zhisun)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "pk";  // 
//            int lots1 = 1;
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//            QString dm2 = Name2;//
//            QString lx2 = "pd";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//
//
//            cishu4Zhisun = cishu4Zhisun + 1;                         // 
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//
//        }
//
//    }
//
//
//}
//
// //品种5
//void MainWindow::on_pushButton_20_clicked()
//
//   {
//       double UpperPrice;
//       double LowerPrice;
//       int StopSeconds;
//
//       //yq
//       double  UpperPriceZhiSun;
//       double  LowerPriceZhiSun;
//
//
//       XianCang5 = ui->lineEdit_52->text().toInt();
//       XianCangPin5 = ui->lineEdit_53->text().toInt();
//
//       StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 
//
//
//       int XianCangDuo5 = XianCang5;
//       int XianCangKong5 = XianCang5;
//       int XianCangDuoPin5 = XianCangPin5;
//       int XianCangKongPin5 = XianCangPin5;
//
//       double FuturePrice1Bid1 = ui->tableHQ_2->item(8, 3)->text().toDouble();
//       double FuturePrice2Ask1 = ui->tableHQ_2->item(9, 5)->text().toDouble();
//
//       double FuturePrice1Ask1 = ui->tableHQ_2->item(8, 5)->text().toDouble(); //期货1的卖1
//       double  FuturePrice2Bid1 = ui->tableHQ_2->item(9, 3)->text().toDouble(); //期货2的买1
//
//       QString Name1 = ui->tableHQ_2->item(8, 0)->text();
//       QString Name2 = ui->tableHQ_2->item(9, 0)->text();
//
//       double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
//       double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;
//
//       UpperPrice = ui->lineEdit_48->text().toDouble();
//       LowerPrice = ui->lineEdit_49->text().toDouble();
//
//       ui->lineEdit_51->setText(QString::asprintf("%.1f", Gap1));
//       ui->lineEdit_50->setText(QString::asprintf("%.1f", Gap2));
//
//       ui->lineEdit_39->setText(Name1);  //Name1 就是期货品种1
//       ui->lineEdit_47->setText(Name2);
//
//       //yq
//       XianCang5Zhisun = ui->qiangpinnum_5->text().toInt();
//
//       UpperPriceZhiSun = ui->uppernum_5->text().toDouble();
//       LowerPriceZhiSun = ui->downnum_5->text().toDouble();
//
//
//
//
//       if (ui->radioButtonStart1_5->isChecked())
//       {
//           if (Gap1 > UpperPrice && cishu9 < XianCangDuo5)
//           {
//
//               QString dm1 = Name1;
//               QString lx1P = "kk";  //开空
//               int lots1 = 1;
//
//               //解决报单不规整的问题。 
//               // 
//               double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
//               QString dm2 = Name2;//开多。  
//               QString lx2P = "kd";
//               int lots2 = 1;
//
//
//               double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//               ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
//               ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
//               cishu9 = cishu9 + 1;  //开多后 + 1
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//       }
//
//
//       //底边平仓 
//       if (ui->radioButtonStartPingDown_5->isChecked())
//       {
//
//           if (Gap2 < LowerPrice && cishu9pin < XianCangDuoPin5)                      // 这里要用Gap2 
//           {
//
//               QString dm1 = Name1;
//               QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//               int lots1 = 1;
//
//
//
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//               QString dm2 = Name2;//
//               QString lx2 = "pk";
//               int lots2 = 1;
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu9pin = cishu9pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//
//       }
//
//
//       // 底边开仓
//       if (ui->radioButtonStart2_5->isChecked())
//       {
//           if (Gap2 < LowerPrice && cishu10 < XianCang5)
//           {
//               QString dm1 = Name1;
//               QString lx1 = "kd";  // 
//               int lots1 = 1;
//
//
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
//               QString dm2 = Name2;//
//               QString lx2 = "kk";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu10 = cishu10 + 1;                            // 
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//           }
//
//       }
//
//
//       // 顶边平仓
//       if (ui->radioButtonStartPingUp_11->isChecked())
//       {
//           if (Gap1 > UpperPrice && cishu10pin < XianCangKongPin5)
//           {
//               QString dm1 = Name1;
//               QString lx1 = "pk";  // 
//               int lots1 = 1;
//               double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//               QString dm2 = Name2;//
//               QString lx2 = "pd";
//               int lots2 = 1;
//               double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu10pin = cishu10pin + 1;                         // 
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//           }
//
//       }
//       
//       
//       //顶平昨1
//       if (ui->radioButtonStartPingUp_12->isChecked())
//       {
//           if (Gap1 > UpperPrice && cishu10pin < XianCangKongPin5)
//           {
//               QString dm1 = Name1;
//
//
//               QString lx1 = "pkz";  // 
//               int lots1 = 1;
//
//
//
//               double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//               QString dm2 = Name2;//
//               QString lx2 = "pdz";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//               cishu10pin = cishu10pin + 1;                            // 
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//
//
//           }
//
//       }
//
//
//
//       // 底边平昨
//       if (ui->radioButtonStartPingUp_13->isChecked())
//       {
//           if (Gap2 < LowerPrice && cishu9pin < XianCangDuoPin5)                      // 这里要用Gap2 
//           {
//
//               QString dm1 = Name1;
//               QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//               int lots1 = 1;
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//               QString dm2 = Name2;//
//               QString lx2 = "pkz";
//               int lots2 = 1;
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu9pin = cishu9pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//
//       }
//
//
//
//       // 顶止损平仓
//    //copy by 底边平仓 
//       if (ui->dingzhisunrbtn_5->isChecked())
//       {
//
//           if (Gap1 > UpperPriceZhiSun && cishu5Zhisun < XianCang5Zhisun)                      // 这里要用Gap2 
//           {
//
//               QString dm1 = Name1;
//               QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//               int lots1 = 1;
//
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//               QString dm2 = Name2;//
//               QString lx2 = "pk";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu5Zhisun = cishu5Zhisun + 1;     // 
//
//
//
//               Sleep(StopSeconds);
//               //也加了撤单再补
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//
//       }
//
//
//       // 底止损平仓
//    //copy by 顶边平仓 
//        // 顶边平仓
//
//       if (ui->dibianzhisunbtn_5->isChecked())
//       {
//
//           if (Gap2 < LowerPriceZhiSun && cishu5Zhisun < XianCang5Zhisun)
//           {
//               QString dm1 = Name1;
//               QString lx1 = "pk";  // 
//               int lots1 = 1;
//               double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//               QString dm2 = Name2;//
//               QString lx2 = "pd";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//
//
//               cishu5Zhisun = cishu5Zhisun + 1;                         // 
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//
//           }
//
//       }
//
//
//   } 
//
// //6
//void MainWindow::on_pushButton_21_clicked()
//{
//           double UpperPrice;
//           double LowerPrice;
//           int StopSeconds;
//
//           //yq
//           double  UpperPriceZhiSun;
//           double  LowerPriceZhiSun;
//
//           XianCang4 = ui->lineEdit_60->text().toInt();
//           XianCangPin4 = ui->lineEdit_61->text().toInt();
//
//           StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 
//
//
//           int XianCangDuo6 = XianCang6;
//           int XianCangKong6 = XianCang6;
//           int XianCangDuoPin6 = XianCangPin6;
//           int XianCangKongPin6 = XianCangPin6;
//
//           double FuturePrice1Bid1 = ui->tableHQ_2->item(10, 3)->text().toDouble();
//           double FuturePrice2Ask1 = ui->tableHQ_2->item(11, 5)->text().toDouble();
//
//           double FuturePrice1Ask1 = ui->tableHQ_2->item(10, 5)->text().toDouble(); //期货1的卖1
//           double  FuturePrice2Bid1 = ui->tableHQ_2->item(11, 3)->text().toDouble(); //期货2的买1
//
//           QString Name1 = ui->tableHQ_2->item(10, 0)->text();
//           QString Name2 = ui->tableHQ_2->item(11, 0)->text();
//
//           double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
//           double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;
//
//           UpperPrice = ui->lineEdit_56->text().toDouble();
//           LowerPrice = ui->lineEdit_57->text().toDouble();
//
//           ui->lineEdit_58->setText(QString::asprintf("%.1f", Gap1));
//           ui->lineEdit_59->setText(QString::asprintf("%.1f", Gap2));
//
//           ui->lineEdit_54->setText(Name1);  //Name1 就是期货品种1
//           ui->lineEdit_55->setText(Name2);
//
//           //yq
//           XianCang6Zhisun = ui->qiangpinnum_6->text().toInt();
//
//           UpperPriceZhiSun = ui->uppernum_6->text().toDouble();
//           LowerPriceZhiSun = ui->downnum_6->text().toDouble();
//
//
//
//
//           if (ui->radioButtonStart1_6->isChecked())
//           {
//               if (Gap1 > UpperPrice && cishu11 < XianCangDuo6)
//               {
//
//                   QString dm1 = Name1;
//                   QString lx1P = "kk";  //开空
//                   int lots1 = 1;
//
//                   //解决报单不规整的问题。 
//                   // 
//                   double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
//                   QString dm2 = Name2;//开多。  
//                   QString lx2P = "kd";
//                   int lots2 = 1;
//
//
//                   double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//                   ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
//                   ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
//                   cishu11 = cishu11 + 1;  //开多后 + 1
//
//                   Sleep(StopSeconds);
//
//                   if (ui->RadioCheDanBuDan->isChecked())
//                   {
//                       QTimer* timer2 = new QTimer;
//                       connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                           ui->pushButton_29->click();
//                           });
//                       int  CDSeconds = ui->lineEdit_30->text().toInt();
//                       timer2->setSingleShot(true);
//                       timer2->start(CDSeconds);
//                   }
//               }
//           }
//
//           //底边平仓 
//
//           if (ui->radioButtonStartPingDown_6->isChecked())
//           {
//
//               if (Gap2 < LowerPrice && cishu11pin < XianCangDuoPin6)                      // 这里要用Gap2 
//               {
//
//                   QString dm1 = Name1;
//                   QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//                   int lots1 = 1;
//
//
//
//                   double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//                   QString dm2 = Name2;//
//                   QString lx2 = "pk";
//                   int lots2 = 1;
//
//                   double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//                   ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                   ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                   cishu11pin = cishu11pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//                   Sleep(StopSeconds);
//
//                   if (ui->RadioCheDanBuDan->isChecked())
//                   {
//                       QTimer* timer2 = new QTimer;
//                       connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                           ui->pushButton_29->click();
//                           });
//                       int  CDSeconds = ui->lineEdit_30->text().toInt();
//                       timer2->setSingleShot(true);
//                       timer2->start(CDSeconds);
//                   }
//               }
//
//           }
//
//
//
//           // 底边开仓
//           if (ui->radioButtonStart2_7->isChecked())
//           {
//               if (Gap2 < LowerPrice && cishu12 < XianCang6)
//               {
//                   QString dm1 = Name1;
//                   QString lx1 = "kd";  // 
//                   int lots1 = 1;
//
//
//                   double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
//                   QString dm2 = Name2;//
//                   QString lx2 = "kk";
//                   int lots2 = 1;
//
//
//                   double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//                   ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                   ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                   cishu12 = cishu12 + 1;                            // 
//
//                   Sleep(StopSeconds);
//
//                   if (ui->RadioCheDanBuDan->isChecked())
//                   {
//                       QTimer* timer2 = new QTimer;
//                       connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                           ui->pushButton_29->click();
//                           });
//                       int  CDSeconds = ui->lineEdit_30->text().toInt();
//                       timer2->setSingleShot(true);
//                       timer2->start(CDSeconds);
//                   }
//
//               }
//
//           }
//
//
//           // 顶边平仓
//           if (ui->radioButtonStartPingUp_14->isChecked())
//           {
//               if (Gap1 > UpperPrice && cishu12pin < XianCangKongPin6)
//               {
//                   QString dm1 = Name1;
//                   QString lx1 = "pk";  // 
//                   int lots1 = 1;
//                   double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//                   QString dm2 = Name2;//
//                   QString lx2 = "pd";
//                   int lots2 = 1;
//                   double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//                   ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                   ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                   cishu12pin = cishu12pin + 1;                         // 
//
//                   Sleep(StopSeconds);
//
//                   if (ui->RadioCheDanBuDan->isChecked())
//                   {
//                       QTimer* timer2 = new QTimer;
//                       connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                           ui->pushButton_29->click();
//                           });
//                       int  CDSeconds = ui->lineEdit_30->text().toInt();
//                       timer2->setSingleShot(true);
//                       timer2->start(CDSeconds);
//                   }
//
//               }
//
//           }
//           
//           
//           //顶平昨1
//           if (ui->radioButtonStartPingUp_15->isChecked())
//           {
//               if (Gap1 > UpperPrice && cishu12pin < XianCangKongPin6)
//               {
//                   QString dm1 = Name1;
//
//
//                   QString lx1 = "pkz";  // 
//                   int lots1 = 1;
//
//
//
//                   double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//                   QString dm2 = Name2;//
//                   QString lx2 = "pdz";
//                   int lots2 = 1;
//
//
//                   double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//                   ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                   ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//                   cishu12pin = cishu12pin + 1;                            // 
//                   Sleep(StopSeconds);
//
//                   if (ui->RadioCheDanBuDan->isChecked())
//                   {
//                       QTimer* timer2 = new QTimer;
//                       connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                           ui->pushButton_29->click();
//                           });
//                       int  CDSeconds = ui->lineEdit_30->text().toInt();
//                       timer2->setSingleShot(true);
//                       timer2->start(CDSeconds);
//                   }
//
//
//
//               }
//
//           }
//
//
//           // 底边平昨
//           if (ui->radioButtonStartPingUp_16->isChecked())
//           {
//               if (Gap2 < LowerPrice && cishu11pin < XianCangDuoPin6)                      // 这里要用Gap2 
//               {
//
//                   QString dm1 = Name1;
//                   QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//                   int lots1 = 1;
//                   double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//                   QString dm2 = Name2;//
//                   QString lx2 = "pkz";
//                   int lots2 = 1;
//
//                   double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//                   ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                   ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                   cishu11pin = cishu11pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//                   Sleep(StopSeconds);
//
//                   if (ui->RadioCheDanBuDan->isChecked())
//                   {
//                       QTimer* timer2 = new QTimer;
//                       connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                           ui->pushButton_29->click();
//                           });
//                       int  CDSeconds = ui->lineEdit_30->text().toInt();
//                       timer2->setSingleShot(true);
//                       timer2->start(CDSeconds);
//                   }
//               }
//
//           }
//
//
//           // 顶止损平仓
//      //copy by 底边平仓 
//           if (ui->dingzhisunrbtn_6->isChecked())
//           {
//
//               if (Gap1 > UpperPriceZhiSun && cishu6Zhisun < XianCang6Zhisun)                      // 这里要用Gap2 
//               {
//
//                   QString dm1 = Name1;
//                   QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//                   int lots1 = 1;
//
//                   double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//                   QString dm2 = Name2;//
//                   QString lx2 = "pk";
//                   int lots2 = 1;
//
//
//                   double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//                   ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                   ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                   cishu6Zhisun = cishu6Zhisun + 1;     // 
//
//
//
//                   Sleep(StopSeconds);
//                   //也加了撤单再补
//                   if (ui->RadioCheDanBuDan->isChecked())
//                   {
//                       QTimer* timer2 = new QTimer;
//                       connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                           ui->pushButton_29->click();
//                           });
//                       int  CDSeconds = ui->lineEdit_30->text().toInt();
//                       timer2->setSingleShot(true);
//                       timer2->start(CDSeconds);
//                   }
//               }
//
//           }
//
//
//           // 底止损平仓
//        //copy by 顶边平仓 
//            // 顶边平仓
//
//           if (ui->dibianzhisunbtn_6->isChecked())
//           {
//
//               if (Gap2 < LowerPriceZhiSun && cishu6Zhisun < XianCang6Zhisun)
//               {
//                   QString dm1 = Name1;
//                   QString lx1 = "pk";  // 
//                   int lots1 = 1;
//                   double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//                   QString dm2 = Name2;//
//                   QString lx2 = "pd";
//                   int lots2 = 1;
//
//
//                   double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//                   ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                   ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//
//
//                   cishu6Zhisun = cishu6Zhisun + 1;                         // 
//
//                   Sleep(StopSeconds);
//
//                   if (ui->RadioCheDanBuDan->isChecked())
//                   {
//                       QTimer* timer2 = new QTimer;
//                       connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                           ui->pushButton_29->click();
//                           });
//                       int  CDSeconds = ui->lineEdit_30->text().toInt();
//                       timer2->setSingleShot(true);
//                       timer2->start(CDSeconds);
//                   }
//
//
//               }
//
//           }
//
//
//       }
//

//
////行情三 品种7
// void MainWindow::on_pushButton_22_clicked()
//  {
//          double UpperPrice;
//          double LowerPrice;
//          int StopSeconds;
//
//          //yq
//          double  UpperPriceZhiSun;
//          double  LowerPriceZhiSun;
//
//
//
//          XianCang7 = ui->lineEdit_68->text().toInt();
//          XianCangPin7 = ui->lineEdit_69->text().toInt();
//
//          StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 
//
//
//          int XianCangDuo7 = XianCang7;
//          int XianCangKong7 = XianCang7;
//          int XianCangDuoPin7 = XianCangPin7;
//          int XianCangKongPin7 = XianCangPin7;
//
//          double FuturePrice1Bid1 = ui->tableHQ_2->item(12, 3)->text().toDouble();
//
//          double FuturePrice2Ask1 = ui->tableHQ_2->item(13, 5)->text().toDouble();
//
//          double FuturePrice1Ask1 = ui->tableHQ_2->item(12, 5)->text().toDouble(); //期货1的卖1
//          double  FuturePrice2Bid1 = ui->tableHQ_2->item(13, 3)->text().toDouble(); //期货2的买1
//
//          QString Name1 = ui->tableHQ_2->item(12, 0)->text();
//          QString Name2 = ui->tableHQ_2->item(13, 0)->text();
//
//          double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
//          double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;
//
//          UpperPrice = ui->lineEdit_64->text().toDouble();
//          LowerPrice = ui->lineEdit_65->text().toDouble();
//
//          ui->lineEdit_67->setText(QString::asprintf("%.1f", Gap1));
//          ui->lineEdit_66->setText(QString::asprintf("%.1f", Gap2));
//
//          ui->lineEdit_62->setText(Name1);  //Name1 就是期货品种1
//          ui->lineEdit_63->setText(Name2);
//
//          //yq
//          XianCang7Zhisun = ui->qiangpinnum_7->text().toInt();
//
//          UpperPriceZhiSun = ui->uppernum_7->text().toDouble();
//          LowerPriceZhiSun = ui->downnum_7->text().toDouble();
//
//
//
//
//          if (ui->radioButtonStart1_7->isChecked())
//          {
//              if (Gap1 > UpperPrice && cishu13 < XianCangDuo7)
//              {
//                  QString dm1 = Name1;
//                  QString lx1P = "kk";  //开空
//                  int lots1 = 1;
//
//                  //解决报单不规整的问题。 
//                  // 
//                  double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
//                  QString dm2 = Name2;//开多。  
//                  QString lx2P = "kd";
//                  int lots2 = 1;
//
//
//                  double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//                  ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
//                  ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
//                  cishu13 = cishu13 + 1;  //开多后 + 1
//
//                  Sleep(StopSeconds);
//
//                  if (ui->RadioCheDanBuDan->isChecked())
//                   {
//                      QTimer* timer2 = new QTimer;
//                      connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                           ui->pushButton_29->click();
//                           });
//                      int  CDSeconds = ui->lineEdit_30->text().toInt();
//                      timer2->setSingleShot(true);
//                      timer2->start(CDSeconds);
//                   }
//               }
//           }
//
//                     //底边平仓 
//
//          if (ui->radioButtonStartPingDown_72->isChecked())
//           {
//              if (Gap2 < LowerPrice && cishu13pin < XianCangDuoPin7)                      // 这里要用Gap2
//              {
//                  QString dm1 = Name1;
//                  QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//                  int lots1 = 1;
//
//
//
//                  double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//                  QString dm2 = Name2;//
//                  QString lx2 = "pk";
//                  int lots2 = 1;
//
//                  double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//                  ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                  ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                  cishu13pin = cishu13pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//                  Sleep(StopSeconds);
//
//                  if (ui->RadioCheDanBuDan->isChecked())
//                  {
//                      QTimer* timer2 = new QTimer;
//                      connect(timer2, &QTimer::timeout, this, [&]() {
//                          
//                          
//                          ui->pushButton_29->click();
//                          });
//                       int  CDSeconds = ui->lineEdit_30->text().toInt();
//                       timer2->setSingleShot(true);
//                       timer2->start(CDSeconds);
//                   }
//               }
//
//           }
//
//          // 底边开仓
//
//          if (ui->radioButtonStart2_8->isChecked())
//          {
//              if (Gap2 < LowerPrice && cishu14 < XianCang7)
//              {
//                  QString dm1 = Name1;
//                  QString lx1 = "kd";  // 
//                  int lots1 = 1;
//
//
//                  double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
//                  QString dm2 = Name2;//
//                  QString lx2 = "kk";
//                  int lots2 = 1;
//
//
//                  double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//                  ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                  ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                  cishu14 = cishu14 + 1;                            // 
//
//                  Sleep(StopSeconds);
//
//                  if (ui->RadioCheDanBuDan->isChecked())
//                  {
//                      QTimer* timer2 = new QTimer;
//                      connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                          ui->pushButton_29->click();
//                          });
//                      int  CDSeconds = ui->lineEdit_30->text().toInt();
//                      timer2->setSingleShot(true);
//                      timer2->start(CDSeconds);
//                  }
//
//              }
//
//          }
//
//          // 顶边平仓
//          if (ui->radioButtonStartPingUp_3->isChecked())
//          {
//              if (Gap1 > UpperPrice && cishu14pin < XianCangKongPin7)
//              {
//                  QString dm1 = Name1;
//                  QString lx1 = "pk";  // 
//                  int lots1 = 1;
//                  double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//                  QString dm2 = Name2;//
//                  QString lx2 = "pd";
//                  int lots2 = 1;
//                  double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//                  ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                  ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                  cishu14pin = cishu14pin + 1;                         // 
//
//                  Sleep(StopSeconds);
//
//                  if (ui->RadioCheDanBuDan->isChecked())
//                  {
//                      QTimer* timer2 = new QTimer;
//                      connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                          ui->pushButton_29->click();
//                          });
//                      int  CDSeconds = ui->lineEdit_30->text().toInt();
//                      timer2->setSingleShot(true);
//                      timer2->start(CDSeconds);
//                  }
//
//              }
//
//          }
//          //顶平昨1
//
//          if (ui->DingPinZuo1_3->isChecked())
//          {
//              if (Gap1 > UpperPrice && cishu14pin < XianCangKongPin7)
//              {
//                  QString dm1 = Name1;
//
//
//                  QString lx1 = "pkz";  // 
//                  int lots1 = 1;
//
//
//
//                  double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//                  QString dm2 = Name2;//
//                  QString lx2 = "pdz";
//                  int lots2 = 1;
//
//
//                  double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//                  ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                  ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//                  cishu14pin = cishu14pin + 1;                            // 
//                  Sleep(StopSeconds);
//
//                  if (ui->RadioCheDanBuDan->isChecked())
//                  {
//                      QTimer* timer2 = new QTimer;
//                      connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                          ui->pushButton_29->click();
//                          });
//                      int  CDSeconds = ui->lineEdit_30->text().toInt();
//                      timer2->setSingleShot(true);
//                      timer2->start(CDSeconds);
//                  }
//
//
//
//              }
//
//          }
//
//
//
//
//
//          // 底边平昨
//          if (ui->DiPinZuo1_3->isChecked())
//          {
//              if (Gap2 < LowerPrice && cishu13pin < XianCangDuoPin7)                      // 这里要用Gap2 
//              {
//
//                  QString dm1 = Name1;
//                  QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//                  int lots1 = 1;
//                  double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//                  QString dm2 = Name2;//
//                  QString lx2 = "pkz";
//                  int lots2 = 1;
//
//                  double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//                  ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                  ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                  cishu13pin = cishu13pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//                  Sleep(StopSeconds);
//
//                  if (ui->RadioCheDanBuDan->isChecked())
//                  {
//                      QTimer* timer2 = new QTimer;
//                      connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                          ui->pushButton_29->click();
//                          });
//                      int  CDSeconds = ui->lineEdit_30->text().toInt();
//                      timer2->setSingleShot(true);
//                      timer2->start(CDSeconds);
//                  }
//              }
//
//          }
//
//
//
//
//          // 顶止损平仓
//            //copy by 底边平仓 
//          if (ui->dingzhisunrbtn_7->isChecked())
//          {
//
//              if (Gap1 > UpperPriceZhiSun && cishu7Zhisun < XianCang7Zhisun)                      // 这里要用Gap2 
//              {
//
//                  QString dm1 = Name1;
//                  QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//                  int lots1 = 1;
//
//                  double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//                  QString dm2 = Name2;//
//                  QString lx2 = "pk";
//                  int lots2 = 1;
//
//
//                  double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//                  ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                  ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//                  cishu7Zhisun = cishu7Zhisun + 1;     // 
//
//
//
//                  Sleep(StopSeconds);
//                  //也加了撤单再补
//                  if (ui->RadioCheDanBuDan->isChecked())
//                  {
//                      QTimer* timer2 = new QTimer;
//                      connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                          ui->pushButton_29->click();
//                          });
//                      int  CDSeconds = ui->lineEdit_30->text().toInt();
//                      timer2->setSingleShot(true);
//                      timer2->start(CDSeconds);
//                  }
//              }
//
//          }
//
//
//          // 底止损平仓
//       //copy by 顶边平仓 
//           // 顶边平仓
//
//          if (ui->dibianzhisunbtn_7->isChecked())
//          {
//
//              if (Gap2 < LowerPriceZhiSun && cishu7Zhisun < XianCang7Zhisun)
//              {
//                  QString dm1 = Name1;
//                  QString lx1 = "pk";  // 
//                  int lots1 = 1;
//                  double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//                  QString dm2 = Name2;//
//                  QString lx2 = "pd";
//                  int lots2 = 1;
//
//
//                  double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//                  ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//                  ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//
//
//                  cishu7Zhisun = cishu7Zhisun + 1;                         // 
//
//                  Sleep(StopSeconds);
//
//                  if (ui->RadioCheDanBuDan->isChecked())
//                  {
//                      QTimer* timer2 = new QTimer;
//                      connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                          ui->pushButton_29->click();
//                          });
//                      int  CDSeconds = ui->lineEdit_30->text().toInt();
//                      timer2->setSingleShot(true);
//                      timer2->start(CDSeconds);
//                  }
//
//
//              }
//
//          }
//
//
//   }
//
//
//
////8
//void MainWindow::on_pushButton_23_clicked()
//{
//    double UpperPrice;
//    double LowerPrice;
//    int StopSeconds;
//
//    //yq
//    double  UpperPriceZhiSun;
//    double  LowerPriceZhiSun;
//
//
//    XianCang8 = ui->lineEdit_76->text().toInt();
//    XianCangPin8 = ui->lineEdit_77->text().toInt();
//
//    StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 
//
//
//    int XianCangDuo8 = XianCang8;
//    int XianCangKong8 = XianCang8;
//    int XianCangDuoPin8 = XianCangPin8;
//    int XianCangKongPin8 = XianCangPin8;
//
//    double FuturePrice1Bid1 = ui->tableHQ_2->item(14, 3)->text().toDouble();
//    double FuturePrice2Ask1 = ui->tableHQ_2->item(15, 5)->text().toDouble();
//
//    double FuturePrice1Ask1 = ui->tableHQ_2->item(14, 5)->text().toDouble(); //期货1的卖1
//    double  FuturePrice2Bid1 = ui->tableHQ_2->item(15, 3)->text().toDouble(); //期货2的买1
//
//    QString Name1 = ui->tableHQ_2->item(14, 0)->text();
//    QString Name2 = ui->tableHQ_2->item(15, 0)->text();
//
//    double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
//    double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;
//
//    UpperPrice = ui->lineEdit_72->text().toDouble();
//    LowerPrice = ui->lineEdit_73->text().toDouble();
//
//    ui->lineEdit_75->setText(QString::asprintf("%.1f", Gap1));
//    ui->lineEdit_74->setText(QString::asprintf("%.1f", Gap2));
//
//    ui->lineEdit_70->setText(Name1);  //Name1 就是期货品种1
//    ui->lineEdit_71->setText(Name2);
//
//    //yq
//    XianCang8Zhisun = ui->qiangpinnum_8->text().toInt();
//
//    UpperPriceZhiSun = ui->uppernum_8->text().toDouble();
//    LowerPriceZhiSun = ui->downnum_8->text().toDouble();
//
//
//
//    if (ui->radioButtonStart1_8->isChecked())
//    {
//        if (Gap1 > UpperPrice && cishu15 < XianCangDuo8)
//        {
//
//            QString dm1 = Name1;
//            QString lx1P = "kk";  //开空
//            int lots1 = 1;
//
//            //解决报单不规整的问题。 
//            // 
//            double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
//            QString dm2 = Name2;//开多。  
//            QString lx2P = "kd";
//            int lots2 = 1;
//
//
//            double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//            ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
//            ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
//            cishu15 = cishu15 + 1;  //开多后 + 1
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//    }
//
//    //底边平仓 
//
//    if (ui->radioButtonStartPingDown_8->isChecked())
//    {
//
//        if (Gap2 < LowerPrice && cishu15pin < XianCangDuoPin8)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//            int lots1 = 1;
//
//
//
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//            QString dm2 = Name2;//
//            QString lx2 = "pk";
//            int lots2 = 1;
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu15pin = cishu15pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//
//    }
//
//
//
//
//
//    // 底边开仓
//
//    if (ui->radioButtonStart2_9->isChecked())
//    {
//        if (Gap2 < LowerPrice && cishu16 < XianCang8)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "kd";  // 
//            int lots1 = 1;
//
//
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
//            QString dm2 = Name2;//
//            QString lx2 = "kk";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu16 = cishu16 + 1;                            // 
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//        }
//
//    }
//
//    // 顶边平仓
//    if (ui->radioButtonStartPingUp_4->isChecked())
//    {
//        if (Gap1 > UpperPrice && cishu16pin < XianCangKongPin8)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "pk";  // 
//            int lots1 = 1;
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//            QString dm2 = Name2;//
//            QString lx2 = "pd";
//            int lots2 = 1;
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu16pin = cishu16pin + 1;                         // 
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//        }
//
//    }
//    //顶平昨1
//
//    if (ui->DingPinZuo1_4->isChecked())
//    {
//        if (Gap1 > UpperPrice && cishu16pin < XianCangKongPin8)
//        {
//            QString dm1 = Name1;
//
//
//            QString lx1 = "pkz";  // 
//            int lots1 = 1;
//
//
//
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//            QString dm2 = Name2;//
//            QString lx2 = "pdz";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//            cishu16pin = cishu16pin + 1;                            // 
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//
//
//        }
//
//    }
//
//
//
//
//
//    // 底边平昨
//    if (ui->DiPinZuo1_4->isChecked())
//    {
//        if (Gap2 < LowerPrice && cishu15pin < XianCangDuoPin8)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//            int lots1 = 1;
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//            QString dm2 = Name2;//
//            QString lx2 = "pkz";
//            int lots2 = 1;
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu15pin = cishu15pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//
//    }
//
//
//    // 顶止损平仓
//     //copy by 底边平仓 
//    if (ui->dingzhisunrbtn_8->isChecked())
//    {
//
//        if (Gap1 > UpperPriceZhiSun && cishu8Zhisun < XianCang8Zhisun)                      // 这里要用Gap2 
//        {
//
//            QString dm1 = Name1;
//            QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//            int lots1 = 1;
//
//            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//            QString dm2 = Name2;//
//            QString lx2 = "pk";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//            cishu8Zhisun = cishu8Zhisun + 1;     // 
//
//
//
//            Sleep(StopSeconds);
//            //也加了撤单再补
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//        }
//
//    }
//
//
//    // 底止损平仓
// //copy by 顶边平仓 
//     // 顶边平仓
//
//    if (ui->dibianzhisunbtn_8->isChecked())
//    {
//
//        if (Gap2 < LowerPriceZhiSun && cishu8Zhisun < XianCang8Zhisun)
//        {
//            QString dm1 = Name1;
//            QString lx1 = "pk";  // 
//            int lots1 = 1;
//            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//            QString dm2 = Name2;//
//            QString lx2 = "pd";
//            int lots2 = 1;
//
//
//            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//
//
//            cishu8Zhisun = cishu8Zhisun + 1;                         // 
//
//            Sleep(StopSeconds);
//
//            if (ui->RadioCheDanBuDan->isChecked())
//            {
//                QTimer* timer2 = new QTimer;
//                connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                    ui->pushButton_29->click();
//                    });
//                int  CDSeconds = ui->lineEdit_30->text().toInt();
//                timer2->setSingleShot(true);
//                timer2->start(CDSeconds);
//            }
//
//
//        }
//
//    }
//
//}
//
//
////9
//void MainWindow::on_pushButton_24_clicked()
//
//   {
//       double UpperPrice;
//       double LowerPrice;
//       int StopSeconds;
//
//       //yq
//       double  UpperPriceZhiSun;
//       double  LowerPriceZhiSun;
//
//
//
//       XianCang4 = ui->lineEdit_84->text().toInt();
//       XianCangPin4 = ui->lineEdit_85->text().toInt();
//
//       StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 
//
//
//       int XianCangDuo9 = XianCang9;
//       int XianCangKong9 = XianCang9;
//       int XianCangDuoPin9 = XianCangPin9;
//       int XianCangKongPin9 = XianCangPin9;
//
//       double FuturePrice1Bid1 = ui->tableHQ_2->item(16, 3)->text().toDouble();
//       double FuturePrice2Ask1 = ui->tableHQ_2->item(17, 5)->text().toDouble();
//
//       double FuturePrice1Ask1 = ui->tableHQ_2->item(16, 5)->text().toDouble(); //期货1的卖1
//       double  FuturePrice2Bid1 = ui->tableHQ_2->item(17, 3)->text().toDouble(); //期货2的买1
//
//       QString Name1 = ui->tableHQ_2->item(16, 0)->text();
//       QString Name2 = ui->tableHQ_2->item(17, 0)->text();
//
//       double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
//       double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;
//
//       UpperPrice = ui->lineEdit_80->text().toDouble();
//       LowerPrice = ui->lineEdit_81->text().toDouble();
//
//       ui->lineEdit_83->setText(QString::asprintf("%.1f", Gap1));
//       ui->lineEdit_82->setText(QString::asprintf("%.1f", Gap2));
//
//       ui->lineEdit_78->setText(Name1);  //Name1 就是期货品种1
//       ui->lineEdit_79->setText(Name2);
//
//       //yq
//       XianCang9Zhisun = ui->qiangpinnum_9->text().toInt();
//
//       UpperPriceZhiSun = ui->uppernum_9->text().toDouble();
//       LowerPriceZhiSun = ui->downnum_9->text().toDouble();
//
//
//
//
//       if (ui->radioButtonStart1_9->isChecked())
//       {
//           if (Gap1 > UpperPrice && cishu17 < XianCangDuo9)
//           {
//
//               QString dm1 = Name1;
//               QString lx1P = "kk";  //开空
//               int lots1 = 1;
//
//               //解决报单不规整的问题。 
//               // 
//               double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
//               QString dm2 = Name2;//开多。  
//               QString lx2P = "kd";
//               int lots2 = 1;
//
//
//               double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//               ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
//               ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
//               cishu17 = cishu17 + 1;  //开多后 + 1
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//       }
//
//       //底边平仓 
//
//       if (ui->radioButtonStartPingDown_9->isChecked())
//       {
//
//           if (Gap2 < LowerPrice && cishu17pin < XianCangDuoPin9)                      // 这里要用Gap2 
//           {
//
//               QString dm1 = Name1;
//               QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//               int lots1 = 1;
//
//
//
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//               QString dm2 = Name2;//
//               QString lx2 = "pk";
//               int lots2 = 1;
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu17pin = cishu17pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//
//       }
//
//
//
//
//
//       // 底边开仓
//
//       if (ui->radioButtonStart2_10->isChecked())
//       {
//           if (Gap2 < LowerPrice && cishu18 < XianCang9)
//           {
//               QString dm1 = Name1;
//               QString lx1 = "kd";  // 
//               int lots1 = 1;
//
//
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
//               QString dm2 = Name2;//
//               QString lx2 = "kk";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu18 = cishu18 + 1;                            // 
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//           }
//
//       }
//
//       // 顶边平仓
//       if (ui->radioButtonStartPingUp_17->isChecked())
//       {
//           if (Gap1 > UpperPrice && cishu18pin < XianCangKongPin9)
//           {
//               QString dm1 = Name1;
//               QString lx1 = "pk";  // 
//               int lots1 = 1;
//               double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//               QString dm2 = Name2;//
//               QString lx2 = "pd";
//               int lots2 = 1;
//               double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu18pin = cishu18pin + 1;                         // 
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//           }
//
//       }
//       //顶平昨1
//
//       if (ui->DingPinZuo1_5->isChecked())
//       {
//           if (Gap1 > UpperPrice && cishu18pin < XianCangKongPin9)
//           {
//               QString dm1 = Name1;
//
//
//               QString lx1 = "pkz";  // 
//               int lots1 = 1;
//
//
//
//               double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//               QString dm2 = Name2;//
//               QString lx2 = "pdz";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//               cishu18pin = cishu18pin + 1;                            // 
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//
//
//           }
//
//       }
//
//
//
//
//
//       // 底边平昨
//       if (ui->DiPinZuo1_5->isChecked())
//       {
//           if (Gap2 < LowerPrice && cishu17pin < XianCangDuoPin9)                      // 这里要用Gap2 
//           {
//
//               QString dm1 = Name1;
//               QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//               int lots1 = 1;
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//               QString dm2 = Name2;//
//               QString lx2 = "pkz";
//               int lots2 = 1;
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu17pin = cishu17pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//
//       }
//
//
//       // 顶止损平仓
//    //copy by 底边平仓 
//       if (ui->dingzhisunrbtn_9->isChecked())
//       {
//
//           if (Gap1 > UpperPriceZhiSun && cishu9Zhisun < XianCang9Zhisun)                      // 这里要用Gap2 
//           {
//
//               QString dm1 = Name1;
//               QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//               int lots1 = 1;
//
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//               QString dm2 = Name2;//
//               QString lx2 = "pk";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu9Zhisun = cishu9Zhisun + 1;     // 
//
//
//
//               Sleep(StopSeconds);
//               //也加了撤单再补
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//
//       }
//
//
//       // 底止损平仓
//    //copy by 顶边平仓 
//        // 顶边平仓
//
//       if (ui->dibianzhisunbtn_9->isChecked())
//       {
//
//           if (Gap2 < LowerPriceZhiSun && cishu9Zhisun < XianCang9Zhisun)
//           {
//               QString dm1 = Name1;
//               QString lx1 = "pk";  // 
//               int lots1 = 1;
//               double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//               QString dm2 = Name2;//
//               QString lx2 = "pd";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//
//
//               cishu9Zhisun = cishu9Zhisun + 1;                         // 
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//
//           }
//
//       }
//
//
//
//
//
//   }

//
//
////行情四 10
//   void MainWindow::on_pushButton_25_clicked()
//
//   {
//       double UpperPrice;
//       double LowerPrice;
//       int StopSeconds;
//
//       //yq
//       double  UpperPriceZhiSun;
//       double  LowerPriceZhiSun;
//
//
//       XianCang10 = ui->lineEdit_92->text().toInt();
//       XianCangPin10 = ui->lineEdit_93->text().toInt();
//
//       StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 
//
//
//       int XianCangDuo10 = XianCang10;
//       int XianCangKong10 = XianCang10;
//       int XianCangDuoPin10 = XianCangPin10;
//       int XianCangKongPin10 = XianCangPin10;
//
//       double FuturePrice1Bid1 = ui->tableHQ_2->item(18, 3)->text().toDouble();
//       double FuturePrice2Ask1 = ui->tableHQ_2->item(19, 5)->text().toDouble();
//
//       double FuturePrice1Ask1 = ui->tableHQ_2->item(18, 5)->text().toDouble(); //期货1的卖1
//       double  FuturePrice2Bid1 = ui->tableHQ_2->item(19, 3)->text().toDouble(); //期货2的买1
//
//       QString Name1 = ui->tableHQ_2->item(18, 0)->text();
//       QString Name2 = ui->tableHQ_2->item(19, 0)->text();
//
//       double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
//       double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;
//
//       UpperPrice = ui->lineEdit_88->text().toDouble();
//       LowerPrice = ui->lineEdit_89->text().toDouble();
//
//       ui->lineEdit_91->setText(QString::asprintf("%.1f", Gap1));
//       ui->lineEdit_90->setText(QString::asprintf("%.1f", Gap2));
//
//       ui->lineEdit_86->setText(Name1);  //Name1 就是期货品种1
//       ui->lineEdit_87->setText(Name2);
//
//       //yq
//       XianCang10Zhisun = ui->qiangpinnum_10->text().toInt();
//
//       UpperPriceZhiSun = ui->uppernum_10->text().toDouble();
//       LowerPriceZhiSun = ui->downnum_10->text().toDouble();
//
//
//       if (ui->radioButtonStart1_10->isChecked())
//       {
//           if (Gap1 > UpperPrice && cishu19 < XianCangDuo10)
//           {
//
//               QString dm1 = Name1;
//               QString lx1P = "kk";  //开空
//               int lots1 = 1;
//
//               //解决报单不规整的问题。 
//               // 
//               double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
//               QString dm2 = Name2;//开多。  
//               QString lx2P = "kd";
//               int lots2 = 1;
//
//
//               double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//               ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
//               ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
//               cishu19 = cishu19 + 1;  //开多后 + 1
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//       }
//
//       //底边平仓 
//
//       if (ui->radioButtonStartPingDown_10->isChecked())
//       {
//
//           if (Gap2 < LowerPrice && cishu19pin < XianCangDuoPin10)                      // 这里要用Gap2 
//           {
//
//               QString dm1 = Name1;
//               QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//               int lots1 = 1;
//
//
//
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//               QString dm2 = Name2;//
//               QString lx2 = "pk";
//               int lots2 = 1;
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu19pin = cishu19pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//
//       }
//
//
//
//
//
//       // 底边开仓
//
//       if (ui->radioButtonStart2_11->isChecked())
//       {
//           if (Gap2 < LowerPrice && cishu20 < XianCang10)
//           {
//               QString dm1 = Name1;
//               QString lx1 = "kd";  // 
//               int lots1 = 1;
//
//
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
//               QString dm2 = Name2;//
//               QString lx2 = "kk";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu20 = cishu20 + 1;                            // 
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//           }
//
//       }
//
//       // 顶边平仓
//       if (ui->radioButtonStartPingUp_18->isChecked())
//       {
//           if (Gap1 > UpperPrice && cishu20pin < XianCangKongPin10)
//           {
//               QString dm1 = Name1;
//               QString lx1 = "pk";  // 
//               int lots1 = 1;
//               double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//               QString dm2 = Name2;//
//               QString lx2 = "pd";
//               int lots2 = 1;
//               double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu20pin = cishu20pin + 1;                         // 
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//           }
//
//       }
//       //顶平昨1
//
//       if (ui->DingPinZuo1_6->isChecked())
//       {
//           if (Gap1 > UpperPrice && cishu20pin < XianCangKongPin10)
//           {
//               QString dm1 = Name1;
//
//
//               QString lx1 = "pkz";  // 
//               int lots1 = 1;
//
//
//
//               double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//
//
//
//               QString dm2 = Name2;//
//               QString lx2 = "pdz";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//               cishu20pin = cishu20pin + 1;                            // 
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//
//
//           }
//
//       }
//
//
//
//
//
//       // 底边平昨
//       if (ui->DiPinZuo1_6->isChecked())
//       {
//           if (Gap2 < LowerPrice && cishu19pin < XianCangDuoPin10)                      // 这里要用Gap2 
//           {
//
//               QString dm1 = Name1;
//               QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//               int lots1 = 1;
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//
//               QString dm2 = Name2;//
//               QString lx2 = "pkz";
//               int lots2 = 1;
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu19pin = cishu19pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//
//       }
//
//
//       // 顶止损平仓
//       //copy by 底边平仓 
//       if (ui->dingzhisunrbtn_10->isChecked())
//       {
//
//           if (Gap1 > UpperPriceZhiSun && cishu10Zhisun < XianCang10Zhisun)                      // 这里要用Gap2 
//           {
//
//               QString dm1 = Name1;
//               QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
//               int lots1 = 1;
//
//               double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
//               QString dm2 = Name2;//
//               QString lx2 = "pk";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//               cishu10Zhisun = cishu10Zhisun + 1;     // 
//
//
//
//               Sleep(StopSeconds);
//               //也加了撤单再补
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//           }
//
//       }
//
//
//       // 底止损平仓
//    //copy by 顶边平仓 
//        // 顶边平仓
//
//       if (ui->dibianzhisunbtn_10->isChecked())
//       {
//
//           if (Gap2 < LowerPriceZhiSun && cishu10Zhisun < XianCang10Zhisun)
//           {
//               QString dm1 = Name1;
//               QString lx1 = "pk";  // 
//               int lots1 = 1;
//               double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
//               QString dm2 = Name2;//
//               QString lx2 = "pd";
//               int lots2 = 1;
//
//
//               double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
//
//               ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
//               ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
//
//
//
//               cishu10Zhisun = cishu10Zhisun + 1;                         // 
//
//               Sleep(StopSeconds);
//
//               if (ui->RadioCheDanBuDan->isChecked())
//               {
//                   QTimer* timer2 = new QTimer;
//                   connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//                       ui->pushButton_29->click();
//                       });
//                   int  CDSeconds = ui->lineEdit_30->text().toInt();
//                   timer2->setSingleShot(true);
//                   timer2->start(CDSeconds);
//               }
//
//
//           }
//
//       }
//
//
//   }

   ////11
   //void MainWindow::on_pushButton_26_clicked()

   //{
   //    double UpperPrice;
   //    double LowerPrice;
   //    int StopSeconds;


   //    //yq
   //    double  UpperPriceZhiSun;
   //    double  LowerPriceZhiSun;


   //    XianCang11 = ui->lineEdit_100->text().toInt();
   //    XianCangPin11 = ui->lineEdit_101->text().toInt();

   //    StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 


   //    int XianCangDuo11 = XianCang11;
   //    int XianCangKong11 = XianCang11;
   //    int XianCangDuoPin11 = XianCangPin11;
   //    int XianCangKongPin11 = XianCangPin11;

   //    double FuturePrice1Bid1 = ui->tableHQ_2->item(20, 3)->text().toDouble();
   //    double FuturePrice2Ask1 = ui->tableHQ_2->item(21, 5)->text().toDouble();

   //    double FuturePrice1Ask1 = ui->tableHQ_2->item(20, 5)->text().toDouble(); //期货1的卖1
   //    double  FuturePrice2Bid1 = ui->tableHQ_2->item(21, 3)->text().toDouble(); //期货2的买1

   //    QString Name1 = ui->tableHQ_2->item(20, 0)->text();
   //    QString Name2 = ui->tableHQ_2->item(21, 0)->text();

   //    double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
   //    double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;

   //    UpperPrice = ui->lineEdit_96->text().toDouble();
   //    LowerPrice = ui->lineEdit_97->text().toDouble();

   //    ui->lineEdit_99->setText(QString::asprintf("%.1f", Gap1));
   //    ui->lineEdit_98->setText(QString::asprintf("%.1f", Gap2));

   //    ui->lineEdit_94->setText(Name1);  //Name1 就是期货品种1
   //    ui->lineEdit_95->setText(Name2);

   //    //yq
   //    XianCang11Zhisun = ui->qiangpinnum_11->text().toInt();

   //    UpperPriceZhiSun = ui->uppernum_11->text().toDouble();
   //    LowerPriceZhiSun = ui->downnum_11->text().toDouble();


   //    if (ui->radioButtonStart1_11->isChecked())
   //    {
   //        if (Gap1 > UpperPrice && cishu21 < XianCangDuo11)
   //        {

   //            QString dm1 = Name1;
   //            QString lx1P = "kk";  //开空
   //            int lots1 = 1;

   //            //解决报单不规整的问题。 
   //            // 
   //            double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
   //            QString dm2 = Name2;//开多。  
   //            QString lx2P = "kd";
   //            int lots2 = 1;


   //            double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
   //            ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
   //            ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
   //            cishu21 = cishu21 + 1;  //开多后 + 1

   //            Sleep(StopSeconds);

   //            if (ui->RadioCheDanBuDan->isChecked())
   //            {
   //                QTimer* timer2 = new QTimer;
   //                connect(timer2, &QTimer::timeout, this, [&]() {


   //                    ui->pushButton_29->click();
   //                    });
   //                int  CDSeconds = ui->lineEdit_30->text().toInt();
   //                timer2->setSingleShot(true);
   //                timer2->start(CDSeconds);
   //            }
   //        }
   //    }

   //    //底边平仓 

   //    if (ui->radioButtonStartPingDown_11->isChecked())
   //    {

   //        if (Gap2 < LowerPrice && cishu21pin < XianCangDuoPin11)                      // 这里要用Gap2 
   //        {

   //            QString dm1 = Name1;
   //            QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
   //            int lots1 = 1;



   //            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);

   //            QString dm2 = Name2;//
   //            QString lx2 = "pk";
   //            int lots2 = 1;

   //            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);

   //            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   //            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
   //            cishu21pin = cishu21pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据

   //            Sleep(StopSeconds);

   //            if (ui->RadioCheDanBuDan->isChecked())
   //            {
   //                QTimer* timer2 = new QTimer;
   //                connect(timer2, &QTimer::timeout, this, [&]() {


   //                    ui->pushButton_29->click();
   //                    });
   //                int  CDSeconds = ui->lineEdit_30->text().toInt();
   //                timer2->setSingleShot(true);
   //                timer2->start(CDSeconds);
   //            }
   //        }

   //    }





   //    // 底边开仓

   //    if (ui->radioButtonStart2_12->isChecked())
   //    {
   //        if (Gap2 < LowerPrice && cishu20 < XianCang11)
   //        {
   //            QString dm1 = Name1;
   //            QString lx1 = "kd";  // 
   //            int lots1 = 1;


   //            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
   //            QString dm2 = Name2;//
   //            QString lx2 = "kk";
   //            int lots2 = 1;


   //            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
   //            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   //            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
   //            cishu20 = cishu20 + 1;                            // 

   //            Sleep(StopSeconds);

   //            if (ui->RadioCheDanBuDan->isChecked())
   //            {
   //                QTimer* timer2 = new QTimer;
   //                connect(timer2, &QTimer::timeout, this, [&]() {


   //                    ui->pushButton_29->click();
   //                    });
   //                int  CDSeconds = ui->lineEdit_30->text().toInt();
   //                timer2->setSingleShot(true);
   //                timer2->start(CDSeconds);
   //            }

   //        }

   //    }

   //    // 顶边平仓
   //    if (ui->radioButtonStartPingUp_19->isChecked())
   //    {
   //        if (Gap1 > UpperPrice && cishu20pin < XianCangKongPin11)
   //        {
   //            QString dm1 = Name1;
   //            QString lx1 = "pk";  // 
   //            int lots1 = 1;
   //            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 



   //            QString dm2 = Name2;//
   //            QString lx2 = "pd";
   //            int lots2 = 1;
   //            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);

   //            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   //            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
   //            cishu20pin = cishu20pin + 1;                         // 

   //            Sleep(StopSeconds);

   //            if (ui->RadioCheDanBuDan->isChecked())
   //            {
   //                QTimer* timer2 = new QTimer;
   //                connect(timer2, &QTimer::timeout, this, [&]() {


   //                    ui->pushButton_29->click();
   //                    });
   //                int  CDSeconds = ui->lineEdit_30->text().toInt();
   //                timer2->setSingleShot(true);
   //                timer2->start(CDSeconds);
   //            }

   //        }

   //    }
   //    //顶平昨1

   //    if (ui->DingPinZuo1_7->isChecked())
   //    {
   //        if (Gap1 > UpperPrice && cishu20pin < XianCangKongPin11)
   //        {
   //            QString dm1 = Name1;


   //            QString lx1 = "pkz";  // 
   //            int lots1 = 1;



   //            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 



   //            QString dm2 = Name2;//
   //            QString lx2 = "pdz";
   //            int lots2 = 1;


   //            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);

   //            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   //            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);

   //            cishu20pin = cishu20pin + 1;                            // 
   //            Sleep(StopSeconds);

   //            if (ui->RadioCheDanBuDan->isChecked())
   //            {
   //                QTimer* timer2 = new QTimer;
   //                connect(timer2, &QTimer::timeout, this, [&]() {


   //                    ui->pushButton_29->click();
   //                    });
   //                int  CDSeconds = ui->lineEdit_30->text().toInt();
   //                timer2->setSingleShot(true);
   //                timer2->start(CDSeconds);
   //            }



   //        }

   //    }



   //    // 底边平昨
   //    if (ui->DiPinZuo1_7->isChecked())
   //    {
   //        if (Gap2 < LowerPrice && cishu21pin < XianCangDuoPin11)                      // 这里要用Gap2 
   //        {

   //            QString dm1 = Name1;
   //            QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
   //            int lots1 = 1;
   //            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);

   //            QString dm2 = Name2;//
   //            QString lx2 = "pkz";
   //            int lots2 = 1;

   //            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);

   //            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   //            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
   //            cishu21pin = cishu21pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据

   //            Sleep(StopSeconds);

   //            if (ui->RadioCheDanBuDan->isChecked())
   //            {
   //                QTimer* timer2 = new QTimer;
   //                connect(timer2, &QTimer::timeout, this, [&]() {


   //                    ui->pushButton_29->click();
   //                    });
   //                int  CDSeconds = ui->lineEdit_30->text().toInt();
   //                timer2->setSingleShot(true);
   //                timer2->start(CDSeconds);
   //            }
   //        }

   //    }


   //    // 顶止损平仓
   //  //copy by 底边平仓 
   //    if (ui->dingzhisunrbtn_11->isChecked())
   //    {

   //        if (Gap1 > UpperPriceZhiSun && cishu11Zhisun < XianCang11Zhisun)                      // 这里要用Gap2 
   //        {

   //            QString dm1 = Name1;
   //            QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
   //            int lots1 = 1;

   //            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
   //            QString dm2 = Name2;//
   //            QString lx2 = "pk";
   //            int lots2 = 1;


   //            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);

   //            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   //            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
   //            cishu11Zhisun = cishu11Zhisun + 1;     // 



   //            Sleep(StopSeconds);
   //            //也加了撤单再补
   //            if (ui->RadioCheDanBuDan->isChecked())
   //            {
   //                QTimer* timer2 = new QTimer;
   //                connect(timer2, &QTimer::timeout, this, [&]() {


   //                    ui->pushButton_29->click();
   //                    });
   //                int  CDSeconds = ui->lineEdit_30->text().toInt();
   //                timer2->setSingleShot(true);
   //                timer2->start(CDSeconds);
   //            }
   //        }

   //    }


   //    // 底止损平仓
   // //copy by 顶边平仓 
   //     // 顶边平仓

   //    if (ui->dibianzhisunbtn_11->isChecked())
   //    {

   //        if (Gap2 < LowerPriceZhiSun && cishu11Zhisun < XianCang11Zhisun)
   //        {
   //            QString dm1 = Name1;
   //            QString lx1 = "pk";  // 
   //            int lots1 = 1;
   //            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
   //            QString dm2 = Name2;//
   //            QString lx2 = "pd";
   //            int lots2 = 1;


   //            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);

   //            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   //            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);



   //            cishu11Zhisun = cishu11Zhisun + 1;                         // 

   //            Sleep(StopSeconds);

   //            if (ui->RadioCheDanBuDan->isChecked())
   //            {
   //                QTimer* timer2 = new QTimer;
   //                connect(timer2, &QTimer::timeout, this, [&]() {


   //                    ui->pushButton_29->click();
   //                    });
   //                int  CDSeconds = ui->lineEdit_30->text().toInt();
   //                timer2->setSingleShot(true);
   //                timer2->start(CDSeconds);
   //            }


   //        }

   //    }
   //}


   //////12
   ////void MainWindow::on_pushButton_27_clicked()

   ////{
   ////    double UpperPrice;
   ////    double LowerPrice;
   ////    int StopSeconds;

   ////    //yq
   ////    double  UpperPriceZhiSun;
   ////    double  LowerPriceZhiSun;



   ////    XianCang12 = ui->lineEdit_108->text().toInt();
   ////    XianCangPin12 = ui->lineEdit_109->text().toInt();

   ////    StopSeconds = ui->lineEdit_24->text().toInt(); // 在 下单后， 隔开多少时间再下单的控制。 


   ////    int XianCangDuo12 = XianCang12;
   ////    int XianCangKong12 = XianCang12;
   ////    int XianCangDuoPin12 = XianCangPin12;
   ////    int XianCangKongPin12 = XianCangPin12;

   ////    double FuturePrice1Bid1 = ui->tableHQ_2->item(22, 3)->text().toDouble();
   ////    double FuturePrice2Ask1 = ui->tableHQ_2->item(23, 5)->text().toDouble();

   ////    double FuturePrice1Ask1 = ui->tableHQ_2->item(22, 5)->text().toDouble(); //期货1的卖1
   ////    double  FuturePrice2Bid1 = ui->tableHQ_2->item(23, 3)->text().toDouble(); //期货2的买1

   ////    QString Name1 = ui->tableHQ_2->item(22, 0)->text();
   ////    QString Name2 = ui->tableHQ_2->item(23, 0)->text();

   ////    double Gap1 = FuturePrice1Bid1 - FuturePrice2Ask1;
   ////    double Gap2 = FuturePrice1Ask1 - FuturePrice2Bid1;

   ////    UpperPrice = ui->lineEdit_104->text().toDouble();
   ////    LowerPrice = ui->lineEdit_105->text().toDouble();

   ////    ui->lineEdit_107->setText(QString::asprintf("%.1f", Gap1));
   ////    ui->lineEdit_106->setText(QString::asprintf("%.1f", Gap2));

   ////    ui->lineEdit_102->setText(Name1);  //Name1 就是期货品种1
   ////    ui->lineEdit_103->setText(Name2);


   ////    //yq
   ////    XianCang12Zhisun = ui->qiangpinnum_12->text().toInt();

   ////    UpperPriceZhiSun = ui->uppernum_12->text().toDouble();
   ////    LowerPriceZhiSun = ui->downnum_12->text().toDouble();



   ////    if (ui->radioButtonStart1_12->isChecked())
   ////    {
   ////        if (Gap1 > UpperPrice && cishu23 < XianCangDuo12)
   ////        {

   ////            QString dm1 = Name1;
   ////            QString lx1P = "kk";  //开空
   ////            int lots1 = 1;

   ////            //解决报单不规整的问题。 
   ////            // 
   ////            double  Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);
   ////            QString dm2 = Name2;//开多。  
   ////            QString lx2P = "kd";
   ////            int lots2 = 1;


   ////            double  Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);
   ////            ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);
   ////            ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);
   ////            cishu23 = cishu23 + 1;  //开多后 + 1

   ////            Sleep(StopSeconds);

   ////            if (ui->RadioCheDanBuDan->isChecked())
   ////            {
   ////                QTimer* timer2 = new QTimer;
   ////                connect(timer2, &QTimer::timeout, this, [&]() {


   ////                    ui->pushButton_29->click();
   ////                    });
   ////                int  CDSeconds = ui->lineEdit_30->text().toInt();
   ////                timer2->setSingleShot(true);
   ////                timer2->start(CDSeconds);
   ////            }
   ////        }
   ////    }

   ////    //底边平仓 

   ////    if (ui->radioButtonStartPingDown_12->isChecked())
   ////    {

   ////        if (Gap2 < LowerPrice && cishu23pin < XianCangDuoPin12)                      // 这里要用Gap2 
   ////        {

   ////            QString dm1 = Name1;
   ////            QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
   ////            int lots1 = 1;



   ////            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);

   ////            QString dm2 = Name2;//
   ////            QString lx2 = "pk";
   ////            int lots2 = 1;

   ////            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);

   ////            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   ////            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
   ////            cishu23pin = cishu23pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据

   ////            Sleep(StopSeconds);

   ////            if (ui->RadioCheDanBuDan->isChecked())
   ////            {
   ////                QTimer* timer2 = new QTimer;
   ////                connect(timer2, &QTimer::timeout, this, [&]() {


   ////                    ui->pushButton_29->click();
   ////                    });
   ////                int  CDSeconds = ui->lineEdit_30->text().toInt();
   ////                timer2->setSingleShot(true);
   ////                timer2->start(CDSeconds);
   ////            }
   ////        }

   ////    }





   ////    // 底边开仓

   ////    if (ui->radioButtonStart2_13->isChecked())
   ////    {
   ////        if (Gap2 < LowerPrice && cishu24 < XianCang12)
   ////        {
   ////            QString dm1 = Name1;
   ////            QString lx1 = "kd";  // 
   ////            int lots1 = 1;


   ////            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);// 
   ////            QString dm2 = Name2;//
   ////            QString lx2 = "kk";
   ////            int lots2 = 1;


   ////            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);
   ////            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   ////            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
   ////            cishu24 = cishu24 + 1;                            // 

   ////            Sleep(StopSeconds);

   ////            if (ui->RadioCheDanBuDan->isChecked())
   ////            {
   ////                QTimer* timer2 = new QTimer;
   ////                connect(timer2, &QTimer::timeout, this, [&]() {


   ////                    ui->pushButton_29->click();
   ////                    });
   ////                int  CDSeconds = ui->lineEdit_30->text().toInt();
   ////                timer2->setSingleShot(true);
   ////                timer2->start(CDSeconds);
   ////            }

   ////        }

   ////    }

   ////    // 顶边平仓
   ////    if (ui->radioButtonStartPingUp_20->isChecked())
   ////    {
   ////        if (Gap1 > UpperPrice && cishu24pin < XianCangKongPin12)
   ////        {
   ////            QString dm1 = Name1;
   ////            QString lx1 = "pk";  // 
   ////            int lots1 = 1;
   ////            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 



   ////            QString dm2 = Name2;//
   ////            QString lx2 = "pd";
   ////            int lots2 = 1;
   ////            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);

   ////            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   ////            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
   ////            cishu24pin = cishu24pin + 1;                         // 

   ////            Sleep(StopSeconds);

   ////            if (ui->RadioCheDanBuDan->isChecked())
   ////            {
   ////                QTimer* timer2 = new QTimer;
   ////                connect(timer2, &QTimer::timeout, this, [&]() {


   ////                    ui->pushButton_29->click();
   ////                    });
   ////                int  CDSeconds = ui->lineEdit_30->text().toInt();
   ////                timer2->setSingleShot(true);
   ////                timer2->start(CDSeconds);
   ////            }

   ////        }

   ////    }
   ////    //顶平昨1

   ////    if (ui->DingPinZuo1_8->isChecked())
   ////    {
   ////        if (Gap1 > UpperPrice && cishu24pin < XianCangKongPin12)
   ////        {
   ////            QString dm1 = Name1;


   ////            QString lx1 = "pkz";  // 
   ////            int lots1 = 1;



   ////            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 



   ////            QString dm2 = Name2;//
   ////            QString lx2 = "pdz";
   ////            int lots2 = 1;


   ////            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);

   ////            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   ////            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);

   ////            cishu24pin = cishu24pin + 1;                            // 
   ////            Sleep(StopSeconds);

   ////            if (ui->RadioCheDanBuDan->isChecked())
   ////            {
   ////                QTimer* timer2 = new QTimer;
   ////                connect(timer2, &QTimer::timeout, this, [&]() {


   ////                    ui->pushButton_29->click();
   ////                    });
   ////                int  CDSeconds = ui->lineEdit_30->text().toInt();
   ////                timer2->setSingleShot(true);
   ////                timer2->start(CDSeconds);
   ////            }



   ////        }

   ////    }





   ////    // 底边平昨
   ////    if (ui->DiPinZuo1_8->isChecked())
   ////    {
   ////        if (Gap2 < LowerPrice && cishu23pin < XianCangDuoPin12)                      // 这里要用Gap2 
   ////        {

   ////            QString dm1 = Name1;
   ////            QString lx1 = "pdz";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
   ////            int lots1 = 1;
   ////            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);

   ////            QString dm2 = Name2;//
   ////            QString lx2 = "pkz";
   ////            int lots2 = 1;

   ////            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);

   ////            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   ////            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
   ////            cishu23pin = cishu23pin + 1;                            // 其实这里的开平控制还是应该根据委托汇报情况来控制，  其实现在已经做到TB的程度了，根据

   ////            Sleep(StopSeconds);

   ////            if (ui->RadioCheDanBuDan->isChecked())
   ////            {
   ////                QTimer* timer2 = new QTimer;
   ////                connect(timer2, &QTimer::timeout, this, [&]() {


   ////                    ui->pushButton_29->click();
   ////                    });
   ////                int  CDSeconds = ui->lineEdit_30->text().toInt();
   ////                timer2->setSingleShot(true);
   ////                timer2->start(CDSeconds);
   ////            }
   ////        }

   ////    }

   ////    // 顶止损平仓
   ////   //copy by 底边平仓 
   ////    if (ui->dingzhisunrbtn_12->isChecked())
   ////    {

   ////        if (Gap1 > UpperPriceZhiSun && cishu12Zhisun < XianCang12Zhisun)                      // 这里要用Gap2 
   ////        {

   ////            QString dm1 = Name1;
   ////            QString lx1 = "pd";  // 平多   买入平仓的意思，其实写这程序的人 金融不太好。    
   ////            int lots1 = 1;

   ////            double Wtprice1 = (round(FuturePrice1Ask1 * 100) / 100);
   ////            QString dm2 = Name2;//
   ////            QString lx2 = "pk";
   ////            int lots2 = 1;


   ////            double Wtprice2 = (round(FuturePrice2Bid1 * 100) / 100);

   ////            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   ////            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);
   ////            cishu12Zhisun = cishu12Zhisun + 1;     // 



   ////            Sleep(StopSeconds);
   ////            //也加了撤单再补
   ////            if (ui->RadioCheDanBuDan->isChecked())
   ////            {
   ////                QTimer* timer2 = new QTimer;
   ////                connect(timer2, &QTimer::timeout, this, [&]() {


   ////                    ui->pushButton_29->click();
   ////                    });
   ////                int  CDSeconds = ui->lineEdit_30->text().toInt();
   ////                timer2->setSingleShot(true);
   ////                timer2->start(CDSeconds);
   ////            }
   ////        }

   ////    }


   ////    // 底止损平仓
   //// //copy by 顶边平仓 
   ////     // 顶边平仓

   ////    if (ui->dibianzhisunbtn_12->isChecked())
   ////    {

   ////        if (Gap2 < LowerPriceZhiSun && cishu12Zhisun < XianCang12Zhisun)
   ////        {
   ////            QString dm1 = Name1;
   ////            QString lx1 = "pk";  // 
   ////            int lots1 = 1;
   ////            double Wtprice1 = (round(FuturePrice1Bid1 * 100) / 100);// 
   ////            QString dm2 = Name2;//
   ////            QString lx2 = "pd";
   ////            int lots2 = 1;


   ////            double Wtprice2 = (round(FuturePrice2Ask1 * 100) / 100);

   ////            ptdUserSpi->ReqOrderInsert(dm1, lx1, lots1, Wtprice1); // 
   ////            ptdUserSpi->ReqOrderInsert(dm2, lx2, lots2, Wtprice2);



   ////            cishu12Zhisun = cishu12Zhisun + 1;                         // 

   ////            Sleep(StopSeconds);

   ////            if (ui->RadioCheDanBuDan->isChecked())
   ////            {
   ////                QTimer* timer2 = new QTimer;
   ////                connect(timer2, &QTimer::timeout, this, [&]() {


   ////                    ui->pushButton_29->click();
   ////                    });
   ////                int  CDSeconds = ui->lineEdit_30->text().toInt();
   ////                timer2->setSingleShot(true);
   ////                timer2->start(CDSeconds);
   ////            }


   ////        }

   ////    }


   ////}





    void MainWindow::on_pushButton_2_clicked()

    {

   

            QString dm1 = "zn2309";
            QString lx1P = "kk";  //开空
            int lots1 = 10;
            double  Wtprice1 = 21000;
            ptdUserSpi->ReqOrderInsert(dm1, lx1P, lots1, Wtprice1);

            

       

            QString dm2 = "zn2310";//开多。  
            QString lx2P = "kd";
            int lots2 = 10;
            double  Wtprice2 = 19000;
            ptdUserSpi->ReqOrderInsert(dm2, lx2P, lots2, Wtprice2);


   

    }


void MainWindow::ReceiveHQ(QString Tick)
{
    QStringList strlist = Tick.split(",");
 
    for(int i =0;i<ui->tableHQ_2->rowCount();i++)
    {
        if(ui->tableHQ_2->item(i,0)->text()==strlist.at(0)){
            ui->tableHQ_2->setItem(i,0,new QTableWidgetItem(strlist.at(0)));
            ui->tableHQ_2->setItem(i,1,new QTableWidgetItem(strlist.at(1)));
            ui->tableHQ_2->setItem(i,2,new QTableWidgetItem(strlist.at(2)));



//            QSqlQuery result = db.exec(" select * from ctp.hq");
//            QString userIdValue;
//            QString pswValue;
//            QString nameValue;
//            //qDebug()<<"开始!";
//            while(result.next()){
//                userIdValue=result.value("HQ").toString();
//                nameValue=result.value("GXSJ").toString();
//                pswValue=result.value("ZXJ").toString();

//                qDebug()<<userIdValue<<"1!";
//                qDebug()<<nameValue<<"2!";
//                qDebug()<<pswValue<<"3!";

//            }/*while(result.next())*/

           /* QSqlQuery query( db);
                    query.prepare("INSERT INTO ctp.hq (HQ, GXSJ, ZXJ) "
                                  "VALUES (:id, :forename, :surname)");
                    query.bindValue(0, strlist.at(0));
                    query.bindValue(1, strlist.at(1));
                    query.bindValue(2, strlist.at(2));
                    query.exec();*/


            ui->tableHQ_2->setItem(i,3,new QTableWidgetItem(strlist.at(3)));
            ui->tableHQ_2->setItem(i,4,new QTableWidgetItem(strlist.at(4)));
            ui->tableHQ_2->setItem(i,5,new QTableWidgetItem(strlist.at(5)));
            ui->tableHQ_2->setItem(i,6,new QTableWidgetItem(strlist.at(6)));
            ui->tableHQ_2->setItem(i,7,new QTableWidgetItem(strlist.at(7)));
            ui->tableHQ_2->setItem(i,8,new QTableWidgetItem(strlist.at(8)));
            ui->tableHQ_2->setItem(i,9,new QTableWidgetItem(strlist.at(9)));
            ui->tableHQ_2->setItem(i,10,new QTableWidgetItem(strlist.at(10)));

            return;
        }


    }

    int row=ui->tableHQ_2->rowCount();
    ui->tableHQ_2->insertRow(row);
    ui->tableHQ_2->setItem(row,0,new QTableWidgetItem(strlist.at(0)));
    ui->tableHQ_2->setItem(row,1,new QTableWidgetItem(strlist.at(1)));
    ui->tableHQ_2->setItem(row,2,new QTableWidgetItem(strlist.at(2)));
    ui->tableHQ_2->setItem(row,3,new QTableWidgetItem(strlist.at(3)));
    ui->tableHQ_2->setItem(row,4,new QTableWidgetItem(strlist.at(4)));
    ui->tableHQ_2->setItem(row,5,new QTableWidgetItem(strlist.at(5)));
    ui->tableHQ_2->setItem(row,6,new QTableWidgetItem(strlist.at(6)));
    ui->tableHQ_2->setItem(row,7,new QTableWidgetItem(strlist.at(7)));
    ui->tableHQ_2->setItem(row,8,new QTableWidgetItem(strlist.at(8)));
    ui->tableHQ_2->setItem(row,9,new QTableWidgetItem(strlist.at(9)));
    ui->tableHQ_2->setItem(row,10,new QTableWidgetItem(strlist.at(10)));
}

void MainWindow::ReceiveCJ(QString Tick)
{
    // receive 委托没有任何声音， 还是只能在成交回报中发音。 

    Beep(523, 200); // do
    Beep(578, 200);// re
    Beep(659, 200);// mi
    Beep(578, 200);// re
    Beep(523, 200); // do


  //  MessageBoxA(NULL, ("已经成交"), ("已经成交"), MB_OK | MB_ICONINFORMATION);


    QStringList strlist = Tick.split(",");
    QString buysell = "";
    QString openclose = "";

    if(strlist.at(2)=="0"){
        buysell =QString::fromLocal8Bit("买入");
    }
    else {
        buysell =QString::fromLocal8Bit("卖出");
    }

    if(strlist.at(3)=="0"){
        openclose =QString::fromLocal8Bit("开仓");
    }
    else if(strlist.at(3)=="4"){
        openclose =QString::fromLocal8Bit("平昨");
    }
    else {
        openclose =QString::fromLocal8Bit("平今");
    }
    int row=ui->tableCJ_2->rowCount();
    ui->tableCJ_2->insertRow(row);
    ui->tableCJ_2->setItem(row,0,new QTableWidgetItem(strlist.at(0)));
    ui->tableCJ_2->setItem(row,1,new QTableWidgetItem(strlist.at(1)));
    ui->tableCJ_2->setItem(row,2,new QTableWidgetItem(buysell));
    ui->tableCJ_2->setItem(row,3,new QTableWidgetItem(openclose));
    ui->tableCJ_2->setItem(row,4,new QTableWidgetItem(strlist.at(4)));
    ui->tableCJ_2->setItem(row,5,new QTableWidgetItem(strlist.at(5)));
    ui->tableCJ_2->setItem(row,6,new QTableWidgetItem(strlist.at(6)));
    ui->tableCJ_2->setItem(row,7,new QTableWidgetItem(strlist.at(7)));

}

void MainWindow::ReceiveWT(QString Tick )
{






    QStringList strlist = Tick.split(",");
    //if(strlist.at(7)=="")return;
    QString buysell = "";
    QString openclose = "";



    if(strlist.at(2)=="0"){
        buysell =QString::fromLocal8Bit("买入");
    }
    else {
        buysell =QString::fromLocal8Bit("卖出");
    }

    if(strlist.at(3)=="0"){
        openclose =QString::fromLocal8Bit("开仓");
    }
    else if(strlist.at(3)=="4"){
        openclose =QString::fromLocal8Bit("平昨");
    }
    else {
        openclose =QString::fromLocal8Bit("平今");
    }

    for(int i =0;i<ui->tableWT_2->rowCount();i++)
    {
        if(ui->tableWT_2->item(i,7)->text()==strlist.at(7)){
            ui->tableWT_2->setItem(i,0,new QTableWidgetItem(strlist.at(0)));
            ui->tableWT_2->setItem(i,1,new QTableWidgetItem(strlist.at(1)));
            ui->tableWT_2->setItem(i,2,new QTableWidgetItem(buysell));
            ui->tableWT_2->setItem(i,3,new QTableWidgetItem(openclose));
            ui->tableWT_2->setItem(i,4,new QTableWidgetItem(strlist.at(4)));
            ui->tableWT_2->setItem(i,5,new QTableWidgetItem(strlist.at(5)));
            ui->tableWT_2->setItem(i,6,new QTableWidgetItem(strlist.at(6)));
            ui->tableWT_2->setItem(i,7,new QTableWidgetItem(strlist.at(7)));
            ui->tableWT_2->setItem(i,8,new QTableWidgetItem(strlist.at(8)));

            return;
        }

    }



    int row=ui->tableWT_2->rowCount();
    ui->tableWT_2->insertRow(row);
    ui->tableWT_2->setItem(row,0,new QTableWidgetItem(strlist.at(0)));
    ui->tableWT_2->setItem(row,1,new QTableWidgetItem(strlist.at(1)));
    ui->tableWT_2->setItem(row,2,new QTableWidgetItem(buysell));
    ui->tableWT_2->setItem(row,3,new QTableWidgetItem(openclose));
    ui->tableWT_2->setItem(row,4,new QTableWidgetItem(strlist.at(4)));
    ui->tableWT_2->setItem(row,5,new QTableWidgetItem(strlist.at(5)));
    ui->tableWT_2->setItem(row,6,new QTableWidgetItem(strlist.at(6)));
    ui->tableWT_2->setItem(row,7,new QTableWidgetItem(strlist.at(7)));
    ui->tableWT_2->setItem(row,8,new QTableWidgetItem(strlist.at(8)));




    //Beep(523, 200); // do
    // Beep(578, 200);// re
    //  Beep(659, 200);// mi
    // Beep(578, 200);// re
    //Beep(523, 200); // do



}


void MainWindow::on_pushButton_6_clicked()
{
    cishu1kai = 0;
    cishu1pin = 0;
    //2023年7月27日 调整限仓， 因为有小概率不开仓。 
    //cishu1 = 0;
  //cishu1pin = 0;
    //cishu2 = 0;
    //cishu2pin = 0;


    //cishu3 = 0;
    //cishu3pin = 0;
    //cishu4 = 0;
    //cishu4pin = 0;

    //cishu5 = 0;
    //cishu5pin = 0;
    //cishu6 = 0;
    //cishu6pin = 0;


    ////yq
    //cishu7 = 0;
    //cishu7pin = 0;
    //cishu8 = 0;
    //cishu8pin = 0;

    //cishu9 = 0;
    //cishu9pin = 0;

    //cishu10 = 0;
    //cishu10pin = 0;

    //cishu11 = 0;
    //cishu11pin = 0;

    //cishu12 = 0;
    //cishu12pin = 0;

    ////yq
    //cishu13 = 0;
    //cishu14 = 0;
    //cishu13pin = 0;
    //cishu14pin = 0;

    //cishu15 = 0;
    //cishu16 = 0;
    //cishu15pin = 0;
    //cishu16pin = 0;

    //cishu17 = 0;
    //cishu18 = 0;
    //cishu17pin = 0;
    //cishu18pin = 0;

    //cishu19 = 0;
    //cishu20 = 0;
    //cishu19pin = 0;
    //cishu20pin = 0;

    //cishu21 = 0;
    //cishu22 = 0;
    //cishu21pin = 0;
    //cishu22pin = 0;

    //cishu23 = 0;
    //cishu24 = 0;
    //cishu23pin = 0;
    //cishu24pin = 0;


    //cishu1Zhisun = 0;

    //cishu2Zhisun = 0;
    //cishu3Zhisun = 0;
    //cishu4Zhisun = 0;
    //cishu5Zhisun = 0;
    //cishu6Zhisun = 0;
    //cishu7Zhisun = 0;
    //cishu8Zhisun = 0;
    //cishu9Zhisun = 0;
    //cishu10Zhisun = 0;
    //cishu11Zhisun = 0;
    //cishu12Zhisun = 0;



}


 


void MainWindow::on_pushButton_7_clicked()
{
     CThostFtdcQryOrderField req = {0};
     memset(&req, 0, sizeof(req));
     strcpy(req.BrokerID, env.get("BrokerID"));
     strcpy(req.InvestorID, env.get("CTP_Account"));
     int showPushButton_7N = pUserApi->ReqQryOrder(&req,++iRequestID);
 }
//
//void MainWindow::on_pushButton_9_clicked()
//{
//     
//    if (ui->tableWT_2->rowCount() == 0)return;
//      int rowNumber = ui->tableWT_2->rowCount();
//        QString rowNumberS = QString::number(rowNumber);
//        for (int i = 0; i < rowNumber; i++) {
//        QString wth = ui->tableWT_2->item(i, 7)->text();
//        QString jys = ui->tableWT_2->item(i, 8)->text();
//        QString brokerid = env.get("BrokerID");
//        ptdUserSpi->ReqOrderAction(brokerid,wth,jys);
//      
//        }
//         
//
//}


void MainWindow::on_pushButton_11_clicked()
{
 
    // N 倍的
    Sleep(20000);

  CThostFtdcQryOrderField req = { 0 };
    memset(&req, 0, sizeof(req));
    strcpy(req.BrokerID, env.get("BrokerID"));
    strcpy(req.InvestorID, env.get("CTP_Account"));
  int showPushButton_7N = pUserApi->ReqQryOrder(&req, ++iRequestID);

    ui->lineEdit_111->setText(QString::asprintf("%d", showPushButton_7N));

    Sleep(2000);


   int rowi = ui->tableWT_3->rowCount();
    if (rowi == 0)
    {

        ui->lineEdit_45->setText(QString::fromLocal8Bit("没有委托和撤单信息"));

    }
    if (rowi > 0)
    {
        for (int i = 0; i < rowi; i++)
        {
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("全部成交"))
            {

                ui->lineEdit_45->setText(QString::fromLocal8Bit("全部成交"));
                ui->radioButtonPosition1Finish->setChecked(true);


            }
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("已撤单"))
            {

                ui->lineEdit_45->setText(QString::fromLocal8Bit("已撤单"));
            }

            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("部分成交"))
            {

                // 目前没有部分成交， 但是在这里留个位置。



            }
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("未成交"))
            {
                int countNum = -1;
                countNum = countNum + 1;

                ui->lineEdit_45->setText(QString::fromLocal8Bit("未成交"));


                QString wth = ui->tableWT_3->item(i, 7)->text();
                QString jys = ui->tableWT_3->item(i, 8)->text();
                QString brokerid = env.get("BrokerID");
                ptdUserSpi->ReqOrderAction(brokerid, wth, jys);

                QString buysell = ui->tableWT_3->item(i, 2)->text();
                QString openclose = ui->tableWT_3->item(i, 3)->text();

                QString ChineseWeituo = buysell + openclose;



                QString lx = "";
                if (ChineseWeituo == QString::fromLocal8Bit("买入开仓"))
                {
                    lx = "kd";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平昨"))
                {
                    lx = "pdz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平今"))
                {
                    lx = "pdj";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出开仓"))
                {
                    lx = "kk";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平昨"))
                {
                    lx = "pkz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平今"))
                {
                    lx = "pkj";
                }


                QString dmSecond = ui->tableWT_3->item(i, 1)->text();
                QString lxSecond = lx;
                QString lotsSecondStr = ui->tableWT_3->item(i, 4)->text();  // 这里我用了lotsSecond 来区别lots，以后处理部分撤单留口子。 
                QString priceLast = ui->tableWT_3->item(i, 5)->text(); // 当然这个还得加减价。 
                double lotsSecond = lotsSecondStr.toDouble();
                double priceYuan = priceLast.toDouble();

                QString PriceTickStr = "";

                int NumTemp = ui->tableHY->rowCount();


                for (int iHy = 0; iHy < (NumTemp - 1); iHy++)
                {

                    QString NameCmp = ui->tableHY->item(iHy, 0)->text();
                    if (NameCmp == dmSecond)
                    {
                        PriceTickStr = ui->tableHY->item(iHy, 3)->text();

                    }
                }
                double PriceTick = PriceTickStr.toDouble();
                double ChengShuBei = ui->lineEditChenShu->text().toDouble();

                double ZhuiJia = PriceTick * ChengShuBei;

                double pricenew;
                QString pricenewstr;





                if (lx == "kd") {

                    pricenew = priceYuan + ZhuiJia;

                }
                else if (lx == "pd") {     //普通多头平仓

                    pricenew = priceYuan + ZhuiJia;
                }
                else if (lx == "kk") {

                    pricenew = priceYuan - ZhuiJia;
                }
                else if (lx == "pk") {  //普通空头平仓

                    pricenew = priceYuan - ZhuiJia;
                }

                else if (lx == "pdj") {     //多头平仓平今

                    pricenew = priceYuan + ZhuiJia;
                }

                else if (lx == "pkj") {  //空头平仓平今

                    pricenew = priceYuan - ZhuiJia;
                }

                else if (lx == "pdz") {     //多头平仓平昨

                    pricenew = priceYuan + ZhuiJia;
                }

                else if (lx == "pkz") {  //空头平仓平昨

                    pricenew = priceYuan - ZhuiJia;

                }






                pricenewstr = QString::number(pricenew);

                QString QStringOutput = dmSecond + "," + lxSecond + "," + lotsSecondStr + "," + priceLast + "," + PriceTickStr + "," + pricenewstr;
                //emit sendDataWT_4(QStringOutput);
                ui->tableWT_4->insertRow(countNum);
                ui->tableWT_4->setItem(countNum, 0, new QTableWidgetItem(dmSecond));
                ui->tableWT_4->setItem(countNum, 1, new QTableWidgetItem(lxSecond));
                ui->tableWT_4->setItem(countNum, 2, new QTableWidgetItem(lotsSecondStr));
                ui->tableWT_4->setItem(countNum, 3, new QTableWidgetItem(priceLast));
                ui->tableWT_4->setItem(countNum, 4, new QTableWidgetItem(PriceTickStr));
                ui->tableWT_4->setItem(countNum, 5, new QTableWidgetItem(pricenewstr));

               // ui->lineEdit_45->setText(QStringOutput);
               //// 要不， 咱直接就在这下单了 ？气氛都到这了。。。



                CThostFtdcInputOrderField ord;
                memset(&ord, 0, sizeof(ord));
                strcpy_s(ord.BrokerID, env.get("BrokerID"));
                strcpy_s(ord.InvestorID, env.get("CTP_Account"));
                strcpy_s(ord.ExchangeID, "SHFE");

                strcpy_s(ord.InstrumentID, dmSecond.toStdString().data());
                ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价



                if (lx == "kd") {      //普通多头开仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//


                }
                else if (lx == "pd") {     //普通多头平仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//   

                }
                else if (lx == "kk") {  //普通空头开仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//

                }
                else if (lx == "pk") {  //普通空头平仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//

                }

                else if (lx == "pdj") {     //多头平仓平今
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;// 

                }

                else if (lx == "pkj") {  //空头平仓平今
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//

                }

                else if (lx == "pdz") {     //多头平仓平昨
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  

                }

                else if (lx == "pkz") {  //空头平仓平昨
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//


                }

                ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
                ord.LimitPrice = pricenew;
                ord.VolumeTotalOriginal = lotsSecond;
                ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
                ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
                ord.MinVolume = 1;
                ord.ContingentCondition = THOST_FTDC_CC_Immediately;
                ord.StopPrice = 0;
                ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
                ord.IsAutoSuspend = 0;
                pUserApi->ReqOrderInsert(&ord, ++iRequestID);

            }
        }
    }




}

void MainWindow::on_pushButton_12_clicked()
{


    CThostFtdcQryOrderField req = { 0 };
    memset(&req, 0, sizeof(req));
    strcpy(req.BrokerID, env.get("BrokerID"));
    strcpy(req.InvestorID, env.get("CTP_Account"));
    int showPushButton_7N = pUserApi->ReqQryOrder(&req, ++iRequestID);

    ui->lineEdit_111->setText(QString::asprintf("%d", showPushButton_7N));

    Sleep(3000);





    int rowi = ui->tableWT_3->rowCount();
    if (rowi == 0)
    {

        ui->lineEdit_45->setText(QString::fromLocal8Bit("没有委托和撤单信息"));

    }
    if (rowi > 0)
    {
        for (int i = 0; i < rowi; i++)
        {
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("全部成交"))
            {

                ui->lineEdit_45->setText(QString::fromLocal8Bit("全部成交"));
                ui->radioButtonPosition1Finish->setChecked(true);


            }
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("已撤单"))
            {

                ui->lineEdit_45->setText(QString::fromLocal8Bit("已撤单"));
            }

            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("部分成交"))
            {

                // 目前没有部分成交， 但是在这里留个位置。



            }
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("未成交"))
            {
                int countNum = -1;
                countNum = countNum + 1;

                ui->lineEdit_45->setText(QString::fromLocal8Bit("未成交"));


                QString wth = ui->tableWT_3->item(i, 7)->text();
                QString jys = ui->tableWT_3->item(i, 8)->text();
                QString brokerid = env.get("BrokerID");
                ptdUserSpi->ReqOrderAction(brokerid, wth, jys);

                QString buysell = ui->tableWT_3->item(i, 2)->text();
                QString openclose = ui->tableWT_3->item(i, 3)->text();

                QString ChineseWeituo = buysell + openclose;



                QString lx = "";
                if (ChineseWeituo == QString::fromLocal8Bit("买入开仓"))
                {
                    lx = "kd";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平昨"))
                {
                    lx = "pdz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平今"))
                {
                    lx = "pdj";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出开仓"))
                {
                    lx = "kk";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平昨"))
                {
                    lx = "pkz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平今"))
                {
                    lx = "pkj";
                }


                QString dmSecond = ui->tableWT_3->item(i, 1)->text();
                QString lxSecond = lx;
                QString lotsSecondStr = ui->tableWT_3->item(i, 4)->text();  // 这里我用了lotsSecond 来区别lots，以后处理部分撤单留口子。 
                QString priceLast = ui->tableWT_3->item(i, 5)->text(); // 当然这个还得加减价。 
                double lotsSecond = lotsSecondStr.toDouble();
                double priceYuan = priceLast.toDouble();

                QString PriceTickStr = "";

                int NumTemp = ui->tableHY->rowCount();


                for (int iHy = 0; iHy < (NumTemp - 1); iHy++)
                {

                    QString NameCmp = ui->tableHY->item(iHy, 0)->text();
                    if (NameCmp == dmSecond)
                    {
                        PriceTickStr = ui->tableHY->item(iHy, 3)->text();

                    }
                }
                double PriceTick = PriceTickStr.toDouble();
                double ChengShuBei = ui->lineEditChenShu->text().toDouble();
                double ZhuiJia = PriceTick * ChengShuBei;

                double pricenew;
                QString pricenewstr;





                if (lx == "kd") {

                    pricenew = priceYuan + ZhuiJia;

                }
                else if (lx == "pd") {     //普通多头平仓

                    pricenew = priceYuan + ZhuiJia;
                }
                else if (lx == "kk") {

                    pricenew = priceYuan - ZhuiJia;
                }
                else if (lx == "pk") {  //普通空头平仓

                    pricenew = priceYuan - ZhuiJia;
                }

                else if (lx == "pdj") {     //多头平仓平今

                    pricenew = priceYuan + ZhuiJia;
                }

                else if (lx == "pkj") {  //空头平仓平今

                    pricenew = priceYuan - ZhuiJia;
                }

                else if (lx == "pdz") {     //多头平仓平昨

                    pricenew = priceYuan + ZhuiJia;
                }

                else if (lx == "pkz") {  //空头平仓平昨

                    pricenew = priceYuan - ZhuiJia;

                }






                pricenewstr = QString::number(pricenew);

                QString QStringOutput = dmSecond + "," + lxSecond + "," + lotsSecondStr + "," + priceLast + "," + PriceTickStr + "," + pricenewstr;
                //emit sendDataWT_4(QStringOutput);
                ui->tableWT_4->insertRow(countNum);
                ui->tableWT_4->setItem(countNum, 0, new QTableWidgetItem(dmSecond));
                ui->tableWT_4->setItem(countNum, 1, new QTableWidgetItem(lxSecond));
                ui->tableWT_4->setItem(countNum, 2, new QTableWidgetItem(lotsSecondStr));
                ui->tableWT_4->setItem(countNum, 3, new QTableWidgetItem(priceLast));
                ui->tableWT_4->setItem(countNum, 4, new QTableWidgetItem(PriceTickStr));
                ui->tableWT_4->setItem(countNum, 5, new QTableWidgetItem(pricenewstr));

                ui->lineEdit_45->setText(QStringOutput);



                //// 要不， 咱直接就在这下单了 ？气氛都到这了。。。



                CThostFtdcInputOrderField ord;
                memset(&ord, 0, sizeof(ord));
                strcpy_s(ord.BrokerID, env.get("BrokerID"));
                strcpy_s(ord.InvestorID, env.get("CTP_Account"));
                strcpy_s(ord.ExchangeID, "SHFE");

                strcpy_s(ord.InstrumentID, dmSecond.toStdString().data());
                ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价



                if (lx == "kd") {      //普通多头开仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//


                }
                else if (lx == "pd") {     //普通多头平仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//   

                }
                else if (lx == "kk") {  //普通空头开仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//

                }
                else if (lx == "pk") {  //普通空头平仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//

                }

                else if (lx == "pdj") {     //多头平仓平今
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;// 

                }

                else if (lx == "pkj") {  //空头平仓平今
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//

                }

                else if (lx == "pdz") {     //多头平仓平昨
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  

                }

                else if (lx == "pkz") {  //空头平仓平昨
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//


                }

                ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
                ord.LimitPrice = pricenew;
                ord.VolumeTotalOriginal = lotsSecond;
                ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
                ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
                ord.MinVolume = 1;
                ord.ContingentCondition = THOST_FTDC_CC_Immediately;
                ord.StopPrice = 0;
                ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
                ord.IsAutoSuspend = 0;
                pUserApi->ReqOrderInsert(&ord, ++iRequestID);





            }


        }


    }




 }

void MainWindow::on_pushButton_13_clicked()
{
    
    //QString InsertData1 = ui->lineEdit_41->text();
    //double  PriceTick = ui->lineEdit_42->text().toDouble();
    //double ChengShu = ui->lineEditChenShu->text().toDouble();
    //double ZhuiJia = PriceTick * ChengShu;
    //QStringList InsertData1List = InsertData1.split(",");
    //QString dm = InsertData1List.at(0);
    //QString lx = InsertData1List.at(1);
    //QString lotsStr = InsertData1List.at(2);
    //QString  priceStr = InsertData1List.at(3);
    //int lots = lotsStr.toInt();
    //double priceYuan = priceStr.toDouble();
    //double price ;

    //CThostFtdcInputOrderField ord;
    //memset(&ord, 0, sizeof(ord));
    //strcpy_s(ord.BrokerID, env.get("BrokerID"));
    //strcpy_s(ord.InvestorID, env.get("CTP_Account"));
    //strcpy_s(ord.ExchangeID, "SHFE");

    //strcpy_s(ord.InstrumentID, dm.toStdString().data());
    //  
    ////这里群友们时候 OrderRef 可以用来操作自己下单的跟踪， 我现在是用交易所订单编号来控制的。 
    //// 这个等以后空了研究研究，现在不是重点。 
    //////strcpy_s(ord.OrderRef, ORDER_REF);

    //ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价
    // 
    //if (lx == "kd") {
    //    ord.Direction = THOST_FTDC_D_Buy;//
    //    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//
    //    price = priceYuan + ZhuiJia;

    //}
    //else if (lx == "pd") {     //普通多头平仓
    //    ord.Direction = THOST_FTDC_D_Buy;//
    //    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//   
    //    price = priceYuan + ZhuiJia;
    //}
    //else if (lx == "kk") {
    //    ord.Direction = THOST_FTDC_D_Sell;//
    //    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//
    //    price = priceYuan - ZhuiJia;
    //}
    //else if (lx == "pk") {  //普通空头平仓
    //    ord.Direction = THOST_FTDC_D_Sell;//
    //    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//
    //    price = priceYuan - ZhuiJia;
    //}

    //else if (lx == "pdj") {     //多头平仓平今
    //    ord.Direction = THOST_FTDC_D_Buy;//
    //    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;// 
    //    price = priceYuan + ZhuiJia;
    //}

    //else if (lx == "pkj") {  //空头平仓平今
    //    ord.Direction = THOST_FTDC_D_Sell;//
    //    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//
    //    price = priceYuan - ZhuiJia;
    //}

    //else if (lx == "pdz") {     //多头平仓平昨
    //    ord.Direction = THOST_FTDC_D_Buy;//
    //    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  
    //    price = priceYuan + ZhuiJia;
    //}

    //else if (lx == "pkz") {  //空头平仓平昨
    //    ord.Direction = THOST_FTDC_D_Sell;//
    //    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//
    //    price = priceYuan - ZhuiJia;

    //}


    //ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
    //ord.LimitPrice = price;
    //ord.VolumeTotalOriginal = lots;
    //ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
    //ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
    //ord.MinVolume = 1;
    //ord.ContingentCondition = THOST_FTDC_CC_Immediately;
    //ord.StopPrice = 0;
    //ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
    //ord.IsAutoSuspend = 0;
    // pUserApi->ReqOrderInsert(&ord, ++iRequestID);
  }



void MainWindow::on_pushButton_14_clicked()

{



    int rowi = ui->tableWT_2->rowCount();
    if (rowi == 0)
    {

        ui->lineEdit_45->setText(QString::fromLocal8Bit("没有委托和撤单信息"));

    }
    if (rowi > 0)
    {
          for (int i = 0; i < rowi; i++)
          {
               if (ui->tableWT_2->item(i, 6)->text() == QString::fromLocal8Bit("全部成交"))
               {
               
                   ui->lineEdit_45->setText(QString::fromLocal8Bit("全部成交"));
               }
               if (ui->tableWT_2->item(i, 6)->text() == QString::fromLocal8Bit("已撤单"))
               {

                   ui->lineEdit_45->setText(QString::fromLocal8Bit("已撤单"));
               }

               if (ui->tableWT_2->item(i, 6)->text() == QString::fromLocal8Bit("部分成交"))
               {

                   // 这里先完全照抄未成交，但是要留好空间， 万一需要， 下多手。 



               }
               if (ui->tableWT_2->item(i, 6)->text() == QString::fromLocal8Bit("未成交"))
               {
                   int countNum = -1;
                    countNum = countNum + 1;

                   ui->lineEdit_45->setText(QString::fromLocal8Bit("未成交"));


                   QString wth = ui->tableWT_2->item(i, 7)->text();
                   QString jys = ui->tableWT_2->item(i, 8)->text();
                   QString brokerid = env.get("BrokerID");
                     ptdUserSpi->ReqOrderAction(brokerid, wth, jys);

                     QString buysell =  ui->tableWT_2->item(i, 2)->text();
                     QString openclose =  ui->tableWT_2->item(i, 3)->text();

                     QString ChineseWeituo = buysell + openclose;



                     QString lx = "";
                     if (ChineseWeituo == QString::fromLocal8Bit("买入开仓"))
                     {
                         lx = "kd";
                     }
                     else if (ChineseWeituo == QString::fromLocal8Bit("买入平昨"))
                     {
                         lx = "pdz";
                     }
                     else if (ChineseWeituo == QString::fromLocal8Bit("买入平今"))
                     {
                         lx = "pdj";
                     }
                     else if (ChineseWeituo == QString::fromLocal8Bit("卖出开仓"))
                     {
                         lx = "kk";
                     }
                     else if (ChineseWeituo == QString::fromLocal8Bit("卖出平昨"))
                     {
                         lx = "pkz";
                     }
                     else if (ChineseWeituo == QString::fromLocal8Bit("卖出平今"))
                     {
                         lx = "pkj";
                     }


                     QString dmSecond = ui->tableWT_2->item(i,1)->text();
                     QString lxSecond = lx;
                     QString lotsSecondStr = ui->tableWT_2->item(i,4)->text();  // 这里我用了lotsSecond 来区别lots，以后处理部分撤单留口子。 
                     QString priceLast = ui->tableWT_2->item(i,5)->text(); // 当然这个还得加减价。 
                     double lotsSecond = lotsSecondStr.toDouble();
                     double priceYuan = priceLast.toDouble();

                     QString PriceTickStr = "";

                     int NumTemp = ui->tableHY->rowCount();

                    
                     for (int iHy = 0;iHy < (NumTemp-1);iHy++)
                     {

                         QString NameCmp = ui->tableHY->item(iHy, 0)->text();
                         if (NameCmp == dmSecond)
                         {
                             PriceTickStr = ui->tableHY->item(iHy, 3)->text();
                           
                         }
                     }
                     double PriceTick = PriceTickStr.toDouble();
                     double ChengShu = ui->lineEditChenShu->text().toDouble();
                     double ZhuiJia = PriceTick * ChengShu;

                     double pricenew;
                     QString pricenewstr;





                     if (lx == "kd") {
                        
                         pricenew = priceYuan + ZhuiJia;

                     }
                     else if (lx == "pd") {     //普通多头平仓
                        
                         pricenew = priceYuan + ZhuiJia;
                     }
                     else if (lx == "kk") {
                        
                         pricenew = priceYuan - ZhuiJia;
                     }
                     else if (lx == "pk") {  //普通空头平仓
                       
                         pricenew = priceYuan - ZhuiJia;
                     }

                     else if (lx == "pdj") {     //多头平仓平今
                        
                         pricenew = priceYuan + ZhuiJia;
                     }

                     else if (lx == "pkj") {  //空头平仓平今
                       
                         pricenew = priceYuan - ZhuiJia;
                     }

                     else if (lx == "pdz") {     //多头平仓平昨
                       
                         pricenew = priceYuan + ZhuiJia;
                     }

                     else if (lx == "pkz") {  //空头平仓平昨
                        
                         pricenew = priceYuan - ZhuiJia;

                     }





                    
                     pricenewstr = QString::number(pricenew);

                     QString QStringOutput = dmSecond + "," + lxSecond + "," + lotsSecondStr + "," + priceLast + "," + PriceTickStr + "," + pricenewstr;
                      //emit sendDataWT_4(QStringOutput);
                     ui->tableWT_4->insertRow(countNum);
                     ui->tableWT_4->setItem(countNum, 0, new QTableWidgetItem(dmSecond));
                     ui->tableWT_4->setItem(countNum, 1, new QTableWidgetItem(lxSecond));
                     ui->tableWT_4->setItem(countNum, 2, new QTableWidgetItem(lotsSecondStr));
                     ui->tableWT_4->setItem(countNum, 3, new QTableWidgetItem(priceLast));
                     ui->tableWT_4->setItem(countNum, 4, new QTableWidgetItem(PriceTickStr));
                     ui->tableWT_4->setItem(countNum, 5, new QTableWidgetItem(pricenewstr));

                     ui->lineEdit_45->setText(QStringOutput);



                     //// 要不， 咱直接就在这下单了 ？气氛都到这了。。。



                     CThostFtdcInputOrderField ord;
                     memset(&ord, 0, sizeof(ord));
                     strcpy_s(ord.BrokerID, env.get("BrokerID"));
                     strcpy_s(ord.InvestorID, env.get("CTP_Account"));
                     strcpy_s(ord.ExchangeID, "SHFE");

                     strcpy_s(ord.InstrumentID, dmSecond.toStdString().data());
                     ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价
                     


                     if (lx == "kd") {      //普通多头开仓
                         ord.Direction = THOST_FTDC_D_Buy;//
                         ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//
                        

                     }
                     else if (lx == "pd") {     //普通多头平仓
                         ord.Direction = THOST_FTDC_D_Buy;//
                         ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//   
                        
                     }
                     else if (lx == "kk") {  //普通空头开仓
                         ord.Direction = THOST_FTDC_D_Sell;//
                         ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//
                         
                     }
                     else if (lx == "pk") {  //普通空头平仓
                         ord.Direction = THOST_FTDC_D_Sell;//
                         ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//
                         
                     }

                     else if (lx == "pdj") {     //多头平仓平今
                         ord.Direction = THOST_FTDC_D_Buy;//
                         ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;// 
                        
                     }

                     else if (lx == "pkj") {  //空头平仓平今
                         ord.Direction = THOST_FTDC_D_Sell;//
                         ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//
                        
                     }

                     else if (lx == "pdz") {     //多头平仓平昨
                         ord.Direction = THOST_FTDC_D_Buy;//
                         ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  
                        
                     }

                     else if (lx == "pkz") {  //空头平仓平昨
                         ord.Direction = THOST_FTDC_D_Sell;//
                         ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//
                        

                     }

                     ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
                     ord.LimitPrice = pricenew;
                     ord.VolumeTotalOriginal = lotsSecond;
                     ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
                     ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
                     ord.MinVolume = 1;
                     ord.ContingentCondition = THOST_FTDC_CC_Immediately;
                     ord.StopPrice = 0;
                     ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
                     ord.IsAutoSuspend = 0;
                     pUserApi->ReqOrderInsert(&ord, ++iRequestID);





               }


           }


    }

}

//
//void MainWindow::on_pushButton_15_clicked()
//
//{
//
//    QString Name1 = ui->tableHQ_2->item(0, 0)->text();
//    QByteArray Name1Array = Name1.toLatin1();
//    char *Name1Char = Name1Array.data();
//   
//    QString Name2 = ui->tableHQ_2->item(1, 0)->text();
//    QByteArray Name2Array = Name2.toLatin1();
//    char*Name2Char = Name2Array.data();
//
//    QString Name3 = ui->tableHQ_2->item(2, 0)->text();
//    QByteArray Name3Array = Name3.toLatin1();
//    char*Name3Char = Name3Array.data();
//
//    QString Name4 = ui->tableHQ_2->item(3, 0)->text();
//    QByteArray Name4Array = Name4.toLatin1();
//    char* Name4Char = Name4Array.data();
//
//    QString Name5 = ui->tableHQ_2->item(4, 0)->text();
//    QByteArray Name5Array = Name5.toLatin1();
//    char* Name5Char = Name5Array.data();
//
//    QString Name6 = ui->tableHQ_2->item(5, 0)->text();
//    QByteArray Name6Array = Name6.toLatin1();
//    char* Name6Char = Name6Array.data();
//
//    
//    CThostFtdcQryInstrumentField req;
//    memset(&req, 0, sizeof(req));
//
//    strcpy(req.InstrumentID, Name1Char);
//    int QryInstrumentNum = pUserApi->ReqQryInstrument(&req, ++iRequestID);
//
//    strcpy(req.InstrumentID, Name2Char);
//    QryInstrumentNum = pUserApi->ReqQryInstrument(&req, ++iRequestID);
//
//    strcpy(req.InstrumentID, Name3Char);
//    QryInstrumentNum = pUserApi->ReqQryInstrument(&req, ++iRequestID);
//
//    strcpy(req.InstrumentID, Name4Char);
//     QryInstrumentNum = pUserApi->ReqQryInstrument(&req, ++iRequestID);
//
//    strcpy(req.InstrumentID, Name5Char);
//    QryInstrumentNum = pUserApi->ReqQryInstrument(&req, ++iRequestID);
//
//    strcpy(req.InstrumentID, Name6Char);
//     QryInstrumentNum = pUserApi->ReqQryInstrument(&req, ++iRequestID);
//
//
//
//
//    if (QryInstrumentNum == -1)
//    {
//
//        ui->lineEdit_25->setText(QString::fromLocal8Bit("合约没有显示"));
//    }
//    if (QryInstrumentNum  == 0)
//    {
//
//        ui->lineEdit_25->setText(QString::fromLocal8Bit("合约正常显示"));
//    }
//  
//
//
//}
//
//
//

void MainWindow::on_pushButton_16_clicked()
{
    ui->tableWT_2->setRowCount(0);
}


void MainWindow::on_pushButton_17_clicked()
{
    ui->tableWT_4->setRowCount(0);
}


void MainWindow::ReceiveCC(QString Tick)
{
    QStringList strlist = Tick.split(",");
    QString lx;
    if(strlist.at(1)=="2"){
        lx = QString::fromLocal8Bit("买");
    }
    else if(strlist.at(1)=="3"){
        lx = QString::fromLocal8Bit("卖");
    }
    int row=ui->tableCC_2->rowCount();
    ui->tableCC_2->insertRow(row);
    ui->tableCC_2->setItem(row,0,new QTableWidgetItem(strlist.at(0)));
    ui->tableCC_2->setItem(row,1,new QTableWidgetItem(lx));
    ui->tableCC_2->setItem(row,2,new QTableWidgetItem(strlist.at(2)));
    ui->tableCC_2->setItem(row,3,new QTableWidgetItem(strlist.at(3)));


    int rowCC_3 = ui->tableCC_3->rowCount();
    ui->tableCC_3->insertRow(rowCC_3);
    ui->tableCC_3->setItem(rowCC_3, 0, new QTableWidgetItem(strlist.at(0)));
    ui->tableCC_3->setItem(rowCC_3, 1, new QTableWidgetItem(lx));
    ui->tableCC_3->setItem(rowCC_3, 2, new QTableWidgetItem(strlist.at(2)));
    ui->tableCC_3->setItem(rowCC_3, 3, new QTableWidgetItem(strlist.at(3)));

}


void MainWindow::ReceiveZJ(QString Tick)
{
    QStringList strlist = Tick.split(",");
    int row=ui->tableZJ_2->rowCount();
    ui->tableZJ_2->insertRow(row);
    ui->tableZJ_2->setItem(row,0,new QTableWidgetItem(strlist.at(0)));
    ui->tableZJ_2->setItem(row,1,new QTableWidgetItem(strlist.at(1)));
    ui->tableZJ_2->setItem(row,2,new QTableWidgetItem(strlist.at(2)));
    ui->tableZJ_2->setItem(row,3,new QTableWidgetItem(strlist.at(3)));
    ui->tableZJ_2->setItem(row,4,new QTableWidgetItem(strlist.at(4)));
}

void MainWindow::ReceiveHY(QString Tick)
{
    QStringList strlist = Tick.split(",");
    int row=ui->tableHY->rowCount();
    ui->tableHY->insertRow(row);
    ui->tableHY->setItem(row,0,new QTableWidgetItem(strlist.at(0)));
    ui->tableHY->setItem(row,1,new QTableWidgetItem(strlist.at(1)));
    ui->tableHY->setItem(row,2,new QTableWidgetItem(strlist.at(2)));
    ui->tableHY->setItem(row,3,new QTableWidgetItem(strlist.at(3)));

}

void MainWindow::OnWTmenu(const QPoint &pt)
{
    qDebug()<<"onwtmenu";
    QMenu menu;
    menu.addAction(ui->actioncd);
    menu.addAction(ui->actioncdbu);
   // menu.exec(ui->tableWT_2->mapToGlobal(pt));
    menu.exec(ui->tableWT_3->mapToGlobal(pt));
}

void MainWindow::ct()
{
    if(ui->tableWT_3->rowCount()==0)return;
    int i = ui->tableWT_3->currentIndex().row();
    QString wth = ui->tableWT_3->item(i,7)->text();
    QString jys = ui->tableWT_3->item(i,8)->text();
    QString brokerid = env.get("BrokerID");

    qDebug()<<wth;
    qDebug()<<jys;

    if(wth == "")return;

    ptdUserSpi->ReqOrderAction(brokerid,wth,jys);
}
void MainWindow::cdbu()
{
    if (ui->tableWT_3->rowCount() == 0)return;
    int i = ui->tableWT_3->currentIndex().row();




    QString wth = ui->tableWT_3->item(i, 7)->text();
    QString jys = ui->tableWT_3->item(i, 8)->text();
    QString brokerid = env.get("BrokerID");

 
    if (wth == "")return;

    ptdUserSpi->ReqOrderAction(brokerid, wth, jys);


    int countNum = -1;
    countNum = countNum + 1;

    QString buysell = ui->tableWT_3->item(i, 2)->text();
    QString openclose = ui->tableWT_3->item(i, 3)->text();

    QString ChineseWeituo = buysell + openclose;



    QString lx = "";
    if (ChineseWeituo == QString::fromLocal8Bit("买入开仓"))
    {
        lx = "kd";
    }
    else if (ChineseWeituo == QString::fromLocal8Bit("买入平昨"))
    {
        lx = "pdz";
    }
    else if (ChineseWeituo == QString::fromLocal8Bit("买入平今"))
    {
        lx = "pdj";
    }
    else if (ChineseWeituo == QString::fromLocal8Bit("卖出开仓"))
    {
        lx = "kk";
    }
    else if (ChineseWeituo == QString::fromLocal8Bit("卖出平昨"))
    {
        lx = "pkz";
    }
    else if (ChineseWeituo == QString::fromLocal8Bit("卖出平今"))
    {
        lx = "pkj";
    }


    QString dmSecond = ui->tableWT_3->item(i, 1)->text();
    QString lxSecond = lx;
    QString lotsSecondStr = ui->tableWT_3->item(i, 4)->text();  // 这里我用了lotsSecond 来区别lots，以后处理部分撤单留口子。 
    QString priceLast = ui->tableWT_3->item(i, 5)->text(); // 当然这个还得加减价。 
    double lotsSecond = lotsSecondStr.toDouble();
    double priceYuan = priceLast.toDouble();

    QString PriceTickStr = "";

    int NumTemp = ui->tableHY->rowCount();


    for (int iHy = 0; iHy < (NumTemp - 1); iHy++)
    {

        QString NameCmp = ui->tableHY->item(iHy, 0)->text();
        if (NameCmp == dmSecond)
        {
            PriceTickStr = ui->tableHY->item(iHy, 3)->text();

        }
    }
    double PriceTick = PriceTickStr.toDouble();
    double ChengShu = ui->lineEditChenShu->text().toDouble();
    double ZhuiJia = PriceTick * ChengShu;

    double pricenew;
    QString pricenewstr;





    if (lx == "kd") {

        pricenew = priceYuan + ZhuiJia;

    }
    else if (lx == "pd") {     //普通多头平仓

        pricenew = priceYuan + ZhuiJia;
    }
    else if (lx == "kk") {

        pricenew = priceYuan - ZhuiJia;
    }
    else if (lx == "pk") {  //普通空头平仓

        pricenew = priceYuan - ZhuiJia;
    }

    else if (lx == "pdj") {     //多头平仓平今

        pricenew = priceYuan + ZhuiJia;
    }

    else if (lx == "pkj") {  //空头平仓平今

        pricenew = priceYuan - ZhuiJia;
    }

    else if (lx == "pdz") {     //多头平仓平昨

        pricenew = priceYuan + ZhuiJia;
    }

    else if (lx == "pkz") {  //空头平仓平昨

        pricenew = priceYuan - ZhuiJia;

    }






    pricenewstr = QString::number(pricenew);

    QString QStringOutput = dmSecond + "," + lxSecond + "," + lotsSecondStr + "," + priceLast + "," + PriceTickStr + "," + pricenewstr;
    //emit sendDataWT_4(QStringOutput);
    ui->tableWT_4->insertRow(countNum);
    ui->tableWT_4->setItem(countNum, 0, new QTableWidgetItem(dmSecond));
    ui->tableWT_4->setItem(countNum, 1, new QTableWidgetItem(lxSecond));
    ui->tableWT_4->setItem(countNum, 2, new QTableWidgetItem(lotsSecondStr));
    ui->tableWT_4->setItem(countNum, 3, new QTableWidgetItem(priceLast));
    ui->tableWT_4->setItem(countNum, 4, new QTableWidgetItem(PriceTickStr));
    ui->tableWT_4->setItem(countNum, 5, new QTableWidgetItem(pricenewstr));





    //// 要不， 咱直接就在这下单了 ？气氛都到这了。。。
    Sleep(5000);


    CThostFtdcInputOrderField ord;
    memset(&ord, 0, sizeof(ord));
    strcpy_s(ord.BrokerID, env.get("BrokerID"));
    strcpy_s(ord.InvestorID, env.get("CTP_Account"));
    strcpy_s(ord.ExchangeID, "SHFE");

    strcpy_s(ord.InstrumentID, dmSecond.toStdString().data());
    ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价



    if (lx == "kd") {      //普通多头开仓
        ord.Direction = THOST_FTDC_D_Buy;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//


    }
    else if (lx == "pd") {     //普通多头平仓
        ord.Direction = THOST_FTDC_D_Buy;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//   

    }
    else if (lx == "kk") {  //普通空头开仓
        ord.Direction = THOST_FTDC_D_Sell;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//

    }
    else if (lx == "pk") {  //普通空头平仓
        ord.Direction = THOST_FTDC_D_Sell;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//

    }

    else if (lx == "pdj") {     //多头平仓平今
        ord.Direction = THOST_FTDC_D_Buy;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;// 

    }

    else if (lx == "pkj") {  //空头平仓平今
        ord.Direction = THOST_FTDC_D_Sell;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//

    }

    else if (lx == "pdz") {     //多头平仓平昨
        ord.Direction = THOST_FTDC_D_Buy;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  

    }

    else if (lx == "pkz") {  //空头平仓平昨
        ord.Direction = THOST_FTDC_D_Sell;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//


    }

    ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
    ord.LimitPrice = pricenew;
    ord.VolumeTotalOriginal = lotsSecond;
    ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
    ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
    ord.MinVolume = 1;
    ord.ContingentCondition = THOST_FTDC_CC_Immediately;
    ord.StopPrice = 0;
    ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
    ord.IsAutoSuspend = 0;
    pUserApi->ReqOrderInsert(&ord, ++iRequestID);












}
void MainWindow::on_pushButton_4_clicked()
{
    CThostFtdcReqUserLoginField req ;
    memset(&req, 0, sizeof(req));
    strcpy(req.BrokerID,env.get("BrokerID"));
    strcpy(req.UserID,env.get("CTP_Account"));
    strcpy(req.Password,env.get("CTP_Password"));
    int iResult = pUserApi->ReqUserLogin(&req, ++iRequestID);

    if (iResult == -1)
    {

        ui->lineEdit_22->setText(QString::fromLocal8Bit("账户没有登录"));
    }
    if (iResult == 0)
    {

        ui->lineEdit_22->setText(QString::fromLocal8Bit("账户登录成功"));
    }
    
}

void MainWindow::on_pushButton_3_clicked()
{
    QString dm = ui->lineEditDm->text();
    int lots = ui->lineEditSl->text().toInt();
    QString lx;
    double Wtprice;
    double Sjprice;
    double Xjprice;
    int index = ui->comboBoxxd->currentIndex();
 
    if(ui->radioButtonxj->isChecked()){
        if(index ==0){
            lx ="kd";
            Xjprice = ui->lineEditXj->text().toDouble();
            Wtprice = Xjprice;
        }
        else if(index ==1){
            lx ="pd";
            Xjprice = ui->lineEditXj->text().toDouble();
            Wtprice = Xjprice;
        }
        else if(index ==2){
            lx ="kk";
            Xjprice = ui->lineEditXj->text().toDouble();
            Wtprice = Xjprice;
        }
        else if(index ==3){
            lx ="pk";
            Xjprice = ui->lineEditXj->text().toDouble();
            Wtprice = Xjprice;
        }

        else if (index == 4) {
            lx = "pdj";
            Xjprice = ui->lineEditXj->text().toDouble();
            Wtprice = Xjprice;
        }
        else if (index == 5) {
            lx = "pkj";
            Xjprice = ui->lineEditXj->text().toDouble();
            Wtprice = Xjprice;
        }
        else if (index == 6) {
            lx = "pdz";
            Xjprice = ui->lineEditXj->text().toDouble();
            Wtprice = Xjprice;
        }
        else if (index == 7) {
            lx = "pkz";
            Xjprice = ui->lineEditXj->text().toDouble();
            Wtprice = Xjprice;
        }





    }

    ptdUserSpi->ReqOrderInsert(dm,lx,lots,Wtprice);

    if (ui->RadioCheDanBuDan->isChecked())
    {
    QTimer* timer2 = new QTimer;
    connect(timer2, &QTimer::timeout, this, [&]() {


        ui->pushButton_29->click();
        });
   int  CDSeconds = ui->lineEdit_30->text().toInt();
    timer2->setSingleShot(true);
    timer2->start(CDSeconds);
    }
}





/// WK
void MainWindow::on_pushButton_5_clicked()
{
        this->close();
}


void MainWindow::ReceiveWKFastRtn(QString WKWTTick)
{
   
     QStringList strlist = WKWTTick.split(",");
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
    

     for (int i = 0; i < ui->tableWT_3->rowCount(); i++)
     {
         if (ui->tableWT_3->item(i, 7)->text() == strlist.at(7)) {
             ui->tableWT_3->setItem(i, 0, new QTableWidgetItem(strlist.at(0)));
             ui->tableWT_3->setItem(i, 1, new QTableWidgetItem(strlist.at(1)));
             ui->tableWT_3->setItem(i, 2, new QTableWidgetItem(buysell));
             ui->tableWT_3->setItem(i, 3, new QTableWidgetItem(openclose));
             ui->tableWT_3->setItem(i, 4, new QTableWidgetItem(strlist.at(4)));
             ui->tableWT_3->setItem(i, 5, new QTableWidgetItem(strlist.at(5)));
             ui->tableWT_3->setItem(i, 6, new QTableWidgetItem(strlist.at(6)));
             ui->tableWT_3->setItem(i, 7, new QTableWidgetItem(strlist.at(7)));
             ui->tableWT_3->setItem(i, 8, new QTableWidgetItem(strlist.at(8)));
             ui->tableWT_3->setItem(i, 9, new QTableWidgetItem(strlist.at(9)));
             return;
         }

     }

     int row = ui->tableWT_3->rowCount();
     ui->tableWT_3->insertRow(row);
     ui->tableWT_3->setItem(row, 0, new QTableWidgetItem(strlist.at(0)));
     ui->tableWT_3->setItem(row, 1, new QTableWidgetItem(strlist.at(1)));
     ui->tableWT_3->setItem(row, 2, new QTableWidgetItem(buysell));
     ui->tableWT_3->setItem(row, 3, new QTableWidgetItem(openclose));
     ui->tableWT_3->setItem(row, 4, new QTableWidgetItem(strlist.at(4)));
     ui->tableWT_3->setItem(row, 5, new QTableWidgetItem(strlist.at(5)));
     ui->tableWT_3->setItem(row, 6, new QTableWidgetItem(strlist.at(6)));
     ui->tableWT_3->setItem(row, 7, new QTableWidgetItem(strlist.at(7)));
     ui->tableWT_3->setItem(row, 8, new QTableWidgetItem(strlist.at(8)));
     ui->tableWT_3->setItem(row, 9, new QTableWidgetItem(strlist.at(9)));
        
}


void MainWindow::ReceiveWKActionRtn(QString WKActionStr)
{




}



void MainWindow::ReceiveWKSecondOrder(QString WKActionStr)
{
  
    QString ActionStr = WKActionStr;
 // ui->lineEdit_40->setText(ActionStr);
  QStringList SecondOrderList = ActionStr.split(",");
  QString buysell = "";
  QString openclose = "";
   if (SecondOrderList.at(2) == "0") {
      buysell = QString::fromLocal8Bit("买入");
  }
  else {
      buysell = QString::fromLocal8Bit("卖出");
  }

  if (SecondOrderList.at(3) == "0") {
      openclose = QString::fromLocal8Bit("开仓");
  }
  else if (SecondOrderList.at(3) == "4") {
      openclose = QString::fromLocal8Bit("平昨");
  }
  else {
      openclose = QString::fromLocal8Bit("平今");
  }
  QString ChineseWeituo = buysell + openclose;
  QString lx = "";
  if (ChineseWeituo == QString::fromLocal8Bit("买入开仓"))
  {
      lx = "kd";
    }
  else if (ChineseWeituo == QString::fromLocal8Bit("买入平昨"))
  {
      lx = "pdz";
  }
  else if (ChineseWeituo == QString::fromLocal8Bit("买入平今"))
  {
      lx = "pdj";
  }
  else if (ChineseWeituo == QString::fromLocal8Bit("卖出开仓"))
  {
      lx = "kk";
  }
  else if (ChineseWeituo == QString::fromLocal8Bit("卖出平昨"))
  {
      lx = "pkz";
  }
  else if (ChineseWeituo == QString::fromLocal8Bit("卖出平今"))
  {
      lx = "pkj";
  }
  QString dmSecond = SecondOrderList.at(1);
  QString lxSecond = lx;
  QString lotsSecondStr = SecondOrderList.at(4);
  QString priceSecond = SecondOrderList.at(5); // 当然这个还得加减价。 
  CThostFtdcQryInstrumentField req;
  memset(&req, 0, sizeof(req));
  strcpy(req.InstrumentID, dmSecond.toStdString().data());
  pUserApi->ReqQryInstrument(&req, ++iRequestID);

  QString PrepareInsert = dmSecond + "," + lxSecond + "," + lotsSecondStr + "," + priceSecond;
  //ui->lineEdit_41->setText(PrepareInsert);
}

void MainWindow::ReceivehyWK(QString HyTick)
{
    QString Receivehy = HyTick;
    QStringList ReceivehyList = Receivehy.split(",");
            QString PriceTick = ReceivehyList.at(3);
           
    double ChengShuStr = ui->lineEditChenShu->text().toDouble();


}

void MainWindow::ReceiveDataWT_4(QString DataWT_4)
{
   
    QStringList strlist = DataWT_4.split(",");
    int row = ui->tableWT_4->rowCount();

    ui->tableWT_4->insertRow(row);
    ui->tableWT_4->setItem(row, 0, new QTableWidgetItem(strlist.at(0)));
    ui->tableWT_4->setItem(row, 1, new QTableWidgetItem(strlist.at(1)));
    ui->tableWT_4->setItem(row, 2, new QTableWidgetItem(strlist.at(2)));
    ui->tableWT_4->setItem(row, 3, new QTableWidgetItem(strlist.at(3)));
    ui->tableWT_4->setItem(row, 4, new QTableWidgetItem(strlist.at(4)));
}








//
//
//void MainWindow::getSinaData()
//{
//    QNetworkRequest *req = new QNetworkRequest();
//
//    QString bumStr = "http://stock2.finance.sina.com.cn/futures/api/json.php/CffexFuturesService.getCffexFuturesMiniKLine15m?symbol=if1906";
//
//    req->setUrl(QUrl(bumStr));
//    req->setRawHeader("Referer","https://finance.sina.com.cn");
//    manager->get(*req);
//
//
//
//}

////
////void MainWindow::initPlot()
////{
////    QCPFinancial *financial = new QCPFinancial(ui->widget_4->xAxis, ui->widget_4->yAxis);
////    financial->setName("日K");
////    financial->setBrushPositive(QColor(255, 43, 82));
////    financial->setPenPositive(QColor(255, 43, 82));
////    financial->setBrushNegative(QColor(1, 200, 95));
////    financial->setPenNegative(QColor(1, 200, 95));
////    financial->data()->set(datas);
////
////    //QCPGraph *graph = ui->widget_4->addGraph(ui->widget_4->xAxis, ui->widget_4->yAxis);
////    ui->widget_4->setInteraction( QCP::iRangeDrag , true);
////    ui->widget_4->setInteraction(QCP::iRangeZoom, true);
////    ui->widget_4->axisRect()->setRangeDrag(Qt::Horizontal);
////    ui->widget_4->rescaleAxes();
////
////    //ui->widget_4->yAxis->scaleRange(0.5, ui->widget_4->yAxis->range().center());
////    ui->widget_4->xAxis->scaleRange(0.3, ui->widget_4->xAxis->range().center());
////    ui->widget_4->replot();
////
////}
//void MainWindow::finishedSlot(QNetworkReply *rep)
//{
//    //ui->setupUi(this);
//
//    if(rep->error() == QNetworkReply::NoError){
//        QByteArray byte = rep->readAll();
//        QString str(byte);
//        qDebug()<<str;
//        double KeyTime;
//        double Open,High,Low,Close;
//        int Vol;
//        QJsonParseError *error = new QJsonParseError();
//        QJsonDocument doc= QJsonDocument::fromJson(byte,error);
//
//        if(error->error ==QJsonParseError::NoError){
//            if(doc.isArray()){
//                QJsonArray array = doc.array();
//                int size = array.size();
//                for(int i =0;i<size;i++){
//                    QJsonValue va = array.at(i);
//                    if(va.isArray()){
//                        QJsonArray array1 = va.toArray();
//                        KeyTime = array1.at(0).toDouble();
//                        Open = array1.at(1).toDouble();
//                        High  =array1.at(2).toDouble();
//                        Low = array1.at(3).toDouble();
//                        Close  =array1.at(4).toDouble();
//                        Vol = array1.at(5).toInt();
//
//                        QCPFinancialData data;
//                        data.key = i;
//                        data.open = array1.at(1).toString().toDouble();
//                        data.close = array1.at(4).toString().toDouble();
//                        data.low = array1.at(3).toString().toDouble();
//                        data.high = array1.at(2).toString().toDouble();
//                        datas.add(data);
//                    }
//                }
//
//
//            }
//        }
//    }
//    else
//        qDebug()<<"error"<<rep->error();
//    initPlot();
//}
//


void MainWindow::on_pushButton_28_clicked()
{


}
//
//void MainWindow::on_pushButton_30_clicked()
//{
//    // 正常撤补来4次，再来一次兜底
//
//    QTimer* timer2 = new QTimer;
//    connect(timer2, &QTimer::timeout, this, [&]() {
//
//
//        ui->pushButton_29->click();
//        });
//    timer2->setSingleShot(true);
//    timer2->start(5000);
//
//
//
//    QTimer* timer3 = new QTimer;
//    connect(timer3, &QTimer::timeout, this, [&]() {
//
//
//        ui->pushButton_29->click();
//        });
//    timer3->setSingleShot(true);
//    timer3->start(5000);
//
//
//    QTimer* timer4 = new QTimer;
//    connect(timer4, &QTimer::timeout, this, [&]() {
//
//
//        ui->pushButton_29->click();
//        });
//    timer4->setSingleShot(true);
//    timer4->start(15000);
//
//
//
//    QTimer* timer5 = new QTimer;
//    connect(timer5, &QTimer::timeout, this, [&]() {
//
//
//        ui->pushButton_29->click();
//        });
//    timer5->setSingleShot(true);
//    timer5->start(25000);
//
//
//
//
//    QTimer* timer6 = new QTimer;
//    connect(timer6, &QTimer::timeout, this, [&]() {
//
//
//        ui->pushButton_11->click();
//        });
//    timer6->setSingleShot(true);
//    timer6->start(35000);
//
//
//
//
//}
//


void MainWindow::on_pushButton_29_clicked()
{


    CThostFtdcQryOrderField req = { 0 };
    memset(&req, 0, sizeof(req));
    strcpy(req.BrokerID, env.get("BrokerID"));
    strcpy(req.InvestorID, env.get("CTP_Account"));
    int showPushButton_7N = pUserApi->ReqQryOrder(&req, ++iRequestID);

   




    int rowi = ui->tableWT_3->rowCount();
    if (rowi == 0)
    {

        ui->lineEdit_45->setText(QString::fromLocal8Bit("没有委托和撤单信息"));

    }
    if (rowi > 0)
    {
        for (int i = 0; i < rowi; i++)
        {
            
            
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("全部成交"))
            {

                ui->lineEdit_45->setText(QString::fromLocal8Bit("全部成交"));
               


            }
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("已撤单"))
            {

                ui->lineEdit_45->setText(QString::fromLocal8Bit("已撤单"));
            }

            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("部分成交"))
            {


                int countNum = -1;
                countNum = countNum + 1;

                ui->lineEdit_45->setText(QString::fromLocal8Bit("部分成交"));


                QString wth = ui->tableWT_3->item(i, 7)->text();
                QString jys = ui->tableWT_3->item(i, 8)->text();

                QString brokerid = env.get("BrokerID");
                ptdUserSpi->ReqOrderAction(brokerid, wth, jys);

                QString buysell = ui->tableWT_3->item(i, 2)->text();
                QString openclose = ui->tableWT_3->item(i, 3)->text();

                QString ChineseWeituo = buysell + openclose;



                QString lx = "";
                if (ChineseWeituo == QString::fromLocal8Bit("买入开仓"))
                {
                    lx = "kd";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平昨"))
                {
                    lx = "pdz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平今"))
                {
                    lx = "pdj";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出开仓"))
                {
                    lx = "kk";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平昨"))
                {
                    lx = "pkz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平今"))
                {
                    lx = "pkj";
                }

                //部分成交后， 再开仓手数用剩余手数
                QString dmSecond = ui->tableWT_3->item(i, 1)->text();
                QString lxSecond = lx;
                //2023年7月18日这里修改单量。
                QString lotsSecondStr = ui->tableWT_3->item(i, 9)->text();  // 这里我用了lotsSecond 来区别lots，以后处理部分撤单留口子。 
                QString priceLast = ui->tableWT_3->item(i, 5)->text(); // 当然这个还得加减价。 
                double lotsSecond = lotsSecondStr.toDouble();
                double priceYuan = priceLast.toDouble();

                QString PriceTickStr = "";

                int NumTemp = ui->tableHY->rowCount();


                for (int iHy = 0; iHy < (NumTemp - 1); iHy++)
                {

                    QString NameCmp = ui->tableHY->item(iHy, 0)->text();
                    if (NameCmp == dmSecond)
                    {
                        PriceTickStr = ui->tableHY->item(iHy, 3)->text();

                    }
                }
                double PriceTick = PriceTickStr.toDouble();
                double ChengShu = ui->lineEditChenShu->text().toDouble();
                double ZhuiJia = PriceTick * ChengShu;

                double pricenew;
                QString pricenewstr;


                if (lx == "kd") {

                    pricenew = priceYuan + ZhuiJia;

                }
                else if (lx == "pd") {     //普通多头平仓

                    pricenew = priceYuan + ZhuiJia;
                }
                else if (lx == "kk") {

                    pricenew = priceYuan - ZhuiJia;
                }
                else if (lx == "pk") {  //普通空头平仓

                    pricenew = priceYuan - ZhuiJia;
                }

                else if (lx == "pdj") {     //多头平仓平今

                    pricenew = priceYuan + ZhuiJia;
                }

                else if (lx == "pkj") {  //空头平仓平今

                    pricenew = priceYuan - ZhuiJia;
                }

                else if (lx == "pdz") {     //多头平仓平昨

                    pricenew = priceYuan + ZhuiJia;
                }

                else if (lx == "pkz") {  //空头平仓平昨

                    pricenew = priceYuan - ZhuiJia;

                }






                pricenewstr = QString::number(pricenew);

                QString QStringOutput = dmSecond + "," + lxSecond + "," + lotsSecondStr + "," + priceLast + "," + PriceTickStr + "," + pricenewstr;
                
                ui->tableWT_4->insertRow(countNum);
                ui->tableWT_4->setItem(countNum, 0, new QTableWidgetItem(dmSecond));
                ui->tableWT_4->setItem(countNum, 1, new QTableWidgetItem(lxSecond));
                ui->tableWT_4->setItem(countNum, 2, new QTableWidgetItem(lotsSecondStr));
                ui->tableWT_4->setItem(countNum, 3, new QTableWidgetItem(priceLast));
                ui->tableWT_4->setItem(countNum, 4, new QTableWidgetItem(PriceTickStr));
                ui->tableWT_4->setItem(countNum, 5, new QTableWidgetItem(pricenewstr));
                   ui->lineEdit_45->setText(QStringOutput);



                

                CThostFtdcInputOrderField ord;
                memset(&ord, 0, sizeof(ord));
                strcpy_s(ord.BrokerID, env.get("BrokerID"));
                strcpy_s(ord.InvestorID, env.get("CTP_Account"));
                strcpy_s(ord.ExchangeID, "SHFE");

                strcpy_s(ord.InstrumentID, dmSecond.toStdString().data());
                ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价



                if (lx == "kd") {      //普通多头开仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//


                }
                else if (lx == "pd") {     //普通多头平仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//   

                }
                else if (lx == "kk") {  //普通空头开仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//

                }
                else if (lx == "pk") {  //普通空头平仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//

                }

                else if (lx == "pdj") {     //多头平仓平今
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;// 

                }

                else if (lx == "pkj") {  //空头平仓平今
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//

                }

                else if (lx == "pdz") {     //多头平仓平昨
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  

                }

                else if (lx == "pkz") {  //空头平仓平昨
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//


                }

                ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
                ord.LimitPrice = pricenew;
                ord.VolumeTotalOriginal = lotsSecond;
                ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
                ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
                ord.MinVolume = 1;
                ord.ContingentCondition = THOST_FTDC_CC_Immediately;
                ord.StopPrice = 0;
                ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
                ord.IsAutoSuspend = 0;
                pUserApi->ReqOrderInsert(&ord, ++iRequestID);






            }
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("未成交"))
            {


                int countNum = -1;
                countNum = countNum + 1;

                ui->lineEdit_45->setText(QString::fromLocal8Bit("未成交"));


                QString wth = ui->tableWT_3->item(i, 7)->text();
                QString jys = ui->tableWT_3->item(i, 8)->text();
                QString brokerid = env.get("BrokerID");
                ptdUserSpi->ReqOrderAction(brokerid, wth, jys);

                QString buysell = ui->tableWT_3->item(i, 2)->text();
                QString openclose = ui->tableWT_3->item(i, 3)->text();

                QString ChineseWeituo = buysell + openclose;



                QString lx = "";
                if (ChineseWeituo == QString::fromLocal8Bit("买入开仓"))
                {
                    lx = "kd";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平昨"))
                {
                    lx = "pdz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平今"))
                {
                    lx = "pdj";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出开仓"))
                {
                    lx = "kk";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平昨"))
                {
                    lx = "pkz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平今"))
                {
                    lx = "pkj";
                }


                QString dmSecond = ui->tableWT_3->item(i, 1)->text();
                QString lxSecond = lx;
                QString lotsSecondStr = ui->tableWT_3->item(i, 4)->text();  // 这里我用了lotsSecond 来区别lots，以后处理部分撤单留口子。 
                QString priceLast = ui->tableWT_3->item(i, 5)->text(); // 当然这个还得加减价。 
                double lotsSecond = lotsSecondStr.toDouble();
                double priceYuan = priceLast.toDouble();

                QString PriceTickStr = "";

                int NumTemp = ui->tableHY->rowCount();


                for (int iHy = 0; iHy < (NumTemp - 1); iHy++)
                {

                    QString NameCmp = ui->tableHY->item(iHy, 0)->text();
                    if (NameCmp == dmSecond)
                    {
                        PriceTickStr = ui->tableHY->item(iHy, 3)->text();

                    }
                }
                double PriceTick = PriceTickStr.toDouble();
                double ChengShu = ui->lineEditChenShu->text().toDouble();
                double ZhuiJia = PriceTick * ChengShu;

                double pricenew;
                QString pricenewstr;





                if (lx == "kd") {

                    pricenew = priceYuan + ZhuiJia;

                }
                else if (lx == "pd") {     //普通多头平仓

                    pricenew = priceYuan + ZhuiJia;
                }
                else if (lx == "kk") {

                    pricenew = priceYuan - ZhuiJia;
                }
                else if (lx == "pk") {  //普通空头平仓

                    pricenew = priceYuan - ZhuiJia;
                }

                else if (lx == "pdj") {     //多头平仓平今

                    pricenew = priceYuan + ZhuiJia;
                }

                else if (lx == "pkj") {  //空头平仓平今

                    pricenew = priceYuan - ZhuiJia;
                }

                else if (lx == "pdz") {     //多头平仓平昨

                    pricenew = priceYuan + ZhuiJia;
                }

                else if (lx == "pkz") {  //空头平仓平昨

                    pricenew = priceYuan - ZhuiJia;

                }






                pricenewstr = QString::number(pricenew);

                QString QStringOutput = dmSecond + "," + lxSecond + "," + lotsSecondStr + "," + priceLast + "," + PriceTickStr + "," + pricenewstr;
                //emit sendDataWT_4(QStringOutput);
                ui->tableWT_4->insertRow(countNum);
                ui->tableWT_4->setItem(countNum, 0, new QTableWidgetItem(dmSecond));
                ui->tableWT_4->setItem(countNum, 1, new QTableWidgetItem(lxSecond));
                ui->tableWT_4->setItem(countNum, 2, new QTableWidgetItem(lotsSecondStr));
                ui->tableWT_4->setItem(countNum, 3, new QTableWidgetItem(priceLast));
                ui->tableWT_4->setItem(countNum, 4, new QTableWidgetItem(PriceTickStr));
                ui->tableWT_4->setItem(countNum, 5, new QTableWidgetItem(pricenewstr));

                ui->lineEdit_45->setText(QStringOutput);



                //// 要不， 咱直接就在这下单了 ？气氛都到这了。。。

              

                CThostFtdcInputOrderField ord;
                memset(&ord, 0, sizeof(ord));
                strcpy_s(ord.BrokerID, env.get("BrokerID"));
                strcpy_s(ord.InvestorID, env.get("CTP_Account"));
                strcpy_s(ord.ExchangeID, "SHFE");

                strcpy_s(ord.InstrumentID, dmSecond.toStdString().data());
                ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价



                if (lx == "kd") {      //普通多头开仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//


                }
                else if (lx == "pd") {     //普通多头平仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//   

                }
                else if (lx == "kk") {  //普通空头开仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//

                }
                else if (lx == "pk") {  //普通空头平仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//

                }

                else if (lx == "pdj") {     //多头平仓平今
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;// 

                }

                else if (lx == "pkj") {  //空头平仓平今
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//

                }

                else if (lx == "pdz") {     //多头平仓平昨
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  

                }

                else if (lx == "pkz") {  //空头平仓平昨
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//


                }

                ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
                ord.LimitPrice = pricenew;
                ord.VolumeTotalOriginal = lotsSecond;
                ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
                ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
                ord.MinVolume = 1;
                ord.ContingentCondition = THOST_FTDC_CC_Immediately;
                ord.StopPrice = 0;
                ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
                ord.IsAutoSuspend = 0;
                pUserApi->ReqOrderInsert(&ord, ++iRequestID);

            }

        }

    }







}




void MainWindow::on_pushButton_31_clicked()
{


    CThostFtdcQryOrderField req = { 0 };
    memset(&req, 0, sizeof(req));
    strcpy(req.BrokerID, env.get("BrokerID"));
    strcpy(req.InvestorID, env.get("CTP_Account"));
    int showPushButton_7N = pUserApi->ReqQryOrder(&req, ++iRequestID);

    ui->lineEdit_111->setText(QString::asprintf("%d", showPushButton_7N));

    Sleep(2000);


    int rowi = ui->tableWT_3->rowCount();
    if (rowi == 0)
    {

        ui->lineEdit_45->setText(QString::fromLocal8Bit("没有委托和撤单信息"));

    }
    if (rowi > 0)
    {
        for (int i = 0; i < rowi; i++)
        {
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("全部成交"))
            {

                ui->lineEdit_45->setText(QString::fromLocal8Bit("全部成交"));
                ui->radioButtonPosition1Finish->setChecked(true);


            }
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("已撤单"))
            {

                ui->lineEdit_45->setText(QString::fromLocal8Bit("已撤单"));
            }

            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("部分成交"))
            {

                // 目前没有部分成交， 但是在这里留个位置。



            }
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("未成交"))
            {
                int countNum = -1;
                countNum = countNum + 1;

                ui->lineEdit_45->setText(QString::fromLocal8Bit("未成交"));


                QString wth = ui->tableWT_3->item(i, 7)->text();
                QString jys = ui->tableWT_3->item(i, 8)->text();
                QString brokerid = env.get("BrokerID");
                ptdUserSpi->ReqOrderAction(brokerid, wth, jys);

                QString buysell = ui->tableWT_3->item(i, 2)->text();
                QString openclose = ui->tableWT_3->item(i, 3)->text();

                QString ChineseWeituo = buysell + openclose;



                QString lx = "";
                if (ChineseWeituo == QString::fromLocal8Bit("买入开仓"))
                {
                    lx = "kd";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平昨"))
                {
                    lx = "pdz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平今"))
                {
                    lx = "pdj";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出开仓"))
                {
                    lx = "kk";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平昨"))
                {
                    lx = "pkz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平今"))
                {
                    lx = "pkj";
                }


                QString dmSecond = ui->tableWT_3->item(i, 1)->text();
                QString lxSecond = lx;

                /// <summary>
                /// / lotsSecond
                /// </summary>
                QString lotsSecondStr = ui->tableWT_3->item(i, 4)->text();  // 这里我用了lotsSecond 来区别lots，以后处理部分撤单留口子。 
                double lotsSecond = lotsSecondStr.toDouble();
                
                QString priceLast = ui->tableWT_3->item(i, 5)->text(); // 当然这个还得加减价。 
             
                double priceYuan = priceLast.toDouble();

                QString PriceTickStr = "";

                int NumTemp = ui->tableHY->rowCount();


                for (int iHy = 0; iHy < (NumTemp - 1); iHy++)
                {

                    QString NameCmp = ui->tableHY->item(iHy, 0)->text();
                    if (NameCmp == dmSecond)
                    {
                        PriceTickStr = ui->tableHY->item(iHy, 3)->text();

                    }
                }
                double PriceTick = PriceTickStr.toDouble();
                double ChengShu = ui->lineEditChenShu->text().toDouble();
                double ZhuiJia = PriceTick * ChengShu;

                double pricenew;
                QString pricenewstr;





                if (lx == "kd") {

                    pricenew = priceYuan + ZhuiJia;

                }
                else if (lx == "pd") {     //普通多头平仓

                    pricenew = priceYuan + ZhuiJia;
                }
                else if (lx == "kk") {

                    pricenew = priceYuan - ZhuiJia;
                }
                else if (lx == "pk") {  //普通空头平仓

                    pricenew = priceYuan - ZhuiJia;
                }

                else if (lx == "pdj") {     //多头平仓平今

                    pricenew = priceYuan + ZhuiJia;
                }

                else if (lx == "pkj") {  //空头平仓平今

                    pricenew = priceYuan - ZhuiJia;
                }

                else if (lx == "pdz") {     //多头平仓平昨

                    pricenew = priceYuan + ZhuiJia;
                }

                else if (lx == "pkz") {  //空头平仓平昨

                    pricenew = priceYuan - ZhuiJia;

                }






                pricenewstr = QString::number(pricenew);

                QString QStringOutput = dmSecond + "," + lxSecond + "," + lotsSecondStr + "," + priceLast + "," + PriceTickStr + "," + pricenewstr;
                //emit sendDataWT_4(QStringOutput);
                ui->tableWT_4->insertRow(countNum);
                ui->tableWT_4->setItem(countNum, 0, new QTableWidgetItem(dmSecond));
                ui->tableWT_4->setItem(countNum, 1, new QTableWidgetItem(lxSecond));
                ui->tableWT_4->setItem(countNum, 2, new QTableWidgetItem(lotsSecondStr));
                ui->tableWT_4->setItem(countNum, 3, new QTableWidgetItem(priceLast));
                ui->tableWT_4->setItem(countNum, 4, new QTableWidgetItem(PriceTickStr));
                ui->tableWT_4->setItem(countNum, 5, new QTableWidgetItem(pricenewstr));

                ui->lineEdit_45->setText(QStringOutput);



                //// 要不， 咱直接就在这下单了 ？气氛都到这了。。。



                CThostFtdcInputOrderField ord;
                memset(&ord, 0, sizeof(ord));
                strcpy_s(ord.BrokerID, env.get("BrokerID"));
                strcpy_s(ord.InvestorID, env.get("CTP_Account"));
                strcpy_s(ord.ExchangeID, "SHFE");

                strcpy_s(ord.InstrumentID, dmSecond.toStdString().data());
                ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价



                if (lx == "kd") {      //普通多头开仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//


                }
                else if (lx == "pd") {     //普通多头平仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//   

                }
                else if (lx == "kk") {  //普通空头开仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//

                }
                else if (lx == "pk") {  //普通空头平仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//

                }

                else if (lx == "pdj") {     //多头平仓平今
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;// 

                }

                else if (lx == "pkj") {  //空头平仓平今
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//

                }

                else if (lx == "pdz") {     //多头平仓平昨
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  

                }

                else if (lx == "pkz") {  //空头平仓平昨
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//


                }

                ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
                ord.LimitPrice = pricenew;
                ord.VolumeTotalOriginal = lotsSecond;
                ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
                ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
                ord.MinVolume = 1;
                ord.ContingentCondition = THOST_FTDC_CC_Immediately;
                ord.StopPrice = 0;
                ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
                ord.IsAutoSuspend = 0;
                pUserApi->ReqOrderInsert(&ord, ++iRequestID);

            }
        }
    }


    ///////////再次撤单补单

    Sleep(30000);

  //  CThostFtdcQryOrderField req = { 0 };
    memset(&req, 0, sizeof(req));
    strcpy(req.BrokerID, env.get("BrokerID"));
    strcpy(req.InvestorID, env.get("CTP_Account"));
   int showPushButton_7N2 = pUserApi->ReqQryOrder(&req, ++iRequestID);

    ui->lineEdit_111->setText(QString::asprintf("%d", showPushButton_7N2));

    Sleep(2000);


  int rowi2 = ui->tableWT_3->rowCount();
    if (rowi2 == 0)
    {

        ui->lineEdit_45->setText(QString::fromLocal8Bit("没有委托和撤单信息"));

    }
    if (rowi2 > 0)
    {
        for (int i = 0; i < rowi2; i++)
        {
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("全部成交"))
            {

                ui->lineEdit_45->setText(QString::fromLocal8Bit("全部成交"));
                ui->radioButtonPosition1Finish->setChecked(true);


            }
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("已撤单"))
            {

                ui->lineEdit_45->setText(QString::fromLocal8Bit("已撤单"));
            }

            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("部分成交"))
            {

                // 目前没有部分成交， 但是在这里留个位置。



            }
            if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("未成交"))
            {
                int countNum = -1;
                countNum = countNum + 1;

                ui->lineEdit_45->setText(QString::fromLocal8Bit("未成交"));


                QString wth = ui->tableWT_3->item(i, 7)->text();
                QString jys = ui->tableWT_3->item(i, 8)->text();
                QString brokerid = env.get("BrokerID");
                ptdUserSpi->ReqOrderAction(brokerid, wth, jys);

                QString buysell = ui->tableWT_3->item(i, 2)->text();
                QString openclose = ui->tableWT_3->item(i, 3)->text();

                QString ChineseWeituo = buysell + openclose;



                QString lx = "";
                if (ChineseWeituo == QString::fromLocal8Bit("买入开仓"))
                {
                    lx = "kd";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平昨"))
                {
                    lx = "pdz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("买入平今"))
                {
                    lx = "pdj";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出开仓"))
                {
                    lx = "kk";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平昨"))
                {
                    lx = "pkz";
                }
                else if (ChineseWeituo == QString::fromLocal8Bit("卖出平今"))
                {
                    lx = "pkj";
                }


                QString dmSecond = ui->tableWT_3->item(i, 1)->text();
                QString lxSecond = lx;
                QString lotsSecondStr = ui->tableWT_3->item(i, 4)->text();  // 这里我用了lotsSecond 来区别lots，以后处理部分撤单留口子。 
                QString priceLast = ui->tableWT_3->item(i, 5)->text(); // 当然这个还得加减价。 
                double lotsSecond = lotsSecondStr.toDouble();
                double priceYuan = priceLast.toDouble();

                QString PriceTickStr = "";

                int NumTemp = ui->tableHY->rowCount();


                for (int iHy = 0; iHy < (NumTemp - 1); iHy++)
                {

                    QString NameCmp = ui->tableHY->item(iHy, 0)->text();
                    if (NameCmp == dmSecond)
                    {
                        PriceTickStr = ui->tableHY->item(iHy, 3)->text();

                    }
                }
                double PriceTick = PriceTickStr.toDouble();
                double ChengShu = ui->lineEditChenShu->text().toDouble();
               

               // double pricenew;
               // QString pricenewstr;



                double ZhuiJia2 = PriceTick * ChengShu * 2;
                double pricenew2;
                QString pricenew2str;

                
                if (lx == "kd") {

                    pricenew2 = priceYuan +  ZhuiJia2;

                }
                else if (lx == "pd") {     //普通多头平仓

                    pricenew2 = priceYuan + ZhuiJia2;
                }
                else if (lx == "kk") {

                    pricenew2 = priceYuan - ZhuiJia2;
                }
                else if (lx == "pk") {  //普通空头平仓

                    pricenew2 = priceYuan - ZhuiJia2;
                }

                else if (lx == "pdj") {     //多头平仓平今

                    pricenew2 = priceYuan + ZhuiJia2;
                }

                else if (lx == "pkj") {  //空头平仓平今

                    pricenew2 = priceYuan - ZhuiJia2;
                }

                else if (lx == "pdz") {     //多头平仓平昨

                    pricenew2 = priceYuan + ZhuiJia2;
                }

                else if (lx == "pkz") {  //空头平仓平昨

                    pricenew2 = priceYuan - ZhuiJia2;

                }






                pricenew2str = QString::number(pricenew2);

                QString QStringOutput2 = dmSecond + "," + lxSecond + "," + lotsSecondStr + "," + priceLast + "," + PriceTickStr + "," + pricenew2str;
                //emit sendDataWT_4(QStringOutput);
                ui->tableWT_4->insertRow(countNum);
                ui->tableWT_4->setItem(countNum, 0, new QTableWidgetItem(dmSecond));
                ui->tableWT_4->setItem(countNum, 1, new QTableWidgetItem(lxSecond));
                ui->tableWT_4->setItem(countNum, 2, new QTableWidgetItem(lotsSecondStr));
                ui->tableWT_4->setItem(countNum, 3, new QTableWidgetItem(priceLast));
                ui->tableWT_4->setItem(countNum, 4, new QTableWidgetItem(PriceTickStr));
                ui->tableWT_4->setItem(countNum, 5, new QTableWidgetItem(pricenew2str));

                ui->lineEdit_45->setText(QStringOutput2);



                //// 要不， 咱直接就在这下单了 ？气氛都到这了。。。



                CThostFtdcInputOrderField ord;
                memset(&ord, 0, sizeof(ord));
                strcpy_s(ord.BrokerID, env.get("BrokerID"));
                strcpy_s(ord.InvestorID, env.get("CTP_Account"));
                strcpy_s(ord.ExchangeID, "SHFE");

                strcpy_s(ord.InstrumentID, dmSecond.toStdString().data());
                ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价



                if (lx == "kd") {      //普通多头开仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//


                }
                else if (lx == "pd") {     //普通多头平仓
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//   

                }
                else if (lx == "kk") {  //普通空头开仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//

                }
                else if (lx == "pk") {  //普通空头平仓
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//

                }

                else if (lx == "pdj") {     //多头平仓平今
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;// 

                }

                else if (lx == "pkj") {  //空头平仓平今
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//

                }

                else if (lx == "pdz") {     //多头平仓平昨
                    ord.Direction = THOST_FTDC_D_Buy;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  

                }

                else if (lx == "pkz") {  //空头平仓平昨
                    ord.Direction = THOST_FTDC_D_Sell;//
                    ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//


                }

                ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
                ord.LimitPrice = pricenew2;
                ord.VolumeTotalOriginal = lotsSecond;
                ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
                ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
                ord.MinVolume = 1;
                ord.ContingentCondition = THOST_FTDC_CC_Immediately;
                ord.StopPrice = 0;
                ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
                ord.IsAutoSuspend = 0;
                pUserApi->ReqOrderInsert(&ord, ++iRequestID);

            }
        }
    }



    ///////////// 第三次撤单补单

    //Sleep(20000);

    ////  CThostFtdcQryOrderField req = { 0 };
    //memset(&req, 0, sizeof(req));
    //strcpy(req.BrokerID, env.get("BrokerID"));
    //strcpy(req.InvestorID, env.get("CTP_Account"));
    //int showPushButton_7N3 = pUserApi->ReqQryOrder(&req, ++iRequestID);

    //ui->lineEdit_111->setText(QString::asprintf("%d", showPushButton_7N3));

    //Sleep(2000);


    //rowi = ui->tableWT_3->rowCount();
    //if (rowi == 0)
    //{

    //    ui->lineEdit_45->setText(QString::fromLocal8Bit("没有委托和撤单信息"));

    //}
    //if (rowi > 0)
    //{
    //    for (int i = 0; i < rowi; i++)
    //    {
    //        if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("全部成交"))
    //        {

    //            ui->lineEdit_45->setText(QString::fromLocal8Bit("全部成交"));
    //            ui->radioButtonPosition1Finish->setChecked(true);


    //        }
    //        if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("已撤单"))
    //        {

    //            ui->lineEdit_45->setText(QString::fromLocal8Bit("已撤单"));
    //        }

    //        if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("部分成交"))
    //        {

    //            // 目前没有部分成交， 但是在这里留个位置。



    //        }
    //        if (ui->tableWT_3->item(i, 6)->text() == QString::fromLocal8Bit("未成交"))
    //        {
    //            int countNum = -1;
    //            countNum = countNum + 1;

    //            ui->lineEdit_45->setText(QString::fromLocal8Bit("未成交"));


    //            QString wth = ui->tableWT_3->item(i, 7)->text();
    //            QString jys = ui->tableWT_3->item(i, 8)->text();
    //            QString brokerid = env.get("BrokerID");
    //            ptdUserSpi->ReqOrderAction(brokerid, wth, jys);

    //            QString buysell = ui->tableWT_3->item(i, 2)->text();
    //            QString openclose = ui->tableWT_3->item(i, 3)->text();

    //            QString ChineseWeituo = buysell + openclose;



    //            QString lx = "";
    //            if (ChineseWeituo == QString::fromLocal8Bit("买入开仓"))
    //            {
    //                lx = "kd";
    //            }
    //            else if (ChineseWeituo == QString::fromLocal8Bit("买入平昨"))
    //            {
    //                lx = "pdz";
    //            }
    //            else if (ChineseWeituo == QString::fromLocal8Bit("买入平今"))
    //            {
    //                lx = "pdj";
    //            }
    //            else if (ChineseWeituo == QString::fromLocal8Bit("卖出开仓"))
    //            {
    //                lx = "kk";
    //            }
    //            else if (ChineseWeituo == QString::fromLocal8Bit("卖出平昨"))
    //            {
    //                lx = "pkz";
    //            }
    //            else if (ChineseWeituo == QString::fromLocal8Bit("卖出平今"))
    //            {
    //                lx = "pkj";
    //            }


    //            QString dmSecond = ui->tableWT_3->item(i, 1)->text();
    //            QString lxSecond = lx;
    //            QString lotsSecondStr = ui->tableWT_3->item(i, 4)->text();  // 这里我用了lotsSecond 来区别lots，以后处理部分撤单留口子。 
    //            QString priceLast = ui->tableWT_3->item(i, 5)->text(); // 当然这个还得加减价。 
    //            double lotsSecond = lotsSecondStr.toDouble();
    //            double priceYuan = priceLast.toDouble();

    //            QString PriceTickStr = "";

    //            int NumTemp = ui->tableHY->rowCount();


    //            for (int iHy = 0; iHy < (NumTemp - 1); iHy++)
    //            {

    //                QString NameCmp = ui->tableHY->item(iHy, 0)->text();
    //                if (NameCmp == dmSecond)
    //                {
    //                    PriceTickStr = ui->tableHY->item(iHy, 3)->text();

    //                }
    //            }
    //            double PriceTick = PriceTickStr.toDouble();
    //            double ChengShu = ui->lineEditChenShu->text().toDouble();


    //            // double pricenew;
    //            // QString pricenewstr;



    //            double ZhuiJia3 = PriceTick * ChengShu * 3;

    //            double pricenew3;
    //            QString pricenew3str;


    //            if (lx == "kd") {

    //                pricenew3 = priceYuan + ZhuiJia3;

    //            }
    //            else if (lx == "pd") {     //普通多头平仓

    //                pricenew3 = priceYuan + ZhuiJia3;
    //            }
    //            else if (lx == "kk") {

    //                pricenew3 = priceYuan - ZhuiJia3;
    //            }
    //            else if (lx == "pk") {  //普通空头平仓

    //                pricenew3 = priceYuan - ZhuiJia3;
    //            }

    //            else if (lx == "pdj") {     //多头平仓平今

    //                pricenew3 = priceYuan + ZhuiJia3;
    //            }

    //            else if (lx == "pkj") {  //空头平仓平今

    //                pricenew3 = priceYuan - ZhuiJia3;
    //            }

    //            else if (lx == "pdz") {     //多头平仓平昨

    //                pricenew3 = priceYuan + ZhuiJia3;
    //            }

    //            else if (lx == "pkz") {  //空头平仓平昨

    //                pricenew3 = priceYuan - ZhuiJia3;

    //            }






    //            pricenew3str = QString::number(pricenew3);

    //            QString QStringOutput3 = dmSecond + "," + lxSecond + "," + lotsSecondStr + "," + priceLast + "," + PriceTickStr + "," + pricenew3str;
    //            //emit sendDataWT_4(QStringOutput);
    //            ui->tableWT_4->insertRow(countNum);
    //            ui->tableWT_4->setItem(countNum, 0, new QTableWidgetItem(dmSecond));
    //            ui->tableWT_4->setItem(countNum, 1, new QTableWidgetItem(lxSecond));
    //            ui->tableWT_4->setItem(countNum, 3, new QTableWidgetItem(lotsSecondStr));
    //            ui->tableWT_4->setItem(countNum, 3, new QTableWidgetItem(priceLast));
    //            ui->tableWT_4->setItem(countNum, 4, new QTableWidgetItem(PriceTickStr));
    //            ui->tableWT_4->setItem(countNum, 5, new QTableWidgetItem(pricenew3str));

    //            ui->lineEdit_45->setText(QStringOutput3);



    //            //// 要不， 咱直接就在这下单了 ？气氛都到这了。。。



    //            CThostFtdcInputOrderField ord;
    //            memset(&ord, 0, sizeof(ord));
    //            strcpy_s(ord.BrokerID, env.get("BrokerID"));
    //            strcpy_s(ord.InvestorID, env.get("CTP_Account"));
    //            strcpy_s(ord.ExchangeID, "SHFE");

    //            strcpy_s(ord.InstrumentID, dmSecond.toStdString().data());
    //            ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价



    //            if (lx == "kd") {      //普通多头开仓
    //                ord.Direction = THOST_FTDC_D_Buy;//
    //                ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//


    //            }
    //            else if (lx == "pd") {     //普通多头平仓
    //                ord.Direction = THOST_FTDC_D_Buy;//
    //                ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//   

    //            }
    //            else if (lx == "kk") {  //普通空头开仓
    //                ord.Direction = THOST_FTDC_D_Sell;//
    //                ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//

    //            }
    //            else if (lx == "pk") {  //普通空头平仓
    //                ord.Direction = THOST_FTDC_D_Sell;//
    //                ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//

    //            }

    //            else if (lx == "pdj") {     //多头平仓平今
    //                ord.Direction = THOST_FTDC_D_Buy;//
    //                ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;// 

    //            }

    //            else if (lx == "pkj") {  //空头平仓平今
    //                ord.Direction = THOST_FTDC_D_Sell;//
    //                ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//

    //            }

    //            else if (lx == "pdz") {     //多头平仓平昨
    //                ord.Direction = THOST_FTDC_D_Buy;//
    //                ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  

    //            }

    //            else if (lx == "pkz") {  //空头平仓平昨
    //                ord.Direction = THOST_FTDC_D_Sell;//
    //                ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//


    //            }

    //            ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
    //            ord.LimitPrice = pricenew3;
    //            ord.VolumeTotalOriginal = lotsSecond;
    //            ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
    //            ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
    //            ord.MinVolume = 1;
    //            ord.ContingentCondition = THOST_FTDC_CC_Immediately;
    //            ord.StopPrice = 0;
    //            ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
    //            ord.IsAutoSuspend = 0;
    //            pUserApi->ReqOrderInsert(&ord, ++iRequestID);

    //        }
    //    }
    //}
















}



void MainWindow::on_pushButton_32_clicked()
{


    QDateTime current_date_time = QDateTime::currentDateTime();
  //  QString current_date = current_date_time.toString("yyyy.MM.dd hh:mm:ss");
    QString TimeStr = current_date_time.toString("hhmmss");

    int TimeNum = TimeStr.toInt();

  //  TimeBar = (TimeNum > 90000 && TimeNum < 101500 || TimeNum > 103000 && TimeNum < 113000 || TimeNum > 133000 && TimeNum < 150000);
    TimeBar = (TimeNum > 90005 && TimeNum < 101500 || TimeNum > 103005 && TimeNum < 113000 || TimeNum > 133005 && TimeNum < 150000 || TimeNum > 210005 && TimeNum <= 235959 || TimeNum >= 000000 && TimeNum < 10000);


     ui->lineEdit_Time->setText(QString::asprintf("%d", TimeNum));

     ui->lineEdit_Time_2->setText(QString::asprintf("%d", TimeBar));


     if (TimeBar ==1 )
     {
         ui->lineEdit_Time_2->setText("Trading Time");

     }
    if(TimeBar == 0)
    
     {
        ui->lineEdit_Time_2->setText("Not in Trading Time");

    }

     // 点击登录控制， 在8点55分和晚上20点55分分别点击一下 登录 

     TimeBar2 = ( TimeNum == 85500 || TimeNum == 102500 || TimeNum == 125500 || TimeNum ==205500 );


     if (TimeBar2 == 1)
     {
         ui->lineEdit_Time_2->setText("click");

         ui->pushButton_4->click();
        // ui->pushButton_7->click();  // 需要对委托查询点击一下， 防止撤单撤不了

     }
   
     TimeBar2 = (TimeNum == 85600 || TimeNum == 102600 || TimeNum == 125600 || TimeNum == 205600 );


     if (TimeBar2 == 1)
     {
         ui->lineEdit_Time_2->setText("click");

         //ui->pushButton_4->click();
         ui->pushButton_7->click();  // 需要对委托查询点击一下， 防止撤单撤不了

     }

        
        
}