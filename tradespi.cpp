#include "tradespi.h"
#include "trade_logger.h"
#include <stdio.h>
#include <QDebug>

static QString DecodeRspErrorMsg(const char* msg)
{
    if (msg == nullptr) {
        return QString();
    }
    const QString utf8 = QString::fromUtf8(msg);
    // 优先 UTF-8；若出现替换字符再回退本地编码
    if (!utf8.contains(QChar::ReplacementCharacter)) {
        return utf8;
    }
    return QString::fromLocal8Bit(msg);
}

static bool HasOrderSysID(const char* orderSysID)
{
    if (orderSysID == nullptr) {
        return false;
    }
    while (*orderSysID != '\0') {
        if (*orderSysID != ' ') {
            return true;
        }
        ++orderSysID;
    }
    return false;
}
  
QString Hyarray[3000][4];
int k;
void CTraderSpi::OnFrontConnected()
{
    cout << "交易建立网络连接成功" << endl;
    TradeLogger::instance().logSystem("Trader front connected.");
    Status = LSConnected;
    foreach(CThostFtdcTraderSpi* traderSpi, m_SpiList)
    {
        traderSpi->OnFrontConnected();
    }
    qDebug("</OnFrontConnected>\n");
    
    // 发送网络连接状态信号
    Q_EMIT networkStatusChanged(true);

    CThostFtdcReqAuthenticateField req;
    memset(&req, 0, sizeof(req));

    strcpy(req.BrokerID, "9999");
    strcpy(req.UserID, "094287");
    strcpy(req.AuthCode, "0000000000000000"); //16个0
    strcpy(req.AppID, "simnow_client_test");
    pUserApi->ReqAuthenticate(&req,++iRequestID);

};

void CTraderSpi::init()
{

}

void CTraderSpi::RegisterSpi(CThostFtdcTraderSpi *pSpi){
    m_SpiList.append(pSpi);
}

void CTraderSpi::UnReisterSpi(CThostFtdcTraderSpi *pSpi){
    for (int i = 0; i < m_SpiList.size();i++) {
        CThostFtdcTraderSpi* traderSpi = m_SpiList.at(i);
        if (traderSpi == pSpi){
            m_SpiList.removeAt(i);
            break;
        }
    }
}

void CTraderSpi::OnFrontDisconnected(int nReason)
{
    qDebug("<OnFrontDisconnected>\n");
    qDebug("\tnReason [%d]\n", nReason);
    Status = LSDisconnected;
    TradeLogger::instance().logError(QString("Trader front disconnected, reason=%1").arg(nReason));
    foreach(CThostFtdcTraderSpi* traderSpi, m_SpiList)
    {
        traderSpi->OnFrontDisconnected(nReason);
    }
    qDebug("</OnFrontDisconnected>\n");
    
    // 发送网络断开状态信号
    Q_EMIT networkStatusChanged(false);
}



void CTraderSpi::OnRspAuthenticate(CThostFtdcRspAuthenticateField *pRspAuthenticateField, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{

    foreach(CThostFtdcTraderSpi* traderSpi, m_SpiList)
    {
        traderSpi->OnRspAuthenticate(pRspAuthenticateField, pRspInfo,nRequestID,bIsLast);
    }

    if (pRspInfo)
    {
        if (pRspInfo->ErrorID == 0){
            Status = LSAuthenticate_successful;
            cout<<"=LSAuthenticate_successful "<<endl;
            TradeLogger::instance().logSystem("Trader authenticate successful.");
        }else
        {
            Status = LSAuthenticate_failed;
            cout<<"LSAuthenticate_failed "<<endl;
            TradeLogger::instance().logError(QString("Trader authenticate failed, errorId=%1, msg=%2")
                .arg(pRspInfo->ErrorID).arg(DecodeRspErrorMsg(pRspInfo->ErrorMsg)));
        }

    }

}

void CTraderSpi::ReqQryInvestorPosition()
{
    CThostFtdcQryInvestorPositionField req ;
    memset(&req, 0, sizeof(req));
    strcpy(req.BrokerID,"9999");
    strcpy(req.InvestorID,"094287");
    strcpy(req.InstrumentID,INSTRUMENT_ID);
    pUserApi->ReqQryInvestorPosition(&req,++iRequestID);
}


void CTraderSpi::OnRspUserLogin(CThostFtdcRspUserLoginField *pRspUserLogin, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{

    if (pRspInfo)
    {
        if (pRspInfo->ErrorID == 0){
            Status = LSLogin_successful;
            cout<<"login successful "<<endl;
            TradeLogger::instance().logSystem("Trader user login successful.");

            FRONT_ID = pRspUserLogin->FrontID;
            SESSION_ID = pRspUserLogin->SessionID;

            ReqSettlementInfoConfirm();
        }else
        {
            cout<<"login unsuccessful "<<endl;
            Status = LSLogin_failed;
            TradeLogger::instance().logError(QString("Trader user login failed, errorId=%1, msg=%2")
                .arg(pRspInfo->ErrorID).arg(DecodeRspErrorMsg(pRspInfo->ErrorMsg)));
        }

    }

};

void CTraderSpi::OnRspOrderInsert(CThostFtdcInputOrderField *pInputOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    const QString inst = (pInputOrder ? QString::fromLocal8Bit(pInputOrder->InstrumentID) : QString());
    const QString dir = (pInputOrder ? QString::number((int)pInputOrder->Direction) : QString());
    const QString off = (pInputOrder ? QString::number((int)pInputOrder->CombOffsetFlag[0]) : QString());
    const int lots = (pInputOrder ? (int)pInputOrder->VolumeTotalOriginal : 0);

    if (pRspInfo != nullptr && pRspInfo->ErrorID != 0) {
        const QString errMsg = DecodeRspErrorMsg(pRspInfo->ErrorMsg);
        const QString msg = QString("OnRspOrderInsert ErrorID=%1, msg=%2, inst=%3, dir=%4, offset=%5, lots=%6, reqId=%7")
            .arg(pRspInfo->ErrorID)
            .arg(errMsg)
            .arg(inst)
            .arg(dir)
            .arg(off)
            .arg(lots)
            .arg(nRequestID);
        TradeLogger::instance().logError(msg);
        Q_EMIT sendOrderInsertRsp(msg);
        return;
    }

    const QString okMsg = QString("OnRspOrderInsert OK, inst=%1, reqId=%2, bIsLast=%3")
        .arg(inst)
        .arg(nRequestID)
        .arg(bIsLast ? 1 : 0);
    TradeLogger::instance().logSystem(okMsg);
    Q_EMIT sendOrderInsertRsp(okMsg);
}

void CTraderSpi::ReqOrderAction(QString brokerid,QString wth,QString jys)
{
  const QString brokerTrim = brokerid.trimmed();
  // CTP 的 OrderSysID 可能是左侧空格补齐，撤单时必须原样透传。
  const QString orderSysRaw = wth;
  const QString exchangeTrim = jys.trimmed();
  if (brokerTrim.isEmpty() || orderSysRaw.trimmed().isEmpty() || exchangeTrim.isEmpty()) {
      qDebug() << "ReqOrderAction skipped: invalid params, BrokerID=" << brokerid
               << ", OrderSysID=" << wth << ", ExchangeID=" << jys;
      return;
  }
  TradeLogger::instance().logTrade(QString("Send cancel order, broker=%1, orderSysId=%2, exchange=%3")
      .arg(brokerTrim, orderSysRaw, exchangeTrim));
  QByteArray bid = brokerTrim.toLatin1();
  QByteArray wtt = orderSysRaw.toLatin1();
  QByteArray jyy = exchangeTrim.toLatin1();

  CThostFtdcInputOrderActionField req;
  memset(&req,0,sizeof (req));
  // 使用“交易所+报单系统号”的撤单方式
  strncpy_s(req.BrokerID, sizeof(req.BrokerID), bid.constData(), _TRUNCATE);
  strncpy_s(req.InvestorID, sizeof(req.InvestorID), "094287", _TRUNCATE);
  strncpy_s(req.UserID, sizeof(req.UserID), "094287", _TRUNCATE);
  strncpy_s(req.OrderSysID, sizeof(req.OrderSysID), wtt.constData(), _TRUNCATE);
  strncpy_s(req.ExchangeID, sizeof(req.ExchangeID), jyy.constData(), _TRUNCATE);
  req.ActionFlag = THOST_FTDC_AF_Delete;

  const int ret = pUserApi->ReqOrderAction(&req,++iRequestID);
  TradeLogger::instance().logTrade(QString("ReqOrderAction returned %1").arg(ret));
  qDebug() << "ReqOrderAction ret=" << ret
           << ", BrokerID=" << req.BrokerID
           << ", InvestorID=" << req.InvestorID
           << ", OrderSysID=[" << req.OrderSysID << "]"
           << ", ExchangeID=" << req.ExchangeID;
}
void CTraderSpi::ReqOrderInsert(QString dm,QString lx,int lots,double price)
{
    TradeLogger::instance().logTrade(QString("Send order insert, instrument=%1, type=%2, lots=%3, price=%4")
        .arg(dm).arg(lx).arg(lots).arg(price, 0, 'f', 2));
    if (lots <= 0) {
        const QString msg = QString("ReqOrderInsert blocked: invalid lots=%1, instrument=%2, type=%3")
            .arg(lots)
            .arg(dm)
            .arg(lx);
        TradeLogger::instance().logError(msg);
        Q_EMIT sendOrderInsertRsp(msg);
        return;
    }
    CThostFtdcInputOrderField ord ;
    memset(&ord, 0, sizeof(ord));
    strcpy_s(ord.BrokerID, "9999");
    strcpy_s(ord.InvestorID, "094287");
    // 由柜台按 InstrumentID 自动识别交易所，避免写死 SHFE 导致跨交易所报单异常。
    ord.ExchangeID[0] = '\0';
    strcpy_s(ord.InstrumentID,dm.toStdString().data() );
    sprintf(ORDER_REF,"%d",iRequestID);
    strcpy_s(ord.OrderRef,ORDER_REF );

    ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;//限价
   if(lx =="kd"){
        ord.Direction = THOST_FTDC_D_Buy;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//
    } 
    else if(lx =="pd"){     //普通多头平仓
        ord.Direction = THOST_FTDC_D_Buy;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//  这里有问题啊， 只能平今啊 ！！！！ 
    }
    else if(lx =="kk"){
        ord.Direction = THOST_FTDC_D_Sell;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;//
    }
    else if(lx =="pk"){  //普通空头平仓
        ord.Direction = THOST_FTDC_D_Sell;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;//
    }

    else if (lx == "pdj") {     //多头平仓平今
        ord.Direction = THOST_FTDC_D_Buy;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//  这里有问题啊， 只能平今啊 ！！！！ 
    }
       
    else if (lx == "pkj") {  //空头平仓平今
        ord.Direction = THOST_FTDC_D_Sell;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;//
    }
       
    else if (lx == "pdz") {     //多头平仓平昨
        ord.Direction = THOST_FTDC_D_Buy;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//  这里有问题啊， 只能平今啊 ！！！！ 
    }

    else if (lx == "pkz") {  //空头平仓平昨
        ord.Direction = THOST_FTDC_D_Sell;//
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;//
    }
       
    ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;//投机
    ord.LimitPrice = price;
    ord.VolumeTotalOriginal = lots;
    ord.TimeCondition = THOST_FTDC_TC_GFD;///当日有效
    ord.VolumeCondition = THOST_FTDC_VC_AV;///任意数量
    ord.MinVolume = 1;
    ord.ContingentCondition = THOST_FTDC_CC_Immediately;
    ord.StopPrice = 0;
    ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
    ord.IsAutoSuspend = 0;
    const int reqId = ++iRequestID;
    const int ret = pUserApi->ReqOrderInsert(&ord, reqId);
    if (ret != 0) {
        const QString msg = QString("ReqOrderInsert call failed, ret=%1, inst=%2, type=%3, lots=%4, reqId=%5")
            .arg(ret)
            .arg(dm)
            .arg(lx)
            .arg(lots)
            .arg(reqId);
        TradeLogger::instance().logError(msg);
        Q_EMIT sendOrderInsertRsp(msg);
    }
};

void CTraderSpi::OnRspQryOrder(CThostFtdcOrderField *pOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
  
    if (bIsLast && !IsErrorRspInfo(pRspInfo)) {
        Sleep(1000);
        CThostFtdcQryOrderField req;
        memset(&req, 0, sizeof(req));
        strcpy(req.BrokerID, "9999");
        strcpy(req.InvestorID, "094287");

        pUserApi->ReqQryOrder(&req, ++iRequestID);
    }
    
    if (pOrder) {
        if (!HasOrderSysID(pOrder->OrderSysID)) {
            qDebug() << "skip OnRspQryOrder without OrderSysID";
            return;
        }
     QString ztwk;
        if (pOrder->OrderStatus == THOST_FTDC_OST_AllTraded) {
            ztwk = QString::fromLocal8Bit("全部成交");
        }
        else if (pOrder->OrderStatus == THOST_FTDC_OST_PartTradedQueueing || pOrder->OrderStatus == THOST_FTDC_OST_PartTradedNotQueueing) {
            ztwk = QString::fromLocal8Bit("部分成交");
        }
        else if (pOrder->OrderStatus == THOST_FTDC_OST_NoTradeQueueing || pOrder->OrderStatus == THOST_FTDC_OST_NoTradeNotQueueing) {
            ztwk = QString::fromLocal8Bit("未成交");
        }
        else if (pOrder->OrderStatus == THOST_FTDC_OST_Canceled) {
            ztwk = QString::fromLocal8Bit("已撤单");
        }
        else {
                return;
        }

        QString wttimewk = pOrder->InsertTime;
        QString dmwk = pOrder->InstrumentID;
        QString bswk = (QString)pOrder->Direction;
        QString kpwk = (QString)pOrder->CombOffsetFlag;
        QString lotswk = QString::number(pOrder->VolumeTotalOriginal);
        QString pricewk = QString::number(pOrder->LimitPrice);

        QString wthwk = pOrder->OrderSysID;
        QString jyswk = pOrder->ExchangeID;
        //新补
        QString lotsRestwk = QString::number(pOrder->VolumeTotal);
        QString WTdatawk = wttimewk + "," + dmwk + "," + bswk + "," + kpwk + "," + lotswk + "," + pricewk + "," + ztwk + "," + wthwk + "," + jyswk + "," + lotsRestwk;
         emit sendDataWKFastRtn(WTdatawk);

    }
   
};

void CTraderSpi::OnRspQryInvestorPosition(CThostFtdcInvestorPositionField *pInvestorPosition, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    qDebug("<OnRspQryInvestorPosition>\n");
    if(pInvestorPosition == nullptr)return;
    QString dm = pInvestorPosition->InstrumentID;
    QString lx = (QString)pInvestorPosition->PosiDirection;
    int  lots = pInvestorPosition->Position;
    double cb = pInvestorPosition->PositionCost/lots/hy(dm).hycs;

    QString CCdata = dm +"," +lx +"," +QString::number(lots) +"," +QString("%1").arg(cb,0,'f',2);
   
    
    emit sendDataCC(CCdata);

    if(bIsLast&&!IsErrorRspInfo(pRspInfo)){
        //ReqOrderInsert();
    }

}

bool CTraderSpi::IsErrorRspInfo(CThostFtdcRspInfoField *pRspInfo)
{
    bool bResult = ((pRspInfo) && (pRspInfo->ErrorID != 0));
    if (bResult)
    {
        cerr << "-->>ErrorID = " << pRspInfo->ErrorID << ", ErrorMsg =" << pRspInfo->ErrorMsg << endl;
    }
    return bResult;

}

void CTraderSpi::ReqQryTradingAccount()
{
    CThostFtdcQryTradingAccountField req;
    memset(&req,0,sizeof(req));
    strcpy(req.BrokerID,"9999");
    strcpy(req.InvestorID,"094287");
    pUserApi->ReqQryTradingAccount(&req,++iRequestID);
};

void CTraderSpi::OnRspQryTradingAccount(CThostFtdcTradingAccountField *pTradingAccount, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    QString accout = pTradingAccount->AccountID;
    double zqy = pTradingAccount->Balance;
    double bzj = pTradingAccount->FrozenMargin;
    double kyzj = pTradingAccount->Available;
    double fxd = bzj*100/zqy;

    QString datazj =accout + "," +QString("%1").arg(zqy,0,'f',2)+ "," +QString::number(bzj)+ "," +QString("%1").arg(kyzj,0,'f',2)+ "," +QString::number(fxd);
    emit sendDataZJ(datazj);
    if(bIsLast&&!IsErrorRspInfo(pRspInfo)){
            Sleep(2000);
            ReqQryInvestorPosition();
        }


};

void CTraderSpi::ReqQryInstrument()
{
    CThostFtdcQryInstrumentField req;
    memset(&req,0,sizeof(req));
    strcpy(req.InstrumentID,INSTRUMENT_ID);
    pUserApi->ReqQryInstrument(&req,++iRequestID);



};

void CTraderSpi::OnRspQryInstrument(CThostFtdcInstrumentField *pInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    qDebug("<OnRspQryInstrument>\n");


    if(bIsLast&&!IsErrorRspInfo(pRspInfo)){
        Sleep(1000);
        ReqQryTradingAccount();
    }

    QString dm =pInstrument->InstrumentID;
    QString mc = QString::fromLocal8Bit(pInstrument->InstrumentName);
    QString cs =QString::number(pInstrument->VolumeMultiple);
    QString PriceTickWK =QString::number(pInstrument->PriceTick);


    QString hy = dm +","+mc+","+cs+","+ PriceTickWK;
    emit sendDataHY(hy);
   
}

void CTraderSpi::OnRspSettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField *pSettlementInfoConfirm, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    if(bIsLast&&!IsErrorRspInfo(pRspInfo)){
      ReqQryInstrument();

         
    }
};

void CTraderSpi::ReqSettlementInfoConfirm()
{
    CThostFtdcSettlementInfoConfirmField req;
    memset(&req,0,sizeof(req));
    strcpy(req.BrokerID,"9999");
    strcpy(req.InvestorID,"094287");
    pUserApi->ReqSettlementInfoConfirm(&req,++iRequestID);
};

void CTraderSpi::OnRspQrySettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField *pSettlementInfoConfirm, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{




};

void CTraderSpi::OnRspError(CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    if (pRspInfo != nullptr && pRspInfo->ErrorID != 0) {
        const QString errMsg = DecodeRspErrorMsg(pRspInfo->ErrorMsg);
        const QString uiMsg = QString("OnRspError ErrorID=%1, msg=%2, reqId=%3")
            .arg(pRspInfo->ErrorID)
            .arg(errMsg)
            .arg(nRequestID);
        qDebug() << "OnRspError, reqId=" << nRequestID
                 << ", errorId=" << pRspInfo->ErrorID
                 << ", errorMsg=" << errMsg;
        TradeLogger::instance().logError(QString("OnRspError reqId=%1, errorId=%2, msg=%3")
            .arg(nRequestID).arg(pRspInfo->ErrorID).arg(errMsg));
        Q_EMIT sendOrderInsertRsp(uiMsg);
    }

    foreach(CThostFtdcTraderSpi* traderSpi, m_SpiList)
    {
        traderSpi->OnRspError(pRspInfo,nRequestID,bIsLast);
    }


};

void CTraderSpi::OnErrRtnOrderInsert(CThostFtdcInputOrderField* pInputOrder, CThostFtdcRspInfoField* pRspInfo)
{
    const QString inst = (pInputOrder ? QString::fromLocal8Bit(pInputOrder->InstrumentID) : QString());
    const QString dir = (pInputOrder ? QString::number((int)pInputOrder->Direction) : QString());
    const QString off = (pInputOrder ? QString::number((int)pInputOrder->CombOffsetFlag[0]) : QString());
    const int lots = (pInputOrder ? (int)pInputOrder->VolumeTotalOriginal : 0);
    const int errId = (pRspInfo ? pRspInfo->ErrorID : 0);
    const QString errMsg = (pRspInfo ? DecodeRspErrorMsg(pRspInfo->ErrorMsg) : QString("unknown"));
    const QString msg = QString("OnErrRtnOrderInsert ErrorID=%1, msg=%2, inst=%3, dir=%4, offset=%5, lots=%6")
        .arg(errId)
        .arg(errMsg)
        .arg(inst)
        .arg(dir)
        .arg(off)
        .arg(lots);
    TradeLogger::instance().logError(msg);
    Q_EMIT sendOrderInsertRsp(msg);
    qDebug() << msg;
}

void CTraderSpi::OnRtnOrder(CThostFtdcOrderField *pOrder)
{
    if (pOrder == nullptr) {
        return;
    }
    const bool hasOrderSysID = HasOrderSysID(pOrder->OrderSysID);
    if (!hasOrderSysID) {
        qDebug() << "OnRtnOrder without OrderSysID, keep processing for reject reason";
    }
    qDebug("<OnRtnOrder>\n");
    qDebug() << "OrderStatus:" << (int)pOrder->OrderStatus;

    QString ztThost = pOrder->OrderStatus;
    QString zt ;
     if(pOrder->OrderStatus==THOST_FTDC_OST_AllTraded){
        zt = QString::fromLocal8Bit("全部成交");
    }
    else if(pOrder->OrderStatus==THOST_FTDC_OST_PartTradedQueueing ||pOrder->OrderStatus==THOST_FTDC_OST_PartTradedNotQueueing){
        zt = QString::fromLocal8Bit("部分成交");
    }
    else if(pOrder->OrderStatus==THOST_FTDC_OST_NoTradeQueueing ||pOrder->OrderStatus==THOST_FTDC_OST_NoTradeNotQueueing){
        zt = QString::fromLocal8Bit("未成交");
    }
    else if(pOrder->OrderStatus==THOST_FTDC_OST_Canceled){
        zt = QString::fromLocal8Bit("已撤单");
    }
    else {
        zt = QString::fromLocal8Bit("未知状态:") + QString::number(pOrder->OrderStatus);
        // 不再 return，继续发送信号
    }

    QString wttime = pOrder->InsertTime;
    QString dm = pOrder->InstrumentID;
    QString bs = (QString)pOrder->Direction;  //bs 是buy and sell
    QString kp = (QString)pOrder->CombOffsetFlag;
    QString lots = QString::number(pOrder->VolumeTotalOriginal);
    QString price = QString::number(pOrder->LimitPrice);
    QString wth = hasOrderSysID ? QString::fromLocal8Bit(pOrder->OrderSysID) : QString("N/A");
    QString jys = pOrder->ExchangeID;
    const QString statusMsg = DecodeRspErrorMsg(pOrder->StatusMsg);
    QString WTdata = wttime + "," + dm + "," +bs + "," + kp +","+lots+","+price+","+zt+","+wth+","+jys;
    TradeLogger::instance().logMonitor(QString("Order rtn, instrument=%1, status=%2, orderSysId=%3, exchange=%4")
        .arg(dm).arg(zt).arg(wth).arg(jys));
    qDebug() << "emit sendDataWT:" << WTdata;
    emit sendDataWT(WTdata);
    if (!statusMsg.trimmed().isEmpty()) {
        const QString uiMsg = QString("OnRtnOrder status=%1, msg=%2, inst=%3, lots=%4, orderSysId=%5, exchange=%6")
            .arg(zt)
            .arg(statusMsg)
            .arg(dm)
            .arg(lots)
            .arg(wth)
            .arg(jys);
        Q_EMIT sendOrderInsertRsp(uiMsg);
        TradeLogger::instance().logMonitor(uiMsg);
    }

    QString LastOrderBrokerID = pOrder->BrokerID;
    QString LastOrderOrderSysID = pOrder->OrderSysID;
    QString LastOrderExchangeID = pOrder->ExchangeID;
    QString LastOrderStatus = pOrder->OrderStatus;
    QString LastOrderActionThings = LastOrderBrokerID + "," + LastOrderOrderSysID + "," + LastOrderExchangeID + "," + LastOrderStatus;
    emit sendDataWKSecondOrder(LastOrderActionThings);


}
void CTraderSpi::OnRtnTrade(CThostFtdcTradeField *pTrade)
{
    qDebug("OnRtnTrade............");


    QString cjtime = pTrade->TradeTime;
    QString dm = pTrade->InstrumentID;
    QString bs = (QString)pTrade->Direction;
    QString kp = (QString)pTrade->OffsetFlag;
    QString lots = QString::number( pTrade->Volume);
    QString price = QString::number( pTrade->Price);
    QString wth = pTrade->OrderSysID;
    QString jys = pTrade->ExchangeID;

    QString CTdata = cjtime + "," + dm + "," +bs + "," + kp +","+lots+","+price+","+wth+","+jys;
    TradeLogger::instance().logTrade(QString("Trade rtn, instrument=%1, lots=%2, price=%3, orderSysId=%4")
        .arg(dm).arg(lots).arg(price).arg(wth));
    emit sendDataCJ(CTdata);

}

bool CTraderSpi::IsMyOrder(CThostFtdcOrderField *pOrder)
{
    return ((pOrder->FrontID == FRONT_ID)&&(pOrder->SessionID ==SESSION_ID));
}

bool CTraderSpi::IsTradingOrder(CThostFtdcOrderField *pOrder)
{
    return ((pOrder->OrderStatus != THOST_FTDC_OST_PartTradedNotQueueing)
            &&(pOrder->OrderStatus != THOST_FTDC_OST_Canceled)
            &&(pOrder->OrderStatus != THOST_FTDC_OST_AllTraded));
}

CTraderSpi::CTraderSpi(QObject *parent) : QObject(parent)
{
    this->setParent(parent);
}

CTraderSpi::HYstruct CTraderSpi::hy(QString dm)
{
    HYstruct myhy;
    for(int i=0;i<2800;i++){
        if(dm==Hyarray[i][0]){
            myhy.hycs = Hyarray[i][2].toInt();
            myhy.hyds = Hyarray[i][3].toDouble();
            break;
        }
    }
    return myhy;
}


void CTraderSpi::OnRspOrderAction(CThostFtdcInputOrderActionField* pInputOrderAction, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)

{
   // 这是撤单请求应答，实际委托状态变化仍以 OnRtnOrder 为准
    QString actionResult = "OrderActionRsp OK";
    if (pRspInfo != nullptr && pRspInfo->ErrorID != 0) {
        actionResult = QString("OrderActionRsp ErrorID=%1, Msg=%2")
                .arg(pRspInfo->ErrorID)
                .arg(DecodeRspErrorMsg(pRspInfo->ErrorMsg));
        TradeLogger::instance().logError(actionResult);
    } else {
        TradeLogger::instance().logTrade("OrderActionRsp OK");
    }

    if (pInputOrderAction != nullptr) {
        qDebug() << "OnRspOrderAction, reqId=" << nRequestID
                 << ", bIsLast=" << bIsLast
                 << ", ExchangeID=" << pInputOrderAction->ExchangeID
                 << ", OrderSysID=[" << pInputOrderAction->OrderSysID << "]"
                 << ", ActionFlag=" << (int)pInputOrderAction->ActionFlag
                 << ", result=" << actionResult;
    }
    else {
        qDebug() << "OnRspOrderAction, reqId=" << nRequestID
                 << ", bIsLast=" << bIsLast
                 << ", result=" << actionResult;
    }

    emit(actionResult);
}

void CTraderSpi::OnErrRtnOrderAction(CThostFtdcOrderActionField* pOrderAction, CThostFtdcRspInfoField* pRspInfo)
{
    const int errId = (pRspInfo == nullptr) ? 0 : pRspInfo->ErrorID;
    const QString errMsg = (pRspInfo == nullptr)
        ? QString("unknown")
        : DecodeRspErrorMsg(pRspInfo->ErrorMsg);
    if (pOrderAction != nullptr) {
        qDebug() << "OnErrRtnOrderAction, errorId=" << errId
                 << ", errorMsg=" << errMsg
                 << ", ExchangeID=" << pOrderAction->ExchangeID
                 << ", OrderSysID=[" << pOrderAction->OrderSysID << "]"
                 << ", ActionFlag=" << (int)pOrderAction->ActionFlag;
        TradeLogger::instance().logError(QString("OnErrRtnOrderAction errorId=%1, msg=%2, orderSysId=%3, exchange=%4")
            .arg(errId).arg(errMsg).arg(pOrderAction->OrderSysID).arg(pOrderAction->ExchangeID));
    } else {
        qDebug() << "OnErrRtnOrderAction, errorId=" << errId
                 << ", errorMsg=" << errMsg;
        TradeLogger::instance().logError(QString("OnErrRtnOrderAction errorId=%1, msg=%2")
            .arg(errId).arg(errMsg));
    }
}

