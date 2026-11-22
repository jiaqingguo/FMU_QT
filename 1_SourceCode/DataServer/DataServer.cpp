#include "DataServer.h"
#include "ui_DataServer.h"

DataServer::DataServer(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DataServer)
{
    ui->setupUi(this);
	setWindowTitle(QStringLiteral("数据服务器"));
	ui->tabWidget->clear();

	init_udp();
}

DataServer::~DataServer()
{
    delete ui;
}


void DataServer::handleFmuSelected(const QJsonObject & obj)
{
	QString fileName = obj.value("fileName").toString();

	QStringList inputs;
	QJsonArray inArr = obj.value("inputPorts").toArray();
	for (const QJsonValue &v : inArr)
	{
		inputs << v.toString();
	}
		
	QStringList outputs;
	QJsonArray outArr = obj.value("outputPorts").toArray();
	for (const QJsonValue &v : outArr)
	{
		outputs << v.toString();
	}

	m_fmuInputPorts[fileName] = inputs;
	m_fmuOutputPorts[fileName] = outputs;

	if (!m_tabs.contains(fileName))
	{
		DisplayData *widget = new DisplayData(fileName, this);
		ui->tabWidget->addTab(widget, fileName);
		m_tabs[fileName] = widget;
		widget->initTableHeaders(inputs, outputs);
		connect(this, &DataServer::sigDataArrived, widget, &DisplayData::slot_onNewData, Qt::UniqueConnection);
	}
}

void DataServer::handleFmuCalculate(const QJsonObject & obj)
{
	QString fileName = obj.value("fileName").toString();
	if (!m_fmuInputPorts.contains(fileName) || !m_fmuOutputPorts.contains(fileName))
	{
		qWarning() << "ports not ready for" << fileName;
		return;
	}

	if (!m_tabs.contains(fileName)) return;

	Algorithm algo = parseFmuCalculate(obj);

	emit sigDataArrived(algo);
}

Algorithm DataServer::parseFmuCalculate(const QJsonObject & obj)
{
	Algorithm algo;

	QString fileName = obj.value("fileName").toString();
	algo.name = fileName;

	QJsonArray inVals = obj.value("inputValues").toArray();
	QJsonArray outVals = obj.value("outputValues").toArray(); 
	QJsonArray faultFlags = obj.value("faultFlags").toArray();//判断哪一个值为0，标红

	if (!m_fmuInputPorts.contains(fileName) ||!m_fmuOutputPorts.contains(fileName))
	{
		return algo; 
	}

	const QStringList &inPorts = m_fmuInputPorts[fileName];
	for (int i = 0; i < inVals.size() && i < inPorts.size(); ++i)
	{
		Param p;
		p.name = inPorts[i];
		p.value = inVals[i].isString()? inVals[i].toString().toDouble(): inVals[i].toDouble();
		algo.inputs.append(p);
	}

	const QStringList &outPorts = m_fmuOutputPorts[fileName];
	for (int i = 0; i < outVals.size() && i < outPorts.size(); ++i)
	{
		Param p;
		p.name = outPorts[i];
		p.value = outVals[i].isString()? outVals[i].toString().toDouble(): outVals[i].toDouble();

		if (i < faultFlags.size() && faultFlags[i].toInt() == 0)
		{
			p.fault = true;
		}
		algo.outputs.append(p);

	}

	return algo;
}

void DataServer::init_udp()
{
	mFileData.readIniFile();
	if (mFileData.protocol == "UDP")
	{
		m_udpSocket = new QUdpSocket(this);
		if (!m_udpSocket->bind(QHostAddress::Any, mFileData.localPort))
		{
			return;
		}
		connect(m_udpSocket, &QUdpSocket::readyRead,this, &DataServer::receive_data);
	}
}

void DataServer::receive_data()
{
	while (m_udpSocket->hasPendingDatagrams())
	{
		QByteArray data;
		data.resize(m_udpSocket->pendingDatagramSize());

		QHostAddress senderAddr;
		quint16 senderPort;

		m_udpSocket->readDatagram(data.data(), data.size(),&senderAddr, &senderPort);

		QJsonParseError err;
		QJsonDocument doc = QJsonDocument::fromJson(data, &err);
		if (err.error != QJsonParseError::NoError)
		{
			return ;
		}
		if (!doc.isObject())
		{
			continue;
		}
		QJsonObject root = doc.object();
		QString type = root.value("type").toString();

		if (type == "fmu_selected")
		{
			handleFmuSelected(root);
		}
		else if (type == "fmu_calculate")
		{
			handleFmuCalculate(root);
		}
	}
}
