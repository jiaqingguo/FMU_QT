#include "DisplayData.h"
#include "ui_DisplayData.h"

DisplayData::DisplayData(const QString &algorithmName, QWidget *parent) 
	:QWidget(parent),
	ui(new Ui::DisplayData),
	m_algorithmName(algorithmName)
{
	ui->setupUi(this);
	setAttribute(Qt::WA_DeleteOnClose);

	ui->labelAlgorithmName->hide();
	ui->lineEditAlgorithmName->hide();

	connect(ui->btnSave, &QPushButton::clicked, this, &DisplayData::slot_save_excel);
}

DisplayData::~DisplayData()
{
	delete ui;
}

void DisplayData::slot_save_excel()
{
	m_algorithmName.replace(QRegularExpression("\\.fmu$"), "_fmu");
	QString filePath = QFileDialog::getSaveFileName(
		this,
		tr("文件保存"),
		QCoreApplication::applicationDirPath() + "/" + m_algorithmName + ".csv",
		tr("CSV 文件 (*.csv);;所有文件 (*.*)")
	);
	if (filePath.isEmpty())
	{
		return;
	}
	
	QFile file(filePath);
	if (file.open(QIODevice::WriteOnly | QIODevice::Text))
	{
		QTextStream stream(&file);
		stream.setGenerateByteOrderMark(true);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
		stream.setCodec("UTF-8");
#endif
		save_file(stream);
	}
	QMessageBox::information(this, tr("提示"), tr("保存成功"));
}

void DisplayData::save_file(QTextStream &stream)
{
	int inputCols = ui->tableWidgetInput->columnCount();
	int inputRows = ui->tableWidgetInput->rowCount();
	for (int row = 0; row < inputRows; row++)
	{
		QString rowHeader =
			ui->tableWidgetInput->verticalHeaderItem(row)
			? ui->tableWidgetInput->verticalHeaderItem(row)->text().trimmed()
			: QString::number(row + 1);
		stream << rowHeader;
		for (int col = 0; col < inputCols; col++)
		{
			stream << ",";
			QTableWidgetItem *item = ui->tableWidgetInput->item(row, col);
			if (item)
			{
				stream << item->text();
			}
		}
		stream << "\n";
	}

	stream << "\n\n";
	int outputCols = ui->tableWidgetOutput->columnCount();
	int outputRows = ui->tableWidgetOutput->rowCount();
	for (int row = 0; row < outputRows; row++)
	{
		QString rowHeader =
			ui->tableWidgetInput->verticalHeaderItem(row)
			? ui->tableWidgetInput->verticalHeaderItem(row)->text().trimmed()
			: QString::number(row + 1);
		stream << rowHeader;
		for (int col = 0; col < outputCols; col++)
		{
			stream << ",";
			QTableWidgetItem *item = ui->tableWidgetOutput->item(row, col);
			if (item)
			{
				stream << item->text();
			}
		}
		stream << "\n";
	}
}

void DisplayData::init_table(QTableWidget * table, const QString & title, const QStringList &ports)
{
	table->setRowCount(1);
	table->setColumnCount(ports.size() + 1);

	table->setItem(0, 0, new QTableWidgetItem(title));

	for (int i = 0; i < ports.size(); ++i)
	{
		table->setItem(0, i + 1, new QTableWidgetItem(ports[i]));
	}

	table->horizontalHeader()->setStretchLastSection(true);
	table->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void DisplayData::updateTable(QTableWidget * table, const QVector<Param>& params)
{
	int paramCount = params.size();

	if (table->columnCount() != paramCount + 1)
	{
		table->setColumnCount(paramCount + 1);

		QStringList headers;
		headers << "";
		for (const Param &p : params)
			headers << p.name;

		table->setHorizontalHeaderLabels(headers);
	}

	for (int col = 0; col < paramCount; ++col)
	{
		table->setItem(0, col + 1,new QTableWidgetItem(params[col].name));
	}

	int newRow = table->rowCount();
	table->insertRow(newRow);

	table->setItem(newRow, 0,new QTableWidgetItem(tr("数值")));
	for (int col = 0; col < paramCount; ++col)
	{
		QTableWidgetItem *item = new QTableWidgetItem(QString::number(params[col].value));
		qDebug() << params[col].name << params[col].fault;
		if (params[col].fault)
		{
			item->setForeground(QBrush(Qt::white));
			item->setBackground(QBrush(Qt::red));
		}

		table->setItem(newRow, col + 1, item);
	}

	table->scrollToBottom();
}

void DisplayData::initTableHeaders(const QStringList & inputPorts, const QStringList & outputPorts)
{
	init_table(ui->tableWidgetInput, tr("输入参数"), inputPorts);
	init_table(ui->tableWidgetOutput, tr("输出参数"), outputPorts);
}

void DisplayData::slot_onNewData(const Algorithm &algo)
{
	if (algo.name != m_algorithmName)
	{
		return;
	}

	updateTable(ui->tableWidgetInput, algo.inputs);
	updateTable(ui->tableWidgetOutput, algo.outputs);
}
