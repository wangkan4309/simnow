#ifndef TRADESPI_H
#define TRADESPI_H

#include "ThostFtdcTraderApi.h"
#include <Windows.h>
#include <QList>
#include <QObject>
#include <QString>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

extern CThostFtdcTraderApi* pUserApi;

enum TLoginStatus {
    LSConnected,
    LSDisconnected,
    LSAuthenticate_successful,
    LSAuthenticate_failed,
    LSLogin_successful,
    LSLogin_failed
};

class CTraderSpi : public QObject, public CThostFtdcTraderSpi
{
    Q_OBJECT

public:
    explicit CTraderSpi(QObject* parent = nullptr);

    struct HYstruct {
        int hycs;
        double hyds;
    };

    HYstruct hy(QString dm);
    void ReqOrderInsert(QString dm, QString lx, int lots, double price);
    void ReqOrderAction(QString brokerid, QString wth, QString jys);

    void init();
    void RegisterSpi(CThostFtdcTraderSpi* pSpi);
    void UnReisterSpi(CThostFtdcTraderSpi* pSpi);

    virtual void OnFrontConnected();
    virtual void OnFrontDisconnected(int nReason);
    virtual void OnRspAuthenticate(CThostFtdcRspAuthenticateField* pRspAuthenticateField, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnRspUserLogin(CThostFtdcRspUserLoginField* pRspUserLogin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnRspOrderInsert(CThostFtdcInputOrderField* pInputOrder, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnRspQryOrder(CThostFtdcOrderField* pOrder, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnRspQryTradingAccount(CThostFtdcTradingAccountField* pTradingAccount, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnRspQryInstrument(CThostFtdcInstrumentField* pInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnRspSettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField* pSettlementInfoConfirm, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnRspQrySettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField* pSettlementInfoConfirm, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnRspQryInvestorPosition(CThostFtdcInvestorPositionField* pInvestorPosition, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnRspError(CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnRtnOrder(CThostFtdcOrderField* pOrder);
    virtual void OnRtnTrade(CThostFtdcTradeField* pTrade);
    virtual void OnRspOrderAction(CThostFtdcInputOrderActionField* pInputOrderAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    virtual void OnErrRtnOrderInsert(CThostFtdcInputOrderField* pInputOrder, CThostFtdcRspInfoField* pRspInfo);
    virtual void OnErrRtnOrderAction(CThostFtdcOrderActionField* pOrderAction, CThostFtdcRspInfoField* pRspInfo);

    void ReqQryInvestorPosition();
    bool IsErrorRspInfo(CThostFtdcRspInfoField* pRspInfo);
    void ReqQryTradingAccount();
    void ReqQryInstrument();
    void ReqSettlementInfoConfirm();
    bool IsMyOrder(CThostFtdcOrderField* pOrder);
    bool IsTradingOrder(CThostFtdcOrderField* pOrder);

signals:
    void sendDataCJ(QString);
    void sendDataWT(QString);
    void sendDataHY(QString);
    void sendDataCC(QString);
    void sendDataZJ(QString);
    void sendDataWKFastRtn(QString);
    void sendDataWKSecondOrder(QString);
    void sendDatahyWK(QString);
    void networkStatusChanged(bool connected);
    /// 下单（ReqOrderInsert）回报：成功/失败都会走到这里
    void sendOrderInsertRsp(QString msg);

public:
    TLoginStatus Status = LSDisconnected;

private:
    QList<CThostFtdcTraderSpi*> m_SpiList;
    TThostFtdcPriceType LIMIT_PRICE;
    TThostFtdcDirectionType DIRECTION;
    int iRequestID = 0;
    TThostFtdcFrontIDType FRONT_ID;
    TThostFtdcSessionIDType SESSION_ID;
    TThostFtdcOrderRefType ORDER_REF;
    char INSTRUMENT_ID[7] = "";
};

#endif // TRADESPI_H
