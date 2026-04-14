#include "mdspi.h"
#include "trade_logger.h"
#include <iostream>
#include <string>
#include <fstream>
#include <time.h>
#include <windows.h>
#include "env.h"

using namespace std;

static QString DecodeRspErrorMsg(const char* msg)
{
    if (msg == nullptr) {
        return QString();
    }
    const QString utf8 = QString::fromUtf8(msg);
    if (!utf8.contains(QChar::ReplacementCharacter)) {
        return utf8;
    }
    return QString::fromLocal8Bit(msg);
}

string	Q_BarTime_s;		//
int		Q_BarTime_1;		//
double	Q_BarTime_2;

bool	ReceiveTick = false;
int		FirstVolume;
double	Q_UpperLimit = 0;	//
double	Q_LowerLimit = 0;	//

char* InstrumentID_name;
extern TThostFtdcInstrumentIDType INSTRUMENT_ID;


double  NewPrice = 0;
double  BuyPrice1 = 0;		//??��???????????
double  SellPrice1 = 0;		//???????????????
double  BuyVol1 = 0;		//??��?????�????
double  SellVol1 = 0;		//?????????�????
double  BuyVol10 = 0;		//?????????????�??????????�????
double  SellVol10 = 0;		//?????????????�??????????�????
double	TodayVolume = 0;	//?????????�????
double	OpenInt = 0;		//????????��?????
double  TickAPrice[4];

char    LogFilePaths[80] = "";
char    TickFileWritepaths[80] = "";


MdSpi::MdSpi(QObject *parent) : QObject(parent)
{
    this->setParent(parent);
}

MdSpi::~MdSpi()
{

}


void MdSpi::OnFrontConnected()
{
    cout << "Market front connected" << endl;
    TradeLogger::instance().logSystem("Market front connected.");
    CThostFtdcReqUserLoginField loginReq;
    memset(&loginReq, 0, sizeof(loginReq));
    strcpy(loginReq.BrokerID, env.get("BrokerID"));
    strcpy(loginReq.UserID, env.get("CTP_Account"));
    strcpy(loginReq.Password, env.get("CTP_Password"));
    static int requestID = 0;
    int result = g_pMdUserApi->ReqUserLogin(&loginReq, ++requestID);
    if (!result) {
        cout << "Market login request sent" << endl;
    } else {
        cerr << "Market login request failed to send" << endl;
    }
    if (!result) {
        TradeLogger::instance().logSystem("Market login request sent.");
    } else {
        TradeLogger::instance().logError("Market login request failed to send.");
    }
}

void MdSpi::OnRspUserLogin(CThostFtdcRspUserLoginField* pRspUserLogin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    bool bResult = pRspInfo && (pRspInfo->ErrorID != 0);
    if (!bResult) {
        cout << "Market user login success" << endl;
        cout << "TradingDay=" << pRspUserLogin->TradingDay << endl;
        TradeLogger::instance().logSystem(QString("Market login successful, tradingDay=%1").arg(pRspUserLogin->TradingDay));
        g_pMdUserApi->SubscribeMarketData(ppInstrumentID, iInstrumentId);
    }
    else
        cerr << "Market user login failed, ErrorID=" << pRspInfo->ErrorID << ", ErrorMsg=" << pRspInfo->ErrorMsg << endl;
    if (bResult) {
        TradeLogger::instance().logError(QString("Market login failed, errorId=%1, msg=%2")
            .arg(pRspInfo->ErrorID).arg(DecodeRspErrorMsg(pRspInfo->ErrorMsg)));
    }
}

void MdSpi::OnRspSubMarketData(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    bool bResult = pRspInfo && (pRspInfo->ErrorID != 0);
    if (!bResult) {
        cout << "Market data subscribe success" << endl;
        cout << "InstrumentID=" << pSpecificInstrument->InstrumentID << endl;
        cout << "ErrorMsg " << pRspInfo->ErrorMsg << endl;
        cout << "nRequestID=" << nRequestID << endl;
        cout << "bIsLast=" << bIsLast << endl;
        if (pSpecificInstrument != nullptr) {
            TradeLogger::instance().logMonitor(QString("Market subscribe success, instrument=%1")
                .arg(pSpecificInstrument->InstrumentID));
        }
    }
    else
        cerr << "Market subscribe failed, ErrorID=" << pRspInfo->ErrorID << ", ErrorMsg=" << pRspInfo->ErrorMsg << endl;
    if (bResult) {
        TradeLogger::instance().logError(QString("Market subscribe failed, errorId=%1, msg=%2")
            .arg(pRspInfo->ErrorID).arg(DecodeRspErrorMsg(pRspInfo->ErrorMsg)));
    }
}
void MdSpi::OnRtnDepthMarketData(CThostFtdcDepthMarketDataField* pDepthMarketData)
{
    QString dm = pDepthMarketData->InstrumentID;
    QString updatetime = pDepthMarketData->UpdateTime;
    QString lastprice = QString::number(pDepthMarketData->LastPrice);
    QString buyprice = QString::number(pDepthMarketData->BidPrice1);
    QString buyvol = QString::number(pDepthMarketData->BidVolume1);
    QString sellprice = QString::number(pDepthMarketData->AskPrice1);
    QString sellvol = QString::number(pDepthMarketData->AskVolume1);
    QString zf = QString::number(((pDepthMarketData->LastPrice-pDepthMarketData->PreClosePrice)*100/pDepthMarketData->PreClosePrice),'f',2);
    QString vol = QString::number(pDepthMarketData->Volume);
    QString zt = QString::number(pDepthMarketData->UpperLimitPrice);
    QString dt = QString::number(pDepthMarketData->LowerLimitPrice);
    QString TradingDate = pDepthMarketData->TradingDay;

   //????????????????????????????????????????��??????????????????
    QString TodayOpen = QString::number(pDepthMarketData->OpenPrice);
    QString PreClose = QString::number(pDepthMarketData->PreClosePrice);


    //????????????
    QString HqTick = dm +","+ updatetime +","+lastprice +","+buyprice+","+buyvol +","+sellprice+","+sellvol +","+zf +","+vol+"," + TradingDate + "," + TodayOpen + "," + PreClose;
    emit sendData(HqTick);
    

}

void MdSpi::OnRspError(CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    cout<<pRspInfo->ErrorMsg<<endl;
    if (pRspInfo != nullptr) {
        TradeLogger::instance().logError(QString("Md OnRspError reqId=%1, errorId=%2, msg=%3")
            .arg(nRequestID).arg(pRspInfo->ErrorID).arg(DecodeRspErrorMsg(pRspInfo->ErrorMsg)));
    }
}

