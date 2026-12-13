#pragma execution_character_set("utf-8")
#include "DatabaseWidget.h"
#include "ModelDataManager.h"
#include "CalculateDataManager.h"
#include "xlsxdocument.h"

#include <QSplitter>
#include <QHBoxLayout>
#include <QTreeWidget>
#include <QProgressBar>
#include <QPushButton>
#include <QTreeWidgetItem>
#include <qmessagebox.h>
#include <QDir>
#include <QToolTip>
#include <QMessageBox>
#include <QMenu>
#include <QAction>
#include <QFileDialog>


void setTableCenter(QTableWidget* tableWidget) {
	// 遍历第一列的所有单元格，并设置内容居中
	for (int row = 0; row < tableWidget->rowCount(); ++row) {
		QTableWidgetItem* item = tableWidget->item(row, 0); // 获取第一列的单元格项
		if (item) {
			item->setTextAlignment(Qt::AlignCenter); // 设置文本居中
		}
	}
}


DatabaseWidget::DatabaseWidget(QWidget* parent)
	: QWidget(parent)
{
	ui.setupUi(this);

	ui.tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); // tableWidge随窗口大小变化

	QTableWidget* tableWidget = ui.tableWidget;
	tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
	tableWidget->setColumnWidth(0, 3);
	tableWidget->horizontalHeader()->setDefaultSectionSize(250); // 设置默认列宽
	tableWidget->verticalHeader()->setDefaultSectionSize(25); // 设置默认行高

	tableWidget->horizontalHeader()->setStretchLastSection(true);
	
	tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents); //行高自适应开关
	// 加载完数据强制刷新尺寸
	//connect(tableWidget->model(), &QAbstractItemModel::dataChanged, tableWidget, &QTableWidget::resizeRowsToContents);
	connect(tableWidget->horizontalHeader(), &QHeaderView::sectionResized, tableWidget, &QTableWidget::resizeRowsToContents);

	// 启用右键菜单
	tableWidget->setContextMenuPolicy(Qt::CustomContextMenu);
	// 设置选择行为 - 选择整行
	tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
	// 开启鼠标捕获
	tableWidget->setMouseTracking(true);

	QTreeWidget* treeWidget = ui.treeWidget;
	treeWidget->clear();

	QTreeWidgetItem* material = new QTreeWidgetItem(treeWidget);
	material->setText(0, "材料数据管理");
	material->setIcon(0, QIcon(":/src/data_metals.svg"));

	QTreeWidgetItem* metals = new QTreeWidgetItem();
	metals->setText(0, "壳体材料");
	metals->setIcon(0, QIcon(":/src/data_metals.svg"));

	QTreeWidgetItem* metal = new QTreeWidgetItem();
	metal->setText(0, "金属材料");
	metal->setIcon(0, QIcon(":/src/data_metals.svg"));
	QTreeWidgetItem* nonmetallic = new QTreeWidgetItem();
	nonmetallic->setText(0, "非金属材料");
	nonmetallic->setIcon(0, QIcon(":/src/data_metals.svg"));
	metals->addChild(metal);
	metals->addChild(nonmetallic);


	

	QTreeWidgetItem* propellants = new QTreeWidgetItem();
	propellants->setText(0, "含能材料");
	propellants->setIcon(0, QIcon(":/src/data_propellants.svg"));
	QTreeWidgetItem* outheat = new QTreeWidgetItem();
	outheat->setText(0, "外防热材料");
	outheat->setIcon(0, QIcon(":/src/data_outheat.svg"));
	QTreeWidgetItem* insulatingheat = new QTreeWidgetItem();
	insulatingheat->setText(0, "绝热层材料");
	insulatingheat->setIcon(0, QIcon(":/src/data_insulatingheat.svg"));
	QTreeWidgetItem* nozzle = new QTreeWidgetItem();
	nozzle->setText(0, "喷管材料");
	nozzle->setIcon(0, QIcon(":/src/data_nozzle.svg"));
	


	material->addChild(metals);
	material->addChild(propellants);
	material->addChild(outheat);
	material->addChild(insulatingheat);
	material->addChild(nozzle);

	QTreeWidgetItem* judgment = new QTreeWidgetItem(treeWidget);
	judgment->setText(0, "标准数据管理");
	judgment->setIcon(0, QIcon(":/src/data_judgment.svg"));
	//QTreeWidgetItem* standard = new QTreeWidgetItem();
	//standard->setText(0, "国军标数据库");
	//QTreeWidgetItem* sea = new QTreeWidgetItem();
	//sea->setText(0, "海军标数据库");
	//national->addChild(standard);
	//national->addChild(sea);

	QTreeWidgetItem* calculation = new QTreeWidgetItem(treeWidget);
	calculation->setText(0, "计算模型数据管理");
	calculation->setIcon(0, QIcon(":/src/data_calculation.svg"));

	QTreeWidgetItem* fallAnalysisData = new QTreeWidgetItem();
	fallAnalysisData->setText(0, "1.跌落模型");
	fallAnalysisData->setIcon(0, QIcon(":/src/data_calculation.svg"));

	/*QTreeWidgetItem* zero = new QTreeWidgetItem();
	zero->setText(0, "0°");
	zero->setIcon(0, QIcon(":/src/data_calculation.svg"));
	QTreeWidgetItem* fortyFive = new QTreeWidgetItem();
	fortyFive->setText(0, "45°");
	fortyFive->setIcon(0, QIcon(":/src/data_calculation.svg"));
	QTreeWidgetItem* ninty = new QTreeWidgetItem();
	ninty->setText(0, "90°");
	ninty->setIcon(0, QIcon(":/src/data_calculation.svg"));
	fallAnalysisData->addChild(zero);
	fallAnalysisData->addChild(fortyFive);
	fallAnalysisData->addChild(ninty);*/



	QTreeWidgetItem* fastCombustionAnalysisData = new QTreeWidgetItem();
	fastCombustionAnalysisData->setText(0, "2.快速烤燃模型");
	fastCombustionAnalysisData->setIcon(0, QIcon(":/src/data_calculation.svg"));

	QTreeWidgetItem* slowCombustionAnalysisData = new QTreeWidgetItem();
	slowCombustionAnalysisData->setText(0, "3.慢速烤燃模型");
	slowCombustionAnalysisData->setIcon(0, QIcon(":/src/data_calculation.svg"));

	QTreeWidgetItem* shootAnalysisData = new QTreeWidgetItem();
	shootAnalysisData->setText(0, "4.枪击模型");
	shootAnalysisData->setIcon(0, QIcon(":/src/data_calculation.svg"));

	QTreeWidgetItem* jetImpactAnalysisData = new QTreeWidgetItem();
	jetImpactAnalysisData->setText(0, "5.射流冲击模型");
	jetImpactAnalysisData->setIcon(0, QIcon(":/src/data_calculation.svg"));

	QTreeWidgetItem* fragmentationImpactAnalysisData = new QTreeWidgetItem();
	fragmentationImpactAnalysisData->setText(0, "6.破片撞击模型");
	fragmentationImpactAnalysisData->setIcon(0, QIcon(":/src/data_calculation.svg"));

	QTreeWidgetItem* explosiveBlastAnalysisData = new QTreeWidgetItem();
	explosiveBlastAnalysisData->setText(0, "7.爆炸冲击波模型");
	explosiveBlastAnalysisData->setIcon(0, QIcon(":/src/data_calculation.svg"));

	QTreeWidgetItem* sacrificeExplosionAnalysisData = new QTreeWidgetItem();
	sacrificeExplosionAnalysisData->setText(0, "8.殉爆模型");
	sacrificeExplosionAnalysisData->setIcon(0, QIcon(":/src/data_calculation.svg"));

	QTreeWidgetItem* reactivityData = new QTreeWidgetItem();
	reactivityData->setText(0, "9.反应度模型");
	reactivityData->setIcon(0, QIcon(":/src/data_calculation.svg"));

		QTreeWidgetItem* initiationCriterion = new QTreeWidgetItem();
	initiationCriterion->setText(0, "起爆判据模型");
	initiationCriterion->setIcon(0, QIcon(":/src/data_calculation.svg"));
	QTreeWidgetItem* initiationTime = new QTreeWidgetItem();
	initiationTime->setText(0, "起爆时间模型");
	initiationTime->setIcon(0, QIcon(":/src/data_calculation.svg"));
	QTreeWidgetItem* reactivityModel = new QTreeWidgetItem();
	reactivityModel->setText(0, "反应度模型");
	reactivityModel->setIcon(0, QIcon(":/src/data_calculation.svg"));
	

	reactivityData->addChild(initiationCriterion);
	reactivityData->addChild(initiationTime);
	reactivityData->addChild(reactivityModel);



	calculation->addChild(fallAnalysisData);
	calculation->addChild(fastCombustionAnalysisData);
	calculation->addChild(slowCombustionAnalysisData);
	calculation->addChild(shootAnalysisData);
	calculation->addChild(jetImpactAnalysisData);
	calculation->addChild(fragmentationImpactAnalysisData);
	calculation->addChild(explosiveBlastAnalysisData);
	calculation->addChild(sacrificeExplosionAnalysisData);
	calculation->addChild(reactivityData);

	treeWidget->expandAll();

	/*QTreeWidgetItem* user = new QTreeWidgetItem(treeWidget);
	user->setText(0, "用户数据库");
	user->setIcon(0, QIcon(":/src/data_user.svg"));*/

	QPushButton* addBtn = ui.addBtn;
	addBtn->setIcon(QIcon(":/src/data_add.svg"));
	QPushButton* removeBtn = ui.removeBtn;
	removeBtn->setIcon(QIcon(":/src/data_remove.svg"));
	QPushButton* queryBtn = ui.queryBtn;
	queryBtn->setIcon(QIcon(":/src/data_query.svg"));
	QPushButton* saveBtn = ui.saveBtn;
	saveBtn->setIcon(QIcon(":/src/data_save.svg"));
	QPushButton* importBtn = ui.importBtn;
	importBtn->setIcon(QIcon(":/src/data_import.svg"));
	QPushButton* exportBtn = ui.exportBtn;
	exportBtn->setIcon(QIcon(":/src/data_export.svg"));
	QPushButton* resetBtn = ui.resetBtn;
	resetBtn->setIcon(QIcon(":/src/data_reset.svg"));
	QLineEdit* keyword = ui.queryName;


	// TreeItem信号槽
	connect(treeWidget, &QTreeWidget::itemClicked, this, &DatabaseWidget::onTreeItemClicked);

	// tableWidget信号槽
	connect(tableWidget, &QTableWidget::itemEntered, this, &DatabaseWidget::showTooltip);

	// 连接右键菜单信号
	connect(tableWidget, &QTableWidget::customContextMenuRequested,
		this, [=](const QPoint& pos) {
			// 获取右键点击的单元格
			QTableWidgetItem* item = tableWidget->itemAt(pos);
			if (!item) return;
			int row = item->row();
			if (row == 0) return;
			QTableWidgetItem* index = tableWidget->item(row, 0);
			if (!index) return;

			tableWidget->setCurrentCell(row, 0); // 选中整行
			contextMenu = new QMenu(this); // 创建菜单对象
			QAction* addAction = new QAction("新增", this);
			addAction->setIcon(QIcon(":/src/data_add.svg"));
			QAction* copyAction = new QAction("复制", this);
			copyAction->setIcon(QIcon(":/src/data_copy.svg"));
			QAction* removeAction = new QAction("删除", this);
			removeAction->setIcon(QIcon(":/src/data_remove.svg"));
			QAction* importAction = new QAction("导入", this);
			importAction->setIcon(QIcon(":/src/data_import.svg"));
			QAction* exportAction = new QAction("导出", this);
			exportAction->setIcon(QIcon(":/src/data_export.svg"));


			connect(addAction, &QAction::triggered, this, [this, row, tableWidget]() {
				int rowCount = tableWidget->rowCount(); // 获取总行数
				int colCount = tableWidget->columnCount(); // 获取总列数
				tableWidget->insertRow(rowCount);
				QTableWidgetItem* item = new QTableWidgetItem(QString::number(rowCount));
				item->setTextAlignment(Qt::AlignCenter);
				tableWidget->setItem(rowCount, 0, item);
				m_rowCount = m_rowCount + 1;
				// 滚动到新行
				tableWidget->scrollToBottom();
				tableWidget->selectRow(rowCount);
				});

			connect(copyAction, &QAction::triggered, this, [this, row, tableWidget]() {
				int rowCount = tableWidget->rowCount(); // 获取总行数
				int colCount = tableWidget->columnCount(); // 获取总列数
				// 在末尾添加新行
				tableWidget->insertRow(rowCount);
				// 复制数据
				for (int col = 0; col < m_columnCount; ++col) {
					if (col == 0)
					{
						QTableWidgetItem* item = new QTableWidgetItem(QString::number(rowCount));
						item->setTextAlignment(Qt::AlignCenter);
						tableWidget->setItem(rowCount, col, item);
					}
					else
					{
						QTableWidgetItem* sourceItem = tableWidget->item(row, col);
						if (sourceItem) {
							tableWidget->setItem(rowCount, col, new QTableWidgetItem(sourceItem->text()));
						}
					}

				}
				m_rowCount = m_rowCount + 1;
				// 滚动到新行
				tableWidget->scrollToBottom();
				tableWidget->selectRow(m_rowCount);
				});

			connect(removeAction, &QAction::triggered, this, [this, row, tableWidget]() {
				QList<QTableWidgetItem*> items = tableWidget->selectedItems();
				QSet<int> rows;
				foreach(QTableWidgetItem * item, items)
				{
					if (row != 0 || row > m_rowCount)
					{
						rows.insert(item->row());
					}
				}
				foreach(int r, rows) {
					tableWidget->removeRow(r);
				}
				rows.clear();
				});

			connect(importAction, &QAction::triggered, this, &DatabaseWidget::importData);
			connect(exportAction, &QAction::triggered, this, &DatabaseWidget::exportData);


			contextMenu->addAction(addAction); // 将动作添加到菜单中
			contextMenu->addAction(copyAction);
			contextMenu->addAction(removeAction);
			contextMenu->addAction(importAction);
			contextMenu->addAction(exportAction);
			contextMenu->exec(tableWidget->mapToGlobal(pos));

		});

	// 新增
	QObject::connect(addBtn, &QPushButton::clicked, [this, tableWidget]() {
		int rowCount = tableWidget->rowCount(); // 获取总行数
		int colCount = tableWidget->columnCount(); // 获取总列数
		tableWidget->insertRow(rowCount);
		QTableWidgetItem* item = new QTableWidgetItem(QString::number(rowCount));
		item->setTextAlignment(Qt::AlignCenter);
		tableWidget->setItem(rowCount, 0, item);
		m_rowCount = m_rowCount + 1;
		// 滚动到新行
		tableWidget->scrollToBottom();
		tableWidget->selectRow(rowCount);
		});

	// 删除
	QObject::connect(removeBtn, &QPushButton::clicked, [this, tableWidget]() {
		QList<QTableWidgetItem*> items = tableWidget->selectedItems();
		QSet<int> rows;
		foreach(QTableWidgetItem * item, items)
		{
			if (item->row() != 0 || item->row() > m_rowCount)
			{
				rows.insert(item->row());
			}
		}
		foreach(int row, rows) {
			tableWidget->removeRow(row);
		}
		rows.clear();
		m_rowCount = m_rowCount - 1;
		});

	// 导入
	connect(importBtn, &QPushButton::clicked, this, &DatabaseWidget::importData);

	// 导出
	connect(exportBtn, &QPushButton::clicked, this, &DatabaseWidget::exportData);

	// 查询
	QObject::connect(queryBtn, &QPushButton::clicked, [this, tableWidget, keyword]() {
		QString value = keyword->text();
		if (value.isEmpty()) {
			// 显示所有行
			for (int row = 0; row < tableWidget->rowCount(); ++row) {
				tableWidget->setRowHidden(row, false);
			}
			return;
		}
		for (int row = 1; row < tableWidget->rowCount(); ++row) {
			// 获取第二列的内容
			QTableWidgetItem* item = tableWidget->item(row, 1);
			if (!item) continue;

			// 检查是否包含关键词
			bool match = item->text().contains(value, Qt::CaseInsensitive);
			tableWidget->setRowHidden(row, !match);

		}
		});

	// 查询
	QObject::connect(resetBtn, &QPushButton::clicked, [this, tableWidget]() {
		for (int row = 0; row < tableWidget->rowCount(); ++row) {
			tableWidget->setRowHidden(row, false);
		}
		});

	// 保存
	QObject::connect(saveBtn, &QPushButton::clicked, [this, tableWidget]() {
		QString filepath = nullptr;
		QString sheetName = nullptr;
		QDir dir;

		// 设置数据文件读取路径
		auto ins = ModelDataManager::GetInstance();
		UserInfo info = ins->GetUserInfo();
		m_privateDirPath = info.workdir + "/database";
		QDir creatDir(m_privateDirPath);
		if (!creatDir.exists()) {
			bool isCreated = creatDir.mkpath(".");
			if (!isCreated)
			{
				QMessageBox::warning(this, "操作失败", "文件夹创建失败");
				return;
			}
		}

		if (currentDataaseType == "壳体材料" || currentDataaseType == "材料数据管理" || currentDataaseType == "金属材料")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/壳体金属材料.xlsx");
			sheetName = "壳体金属材料";
		}
		else if (currentDataaseType == "非金属材料")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/壳体非金属材料.xlsx");
			sheetName = "壳体非金属材料";
		}
		else if (currentDataaseType == "含能材料")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/推进剂材料.xlsx");
			sheetName = "推进剂材料";
		}
		else if (currentDataaseType == "绝热层材料")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/绝热层材料.xlsx");
			sheetName = "绝热层材料";
		}
		else if (currentDataaseType == "外防热材料")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/外防热材料.xlsx");
			sheetName = "外防热材料";
		}
		else if (currentDataaseType == "喷管材料")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/喷管材料.xlsx");
			sheetName = "喷管材料";
		}
		else if (currentDataaseType == "用户数据管理")
		{
			filepath = dir.absoluteFilePath("src/database/账号密码.xlsx");
			sheetName = "用户数据管理";
		}
		else if (currentDataaseType == "1.跌落模型" || currentDataaseType == "计算模型数据管理")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-跌落试验-0.xlsx");
			sheetName = "跌落试验-0";
		}
		else if (currentDataaseType == "0°")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-跌落试验-0.xlsx");
			sheetName = "跌落试验-0";
		}
		else if (currentDataaseType == "45°")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-跌落试验-45.xlsx");
			sheetName = "跌落试验-45";
		}
		else if (currentDataaseType == "90°")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-跌落试验-90.xlsx");
			sheetName = "跌落试验-90";
		}
		else if (currentDataaseType == "2.快速烤燃模型")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-快速烤燃试验.xlsx");
			sheetName = "快速烤燃试验";
		}
		else if (currentDataaseType == "3.慢速烤燃模型")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-慢速烤燃试验.xlsx");
			sheetName = "慢速烤燃试验";
		}
		else if (currentDataaseType == "4.枪击模型")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-枪击试验.xlsx");
			sheetName = "枪击试验";
		}
		else if (currentDataaseType == "5.射流冲击模型")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-射流冲击试验.xlsx");
			sheetName = "射流冲击试验";
		}
		else if (currentDataaseType == "6.破片撞击模型")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-破片撞击试验.xlsx");
			sheetName = "破片撞击试验";
		}
		else if (currentDataaseType == "7.爆炸冲击波模型")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-爆炸冲击波试验.xlsx");
			sheetName = "爆炸冲击波试验";
		}
		else if (currentDataaseType == "8.殉爆模型")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-殉爆试验.xlsx");
			sheetName = "殉爆试验";
		}
		else if (currentDataaseType == "标准数据管理")
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/标准数据管理.xlsx");
			sheetName = "标准数据管理";
		}
		else
		{
			filepath = dir.absoluteFilePath(m_privateDirPath + "/计算模型.xlsx");
			sheetName = "计算模型";
		}
		
		int rowCount = tableWidget->rowCount();
		int colCount = tableWidget->columnCount();
		// 检查表格是否有数据
		if (rowCount <= 1) {
			return;
		}

		// 创建Excel文档
		QXlsx::Document xlsx;
		// 设置工作表名称
		xlsx.renameSheet("Sheet1", sheetName);
		if (currentDataaseType == "用户数据管理")
		{
			for (int row = 0; row < rowCount; ++row) {
				for (int col = 0; col < colCount; ++col) {
					QTableWidgetItem* item = tableWidget->item(row, col);
					if (item) {
						xlsx.write(row + 1, col + 1, item->text());

					}
				}
			}
		}
		else
		{
			// 导出表格数据
			int xlsxRow = 0;
			for (int row = 0; row < rowCount; ++row) {
				if (row == 0 || row >= m_publicRowCount)
				{
					for (int col = 0; col < colCount; ++col) {
						QTableWidgetItem* item = tableWidget->item(row, col);
						if (item) {
							xlsx.write(xlsxRow + 1, col + 1, item->text());

						}
					}
					xlsxRow++;
				}
			}
		}
		// 保存文件
		if (xlsx.saveAs(filepath)) {
			QMessageBox::information(this, "标题", "保存成功");
		}
		else {
			QMessageBox::critical(this, "标题", "保存失败");
		}
		});

}

DatabaseWidget::~DatabaseWidget()
{}

QTableWidget* DatabaseWidget::getTableWid()
{
	return ui.tableWidget;
}
QTreeWidget* DatabaseWidget::getQTreeWid()
{
	return ui.treeWidget;
}

void DatabaseWidget::onTreeItemClicked(QTreeWidgetItem* item) {

	QTableWidget* tableWidge = getTableWid();
	tableWidge->setStyleSheet(R"(
        QTableWidget::item {
            white-space: nowrap; /* 禁止文本换行 */
            text-overflow: ellipsis; /* 可选：文本过长时显示省略号（...） */
        }
    )");
	auto ins = ModelDataManager::GetInstance();
	DatabaseInfo databaseInfo = ins->GetDatabaseInfo();

	auto calculateData = CalculateDataManager::GetInstance();
	auto calculateDataInfo = calculateData->GetCalculateDataInfo();

	QDir dir;
	currentDataaseType = item->text(0);
	QVector<QVector<QString>> m_data;
	//QMessageBox::information(nullptr, "信息", currentDataaseType);
	if (currentDataaseType == "壳体材料" || currentDataaseType == "材料数据管理" || currentDataaseType == "金属材料")
	{
		m_data = databaseInfo.m_metalData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "非金属材料")
	{
		m_data = databaseInfo.m_nonmetallicData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "含能材料")
	{
		m_data = databaseInfo.m_propellantsData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "外防热材料")
	{
		m_data = databaseInfo.m_outheatData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "绝热层材料")
	{
		m_data = databaseInfo.m_insulatingheatData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "喷管材料")
	{
		m_data = databaseInfo.m_nozzleData;
		ui.queryTitle->setText("材料牌号");
	}
	/*else if (currentDataaseType == "用户数据库")
	{
		filepath = dir.absoluteFilePath("src/database/账号密码.xlsx");
		ui.queryTitle->setText("账号");
	}*/
	else if (currentDataaseType == "1.跌落模型" || currentDataaseType == "计算模型数据管理")
	{
		m_data = calculateDataInfo.m_fallData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "0°")
	{
		m_data = calculateDataInfo.m_fallData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "45°")
	{
		m_data = calculateDataInfo.m_fallData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "90°")
	{
		m_data = calculateDataInfo.m_fallData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "2.快速烤燃模型")
	{
		m_data = calculateDataInfo.m_fastCombustionData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "3.慢速烤燃模型")
	{
		m_data = calculateDataInfo.m_slowCombustionData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "4.枪击模型")
	{
		m_data = calculateDataInfo.m_shootData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "5.射流冲击模型")
	{
		m_data = calculateDataInfo.m_jetImpactData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "6.破片撞击模型")
	{
		m_data = calculateDataInfo.m_fragmentationImpactData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "7.爆炸冲击波模型")
	{
		m_data = calculateDataInfo.m_explosiveBlastData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "8.殉爆模型")
	{
		m_data = calculateDataInfo.m_sacrificeExplosionData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "标准数据管理")
	{
		m_data = databaseInfo.m_judgmentData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "9.反应度模型" || currentDataaseType == "起爆判据模型")
	{
		m_data = calculateDataInfo.m_initiationCriterionData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "起爆时间模型")
	{
		m_data = calculateDataInfo.m_initiationTimeData;
		ui.queryTitle->setText("材料牌号");
	}
	else if (currentDataaseType == "反应度模型")
	{
		m_data = calculateDataInfo.m_reactivityData;
		ui.queryTitle->setText("材料牌号");
	}
	
	else
	{
		m_data = calculateDataInfo.m_fallData;
		ui.queryTitle->setText("材料牌号");
	}

	int rowcount = m_data.size(); // 获取总行数
	int colcount = m_data.first().size(); // 获取总列数

	m_rowCount = rowcount;
	m_columnCount = colcount;
	m_publicRowCount = rowcount;

	tableWidge->setRowCount(rowcount);
	tableWidge->setColumnCount(colcount);

	for (int row = 0; row < rowcount; ++row) {
		for (int col = 0; col < colcount; ++col) {
			if (currentDataaseType != "用户数据管理")
			{
				QTableWidgetItem* item = new QTableWidgetItem(m_data[row][col]);
				item->setFlags(item->flags() & ~Qt::ItemIsEditable); // 不可编辑
				item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
				if (row == 0)
				{
					item->setBackground(QBrush(QColor(0, 237, 252)));
				}
				else
				{
					item->setBackground(QBrush(QColor(230, 230, 230)));
				}
				tableWidge->setItem(row, col, item);
			}
			else
			{
				QTableWidgetItem* item = new QTableWidgetItem(m_data[row][col]);
				if (row == 0 || row == 1 || col == 0 || col == 1)
				{
					item->setFlags(item->flags() & ~Qt::ItemIsEditable); // 不可编辑
					if (row == 0)
					{
						item->setBackground(QBrush(QColor(0, 237, 252)));
					}
				}
				tableWidge->setItem(row , col , item);
			}
		}
	}
	if (currentDataaseType != "用户数据管理" || currentDataaseType != "标准数据管理")
	{
		// 设置数据文件读取路径
		
		UserInfo info = ins->GetUserInfo();
		m_privateDirPath = info.workdir;
		QDir privateDir(m_privateDirPath);
		if (!privateDir.exists()) {
			QMessageBox::warning(this, "操作失败", "读取用户私有库失败");
			return;
		}
		m_privateDirPath = info.workdir + "/database";
		QDir creatDir(m_privateDirPath);
		if (!creatDir.exists()) {
			bool isCreated = creatDir.mkpath(".");
			if (!isCreated) 
			{
				QMessageBox::warning(this, "操作失败", "文件夹创建失败");
				return;
			}
		}
		QString privateFilePath = "";

		if (currentDataaseType == "壳体材料" || currentDataaseType == "材料数据管理" || currentDataaseType == "金属材料")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/壳体金属材料.xlsx");
		}
		else if (currentDataaseType == "非金属材料")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/壳体非金属材料.xlsx");
		}
		else if (currentDataaseType == "含能材料")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/推进剂材料.xlsx");
		}
		else if (currentDataaseType == "外防热材料")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/外防热材料.xlsx");
		}
		else if (currentDataaseType == "绝热层材料")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/绝热层材料.xlsx");
		}
		else if (currentDataaseType == "喷管材料")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/喷管材料.xlsx");
		}
		else if (currentDataaseType == "1.跌落模型" || currentDataaseType == "计算模型数据管理")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-跌落试验-0.xlsx");
		}
		else if (currentDataaseType == "0°")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-跌落试验-0.xlsx");
		}
		else if (currentDataaseType == "45°")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-跌落试验-45.xlsx");
		}
		else if (currentDataaseType == "90°")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-跌落试验-90.xlsx");
		}
		else if (currentDataaseType == "2.快速烤燃模型")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-快速烤燃试验.xlsx");
		}
		else if (currentDataaseType == "3.慢速烤燃模型")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-慢速烤燃试验.xlsx");
		}
		else if (currentDataaseType == "4.枪击模型")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-枪击试验.xlsx");
		}
		else if (currentDataaseType == "5.射流冲击模型")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-射流冲击试验.xlsx");
		}
		else if (currentDataaseType == "6.破片撞击模型")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-破片撞击试验.xlsx");
		}
		else if (currentDataaseType == "7.爆炸冲击波模型")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-爆炸冲击波试验.xlsx");
		}
		else if (currentDataaseType == "8.殉爆模型")
		{
			privateFilePath = dir.absoluteFilePath(m_privateDirPath + "/计算模型-殉爆试验.xlsx");
		}

		QFile file(privateFilePath);

		if (!privateFilePath.isEmpty() && file.exists()) {
			QXlsx::Document xlsx(privateFilePath);
			int rowcount = xlsx.dimension().lastRow(); // 获取总行数
			int colcount = xlsx.dimension().lastColumn(); // 获取总列数

			tableWidge->setRowCount(m_rowCount + rowcount - 1);

			int xlsxrow = m_rowCount;
			for (int row = 2; row <= rowcount; ++row) {
				for (int col = 1; col <= colcount; ++col) {
					if (col == 1)
					{
						QTableWidgetItem* item = new QTableWidgetItem(QString::number(xlsxrow));
						tableWidge->setItem(xlsxrow, col - 1, item);
					}
					else
					{
						QTableWidgetItem* item = new QTableWidgetItem(xlsx.read(row, col).toString());
						tableWidge->setItem(xlsxrow, col - 1, item);
					}
					
				}
				xlsxrow++;
			}
		}
	}
	int colCount = tableWidge->columnCount();
	for (int i = 0; i < colCount; ++i) {
		tableWidge->setItemDelegateForColumn(i, nullptr);
	}
	if (currentDataaseType.contains("模型"))
	{
		TableWrapDelegate* wrapDelegate = new TableWrapDelegate(this);
		int lastCol = colCount - 1;
		tableWidge->setItemDelegateForColumn(lastCol, wrapDelegate); // 仅最后一列生效
	}
	setTableCenter(tableWidge);

}


void DatabaseWidget::showTooltip(QTableWidgetItem* item)
{
	//int columnWidth = this->ui.tableWidget->columnWidth(2);
	if (QToolTip::isVisible())
	{
		QToolTip::hideText();
	}
	if (item == NULL) {
		return;
	}
	QFontMetrics fontMetrics(item->font());
	int fontSize = fontMetrics.width(item->text());
	if (fontSize > (this->ui.tableWidget->columnWidth(this->ui.tableWidget->column(item))))
	{
		QToolTip::showText(QCursor::pos(), item->text());
	}
}

void DatabaseWidget::importData()
{
	QString filePath = QFileDialog::getOpenFileName(
		this, "选择XLSX文件", "", "XLSX文件 (*.xlsx)"
	);

	if (filePath.isEmpty()) return;

	try {
		// 打开XLSX文件
		QXlsx::Document xlsx(filePath);
		QXlsx::Worksheet* sheet = xlsx.currentWorksheet();

		if (!sheet) {
			QMessageBox::warning(this, "错误", "无法打开工作表");
			return;
		}


		// 获取最大行数和列数
		int maxRow = sheet->dimension().rowCount();
		int maxCol = sheet->dimension().columnCount();

		if (maxRow == 0 || maxCol == 0) {
			QMessageBox::information(this, "提示", "文件内容为空");
			return;
		}
		QTableWidget* tableWidget = getTableWid();
		// 设置表格行列数
		tableWidget->setRowCount(maxRow + m_rowCount - 1);

		// 读取数据填充表格
		for (int row = 2; row <= maxRow; row++) {  // XLSX行号从1开始
			for (int col = 1; col <= m_columnCount; col++) {  // XLSX列号从1开始
				std::shared_ptr<QXlsx::Cell> cell = sheet->cellAt(row, col);
				if (cell) {
					if (col == 1)
					{
						QTableWidgetItem* item = new QTableWidgetItem(QString::number(m_rowCount));
						item->setTextAlignment(Qt::AlignCenter);
						tableWidget->setItem(m_rowCount, col - 1, item);
					}
					else
					{
						QTableWidgetItem* item = new QTableWidgetItem(cell->value().toString());
						tableWidget->setItem(m_rowCount, col - 1, item);
					}

				}
			}
			m_rowCount = m_rowCount + 1;
		}

		QMessageBox::information(this, "成功", "导入成功");
	}
	catch (...) {
		QMessageBox::critical(this, "错误", "导入失败，请检查文件格式");
	}
}

void DatabaseWidget::exportData()
{
	QString filePath = QFileDialog::getSaveFileName(
		this, "保存XLSX文件", "data.xlsx", "XLSX文件 (*.xlsx)"
	);

	if (filePath.isEmpty()) return;

	// 确保文件扩展名正确
	if (!filePath.endsWith(".xlsx", Qt::CaseInsensitive)) {
		filePath += ".xlsx";
	}

	try {
		QXlsx::Document xlsx;
		QXlsx::Worksheet* sheet = xlsx.currentWorksheet();

		QTableWidget* tableWidget = getTableWid();
		int rowCount = tableWidget->rowCount();
		int colCount = tableWidget->columnCount();

		// 写入表头
		for (int col = 0; col < colCount; col++) {
			QTableWidgetItem* item = tableWidget->item(0, col);
			if (item) {
				sheet->write(1, col + 1, item->text());
			}
		}
		// 写入表格数据
		auto ins = ModelDataManager::GetInstance();
		UserInfo info = ins->GetUserInfo();
		int realRow = 0;
		int tempPublicRowCount = m_publicRowCount;
		/*if (info.username == "admin")
		{
			tempPublicRowCount = 1;
		}*/
		
		for (int row = 0; row < rowCount; row++) {
			if (row == 0 || row >= tempPublicRowCount)
			{
				for (int col = 0; col < colCount; col++) {
					if (col == 0 && row > 0)
					{
						sheet->write(realRow + 1, col + 1, realRow);
					}
					else
					{
						QTableWidgetItem* item = tableWidget->item(row, col);
						if (item) {
							sheet->write(realRow + 1, col + 1, item->text());
						}
					}

				}
				realRow = realRow + 1;
			}

		}


		// 保存文件
		if (xlsx.saveAs(filePath)) {
			QMessageBox::information(this, "成功", "导出成功：" + filePath);
		}
		else {
			QMessageBox::warning(this, "失败", "导出失败");
		}
	}
	catch (...) {
		QMessageBox::critical(this, "错误", "导出失败");
	}
}


// 控件根据窗口大小自动调整控件大小 @{
void DatabaseWidget::resizeEvent(QResizeEvent* event)
{
	double scaleX = event->size().width() * 1.0 / windowOriginalSize.width();
	double scaleY = event->size().height() * 1.0 / windowOriginalSize.height();
	for (auto iter = allLayoutMap.begin(); iter != allLayoutMap.end(); ++iter) {
		QLayout* layout = iter.key();
		QRect originalGeometry = iter.value();
		QRect newGeometry(
			originalGeometry.x() * scaleX,
			originalGeometry.y() * scaleY,
			originalGeometry.width() * scaleX,
			originalGeometry.height() * scaleY
		);
		layout->setGeometry(newGeometry);
	}

	for (auto iter = allWidgetMap.begin(); iter != allWidgetMap.end(); ++iter) {
		QWidget* widget = iter.key();
		QRect originalGeometry = iter.value();
		QRect newGeometry(
			originalGeometry.x() * scaleX,
			originalGeometry.y() * scaleY,
			originalGeometry.width() * scaleX,
			originalGeometry.height() * scaleY
		);
		widget->setGeometry(newGeometry);

		QPushButton* btn = dynamic_cast<QPushButton*>(widget);
		// 调整按钮字体大小
		if (btn != NULL) {
			QFont font = btn->font();
			// 根据按钮的宽度/高度调整字体大小，可以根据默认控件的高度和字体的大小比率进行适当调整
			font.setPointSize(btn->height() / 3);
			btn->setFont(font);
		}
		// QLabel* label = dynamic_cast<QLabel*>(widget);
		// 调整标签字体大小
		// if (label != NULL) {
		//     QFont font = label->font();
		//     // 根据按钮的宽度/高度调整字体大小，可以根据默认控件的高度和字体的大小比率进行适当调整
		//     font.setPointSize(label->height() / 2);
		//     label->setFont(font);
		// }
	}
}

void DatabaseWidget::findAllLayoutAndWidget(QObject* object) {
	QLayout* layout = qobject_cast<QLayout*>(object);
	QWidget* widget = qobject_cast<QWidget*>(object);
	if (layout) {
		if (layout->objectName() != "" && !allLayoutMap.contains(layout)) {
			allLayoutMap.insert(layout, layout->geometry());
		}
		for (int i = 0; i < layout->count(); ++i) {
			findAllLayoutAndWidget(layout->itemAt(i)->widget());
		}
	}
	else if (widget) {
		if (widget != this && widget->objectName() != "" && !allWidgetMap.contains(widget)) {
			allWidgetMap.insert(widget, widget->geometry());
		}
		for (int i = 0; i < widget->children().size(); ++i) {
			findAllLayoutAndWidget(widget->children().at(i));
		}
	}
}
// 控件根据窗口大小自动调整控件大小 @}

