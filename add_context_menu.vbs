Set fso = CreateObject("Scripting.FileSystemObject")
Set file = fso.OpenTextFile("d:\EthanCTP\公司测试工作\CTPBreak202602M39\mainwindow.cpp", 1, False, -2) ' -2 = Default encoding (GBK)
content = file.ReadAll
file.Close

' 在 connect(ui->pushButton_logout 之后添加右键菜单设置
oldText = "connect(ui->pushButton_logout, SIGNAL(clicked()), this, SLOT(on_pushButton_logout_clicked()));" & vbCrLf & vbCrLf & vbCrLf & vbCrLf & vbTab & "//点击导入前几日 K 线"
newText = "connect(ui->pushButton_logout, SIGNAL(clicked()), this, SLOT(on_pushButton_logout_clicked()));" & vbCrLf & vbCrLf & "    // 为 tableWT_2 启用右键菜单" & vbCrLf & "    ui->tableWT_2->setContextMenuPolicy(Qt::CustomContextMenu);" & vbCrLf & "    connect(ui->tableWT_2, &QTableWidget::customContextMenuRequested, this, &MainWindow::OnWTmenu);" & vbCrLf & vbCrLf & vbTab & "//点击导入前几日 K 线"

content = Replace(content, oldText, newText)

Set file = fso.OpenTextFile("d:\EthanCTP\公司测试工作\CTPBreak202602M39\mainwindow.cpp", 2, False, -2)
file.Write content
file.Close

WScript.Echo "Done!"
