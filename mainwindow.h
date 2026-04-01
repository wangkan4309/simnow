#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "tradespi.h"
#include <QMainWindow>
#include "ThostFtdcTraderApi.h"
#include "ThostFtdcMdApi.h"
#include <QDebug>
#include<QtNetwork>
#include <QSqlDatabase>
#include <map>
#include <ctime>
#include <unordered_set>
#include <unordered_map> // 引入 unordered_map 做MACD时间排序时候
#include <string>
#include <cmath>
// 做一分钟K线相关结构
struct DataRecord {
    string time;
    double currentPrice;
};
//回测导入数据代码
struct TickData {
    string instrumentID;
    string time;
    double lastPrice;
    double bid1Price;
    double bid1Vol;
    double ask1Price;
    double ask1Vol;
    double volumeD;
};
struct DataRecordTick {
    std::string variety;
    std::string time;
    double currentPrice;
    double buyPrice1;
    int buyVolume1;
    double sellPrice1;
    int sellVolume1;
    // 如果有其他字段，可以在这里添加
};
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow, public CThostFtdcTraderSpi, public CThostFtdcMdSpi
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    CTraderSpi* ptdUserSpi = nullptr;


signals:
    void sendDataWT_4(QString);


private slots:
    void on_pushButton_5_clicked();
    void ReceiveHQ(QString);
    void ReceiveCJ(QString);
    void ReceiveWT(QString);
    void ReceiveCC(QString);
    void ReceiveZJ(QString);
    void ReceiveHY(QString);
    void OnWTmenu(const QPoint& pt);
    void ct();
    //补充3个确定交易日的函数
    bool isNonTradingDay(int year, int month, int day, const std::unordered_set<std::string>& holidays);
    std::unordered_set<std::string> readHolidaysFromCSV(const std::string& filename);
    std::vector<std::string> getTradingDays(int year, const std::unordered_set<std::string>& holidays);

    void on_pushButton_3_clicked();
    void on_pushButton_29_clicked();
    void on_pushButton_4_clicked();
    void on_pushButton_logout_clicked();
    void on_pushButton_6_clicked();
    void on_pushButton_7_clicked();
    void on_pushButton_T1_clicked();
    void on_pushButton_16_clicked();



    void on_pushButton_32_clicked();
    void ReceiveWKFastRtn(QString);

    void  ReceivehyWK(QString);

    void on_pushButton_temp1_clicked();
    void on_pushButton_temp2_clicked();
    void on_pushButton_temp3_clicked();
    void on_pushButton_temp4_clicked();
    void on_pushButton_temp5_clicked();
    void on_pushButton_temp6_clicked();
    void on_pushButton_temp7_clicked();
    void on_pushButton_testEmail_clicked();

    /// 订单插入（下单）回报：用于显示“资金不足/持仓不足/市场状态错误”等柜台拦截信息
    void ReceiveOrderInsertRsp(QString msg);

    //制作1分钟K线相关函数
    string minuteKey(const string& time);
    //用来做1分钟线的OHLC
    map<string, tuple<double, double, double, double>> generateOHLCV(const vector<DataRecord>& records);

    //用来做当日k线的OHLC 返回HL
    tuple<double, double> calculateOHLC(const string& filename);
    tuple<double, double> calculateOHLCDOC(const string& filename);
    //返回 9点 15点 和两点半收盘的价格：
    tuple<double, double, double> ShowSpecialData(const string& filename);

    //回测部分
    vector<TickData> readTickData(const std::string& fileName);

    //画k线
    void on_pushButton_PlotKline_2_clicked();
    //做策略2时候补的导入1分钟k线函数
    DataRecordTick parseLine(const std::string& line);
    vector<DataRecordTick> readDataFromFile(const std::string& filename);
    unordered_map<std::string, std::tuple<double, double, double, double>> generateOHLCVTick(const std::vector<DataRecordTick>& records);
    unordered_map<string, tuple<double, double, double, double>> generateOHLCVTickCurrentPrice(const vector<DataRecord>& records); //做MACD时候用到的是这个函数

    //做三分钟K线函数
    int timeToMinutesSince2100(const std::string& timeStr);
    unordered_map<string, tuple<double, double, double, double>> generateOHLCVTickCurrentPriceMin3(const vector<DataRecord>& records);

    static int minutesSince2100(const std::string& timeStr);
    bool stringToMinutes(const std::string& str, int& minutes);

    //做MACD的辅助函数
    double exponentialMovingAverage(const std::vector<double>& prices, int period, int index, double multiplier);
    void calculateMACD(const std::vector<double>& closePrices, int shortPeriod, int longPeriod, int signalPeriod,
        std::vector<double>& DIF, std::vector<double>& DEA, std::vector<double>& MACDHistogram);

    //MACD 上一区间的函数
    double processMACDlastMinLowWhenNegative(const std::vector<double>& lowT10, const std::vector<double>& MACDHistogram);
    double processMACDlastMaxHighWhenPositive(const std::vector<double>& highT10, const std::vector<double>& MACDHistogram);
    DataRecord parseLineForCurrentPrice(const string& line);
    vector<DataRecord> readDataFromFileCurrentPrice(const string& filename);

    //修复MACD排序问题
    static int timeToMinutesSince1800(const std::string& timeStr);
    static bool customTimeCompare(const std::string& a, const std::string& b);
    //修复MACD排序问题3分钟
    bool compareOHLCVIntervals(const std::pair<std::string, std::tuple<double, double, double, double>>& a,
        const std::pair<std::string, std::tuple<double, double, double, double>>& b);
    static string minutesToTimeString(int minutes);
    static bool compareIntervals(const std::pair<std::string, std::tuple<double, double, double, double>>& a,
        const std::pair<std::string, std::tuple<double, double, double, double>>& b);

    // 网络检测相关
    void updateNetworkStatus(bool connected);
    void on_pushButton_TestNetwork_clicked();




private:
    int getOrderAlertThreshold() const;
    int getCancelAlertThreshold() const;
    void refreshMonitorCountersUi();
    void notifyMonitorAlert(const QString& title, const QString& content, bool isError = false);
    void trySendEmailAlert(const QString& title, const QString& content);
    void checkSslStatus();

private:
    Ui::MainWindow *ui;
    int iRequestID;
    int m_orderCount = 0;
    int m_cancelCount = 0;
    bool m_wasDisconnected = false;
};

#endif
