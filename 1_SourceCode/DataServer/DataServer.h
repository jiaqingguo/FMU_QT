#ifndef DATASERVER_H
#define DATASERVER_H

#include <QWidget>
#include <QJsonParseError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUdpSocket>
#include <QJsonArray>
#include "ReadFile.h"
#include "DisplayData.h"
#include "StructData.h"


namespace Ui {
class DataServer;
}

class DataServer : public QWidget
{
    Q_OBJECT

public:
    explicit DataServer(QWidget *parent = nullptr);
    ~DataServer();

	UDPlinkxd m_sender;
	int m_iAlgorithmNum = 0;
	QByteArray m_data;
	// 记录算法Tab
	QHash<QString, DisplayData*> m_tabs;
	//解析json数据
	void handleFmuSelected(const QJsonObject &obj);
	void handleFmuCalculate(const QJsonObject &obj);

	Algorithm parseFmuCalculate(const QJsonObject &obj);
private:
    Ui::DataServer *ui;
	QUdpSocket *m_udpSocket = nullptr;
	GetConfigData mFileData;

	QMap<QString, QStringList> m_fmuInputPorts;
	QMap<QString, QStringList> m_fmuOutputPorts;

	void init_udp();
	void receive_data();

signals:
	void sigDataArrived(const Algorithm &algo);
};

#endif // DATASERVER_H
