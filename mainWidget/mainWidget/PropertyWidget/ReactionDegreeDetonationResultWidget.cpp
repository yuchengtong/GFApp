#pragma once
#pragma execution_character_set("utf-8")
#include "ReactionDegreeDetonationResultWidget.h"
#include <QTableWidget>
#include <QHeaderView>
#include <QComboBox>

ReactionDegreeDetonationResultWidget::ReactionDegreeDetonationResultWidget(QWidget* parent)
	:BasePropertyWidget(parent)
{
	initWidget();
	m_tableWidget->setStyleSheet(
		"QTableWidget {"
		"	background-color: #ffffff;"
		"   border: 2px solid #999999;"
		"   border-radius: 12px;"
		"}"

		"QPushButton {"
		"   background-color: #f0f0f0;"
		"   border: 1px solid #ccc;"
		"   border-radius: 8px;"
		"   padding: 4px 8px;"
		"   min-width: 60px;"
		"}"
		"QPushButton:hover {"
		"   background-color: #e0e0e0;"
		"}"
		"QPushButton:pressed {"
		"   background-color: #d0d0d0;"
		"}"
	);
}

void ReactionDegreeDetonationResultWidget::initWidget()
{
	QVBoxLayout* vlayout = new QVBoxLayout(this);
	vlayout->setContentsMargins(0, 0, 0, 0);

	m_tableWidget = new QTableWidget(this);

	m_tableWidget->setRowCount(4);
	m_tableWidget->setColumnCount(4);
	// 隐藏表头（如果不需要显示表头文字，可根据需求决定是否隐藏）
	m_tableWidget->horizontalHeader()->setVisible(false);
	m_tableWidget->verticalHeader()->setVisible(false);
	// 设置第一列固定宽度（例如100像素）
	m_tableWidget->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
	m_tableWidget->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
	m_tableWidget->horizontalHeader()->resizeSection(0, 5);
	m_tableWidget->horizontalHeader()->resizeSection(1, 200);
	m_tableWidget->horizontalHeader()->resizeSection(3, 5);
	m_tableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
	m_tableWidget->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
	// 让表格充满布局，自动调整行列大小
	m_tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
	m_tableWidget->setColumnWidth(0, 5);
	// 合并第一行的第一和第二列
	m_tableWidget->setSpan(0, 0, 1, 4);

	vlayout->addWidget(m_tableWidget);
	setLayout(vlayout);

	QStringList labels = { "计算结果	","固体推进剂最大反应度","起爆判别","起爆时间" };
	for (int row = 0; row < labels.size(); ++row) {
		QTableWidgetItem* serialItem = new QTableWidgetItem(QString::number(row));
		if (row == 0) {
			serialItem = new QTableWidgetItem("计算结果");
		}
		serialItem->setFlags(serialItem->flags() & ~Qt::ItemIsEditable); // 不可编辑
		m_tableWidget->setItem(row, 0, serialItem);

		QTableWidgetItem* labelItem = new QTableWidgetItem(labels[row]);
		labelItem->setTextAlignment(Qt::AlignCenter); // 文本居中
		labelItem->setFlags(labelItem->flags() & ~Qt::ItemIsEditable); // 不可编辑
		m_tableWidget->setItem(row, 1, labelItem);

		QTableWidgetItem* valueItem = new QTableWidgetItem("");
		valueItem->setTextAlignment(Qt::AlignCenter); // 文本居中
		valueItem->setFlags(valueItem->flags() & ~Qt::ItemIsEditable); // 不可编辑
		m_tableWidget->setItem(row, 2, valueItem);

		QTableWidgetItem* unitItem = new QTableWidgetItem("");
		unitItem->setTextAlignment(Qt::AlignCenter); // 文本居中
		unitItem->setFlags(unitItem->flags() & ~Qt::ItemIsEditable); // 不可编辑
		m_tableWidget->setItem(row, 3, unitItem);
	}

	QTableWidgetItem* unitItem = new QTableWidgetItem("μs");
	unitItem->setTextAlignment(Qt::AlignCenter); // 文本居中
	unitItem->setFlags(unitItem->flags() & ~Qt::ItemIsEditable); // 不可编辑
	m_tableWidget->setItem(3, 3, unitItem);

	// 设置列宽度
	QTableWidgetItem* colimnItem = m_tableWidget->item(1, 1);
	int itemWidth = QFontMetrics(m_tableWidget->font()).width(colimnItem->text());
	m_tableWidget->setColumnWidth(1, itemWidth + m_tableWidget->verticalHeader()->width());

	// 将第0行0列的单元格文本字体加粗
	QTableWidgetItem* headerItem = m_tableWidget->item(0, 0);
	if (headerItem) {
		QFont font = headerItem->font();
		font.setBold(true);
		headerItem->setFont(font);
	}


	//文本左对齐
	for (int row = 0; row < m_tableWidget->rowCount(); ++row) {
		for (int col = 0; col < m_tableWidget->columnCount(); ++col) {
			QTableWidgetItem* item = m_tableWidget->item(row, col);
			if (item)
			{
				if (col == 0 && row != 0)
				{
					item->setTextAlignment(Qt::AlignCenter);
				}
				else
				{
					item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
				}
			}
		}
	}

	// 遍历第2列（索引为1），将不可编辑单元格背景设置为浅灰色
	for (int row = 0; row < m_tableWidget->rowCount(); ++row) {
		// 遍历行，设置行高
		m_tableWidget->setRowHeight(row, 10);
		QTableWidgetItem* item = m_tableWidget->item(row, 2);
		if (item && !(item->flags() & Qt::ItemIsEditable))
		{
			item->setBackground(QBrush(QColor(230, 230, 230)));
		}
		if (row != 0)
		{
			QTableWidgetItem* unitItem = m_tableWidget->item(row, 3);
			unitItem->setBackground(QBrush(QColor(230, 230, 230)));
		}
	}
}

void ReactionDegreeDetonationResultWidget::updateData(double shellMaxValue, double shellMinValue, double shellAvgValue, double shellStandardValue, double maxValue, double minValue, double avgValue, double standardValue,
	double outheatMaxValue, double outheatMinValue, double outheatAvgValue, double outheatStandardValue, double insulatingheatMaxValue, double insulatingheatMinValue, double insulatingheatAvgValue, double insulatingheatStandardValue, bool detonationFlag, double detonationTime)
{


	QTableWidgetItem* maxValueItem = new QTableWidgetItem(QString::number(maxValue));
	maxValueItem->setTextAlignment(Qt::AlignCenter); // 文本居中
	maxValueItem->setBackground(QBrush(QColor(230, 230, 230)));
	maxValueItem->setFlags(maxValueItem->flags() & ~Qt::ItemIsEditable); // 不可编辑
	m_tableWidget->setItem(1, 2, maxValueItem);

	QString detonation = "";
	QString detonationTimeValue = "";
	if (detonationFlag)
	{
		detonation = "起爆";
		detonationTimeValue = QString::number(detonationTime);
	}
	else
	{
		detonation = "未起爆";
		detonationTimeValue = "";
	}
	QTableWidgetItem* minValueItem = new QTableWidgetItem(detonation);
	minValueItem->setTextAlignment(Qt::AlignCenter); // 文本居中
	minValueItem->setBackground(QBrush(QColor(230, 230, 230)));
	minValueItem->setFlags(minValueItem->flags() & ~Qt::ItemIsEditable); // 不可编辑
	m_tableWidget->setItem(2, 2, minValueItem);

	QTableWidgetItem* avgValueItem = new QTableWidgetItem(detonationTimeValue);
	avgValueItem->setTextAlignment(Qt::AlignCenter); // 文本居中
	avgValueItem->setBackground(QBrush(QColor(230, 230, 230)));
	avgValueItem->setFlags(avgValueItem->flags() & ~Qt::ItemIsEditable); // 不可编辑
	m_tableWidget->setItem(3, 2, avgValueItem);


}
