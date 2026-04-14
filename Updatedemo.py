# =============================================================================
# Author: Keven Wang
# Date: 2026-02-09
# Illustration: 
# 1. 更新每日数据

# =============================================================================
import pymongo
from datetime import datetime, timedelta
import pymongo
from datetime import datetime, timedelta
from smtplib import SMTP_SSL, SMTPException
from email.mime.text import MIMEText
from email.mime.multipart import MIMEMultipart
from email.header import Header
from loguru import logger
import os
import pandas as pd
import rqdatac
import mysql.connector

def update_hs300_data(Inputdate):
    这里发个demo
    return True
# 发送邮件的函数
def send_email(title: str, content: str):
    sender_ = '15525171170@163.com'
    receiver = [

        '3138404588@qq.com'

    ]

    msg = MIMEMultipart()
    msg["Subject"] = Header(title, 'utf-8')
    msg["From"] = sender_
    msg['To'] = ";".join(receiver)
    msg.attach(MIMEText(content, 'plain', 'utf-8'))

    host_server = 'smtp.163.com'
    pwd = 'JDb4F9An9qQDV5DV'  # 请确保这是正确的授权�?

    try:
        smtp = SMTP_SSL(host_server)
        smtp.login(sender_, pwd)
        smtp.sendmail(sender_, receiver, msg.as_string())
        smtp.quit()
        logger.info(f'邮件发送成功！')
    except SMTPException as e:
        logger.error(f'邮件发送失败！错误信息：{e}')


# 连接mongodb数据�?

if __name__ == '__main__':
    # 读取Excel文件


  
    df = pd.read_csv('D:\\wuzhi_python\\update_HS300_daily\\trade_dates_all.csv')
    # 确保trade_date列是日期格式
    df['trade_date'] = pd.to_datetime(df['trade_date'])
    # 获取今天的日�?
    today = datetime.now().date()
    today_str = today.isoformat()
    # 判断今天是否是交易日
    is_trade_day = today in df['trade_date'].dt.date.values

 
 
    print(f"今天是否是交易日: {is_trade_day}")
  
  

    if is_trade_day:
        # 获取今天的日�?
        today = datetime.now().date()
        today_str = today.strftime('%Y/%m/%d')
        print(f"今日交易日期: {today_str}")
        
        # 执行数据更新
        result = update_hs300_data(today_str)
        
        # 根据更新结果发送邮�?
        if result is not None:
            send_email('沪深300指数日K线数据更新成�?', f'沪深300指数日K线数据更新成功，日期为{today_str}')
        else:
            send_email('沪深300指数日K线数据更新失�?', f'沪深300指数日K线数据更新失败，日期为{today_str}')
            logger.error(f"沪深300指数日K线数据更新失败，日期为{today_str}")








    else:
        logger.info("今天不是交易�?")