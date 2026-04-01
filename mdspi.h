#ifndef MDSPI_H
#define MDSPI_H
#include "ThostFtdcMdApi.h"
#include <QDebug>
#include <QObject>


extern CThostFtdcMdApi* g_pMdUserApi;

class MdSpi : public QObject, public CThostFtdcMdSpi
{
    Q_OBJECT
public:
    explicit MdSpi(QObject *parent = nullptr);
   

    ~MdSpi();
    // 当客户端与交易后台建立起通信连接时（还未登录前），该方法被调用。
    void OnFrontConnected();

    void OnRspUserLogin(CThostFtdcRspUserLoginField* pRspUserLogin, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);

    void OnRspSubMarketData(CThostFtdcSpecificInstrumentField* pSpecificInstrument, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);

    void OnRtnDepthMarketData(CThostFtdcDepthMarketDataField* pDepthMarketData);

    void OnRspError(CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast);
    
    //wk: 注意：IF IC IH 等得大写 rb au等得小写！
    //wk: 注意：IF IC IH 等得大写 rb au等得小写！
    //wk: 注意：IF IC IH 等得大写 rb au等得小写！

    char str1[7] = "l2605";
    
     

    char* ppInstrumentID[1] = {str1};
    int iInstrumentId = 1;

signals:
    void sendData(QString);
public slots:
};

#endif // MDSPI_H
