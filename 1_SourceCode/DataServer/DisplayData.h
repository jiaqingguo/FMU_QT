#ifndef DISPLAYDATA_H
#define DISPLAYDATA_H

#include <QWidget>
#include <QFileInfo>
#include <QDir>
#include <QTextStream>
#include <QTableView>
#include <QTableWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QDebug>
#include "StructData.h"
namespace Ui {
class DisplayData;
}

class DisplayData : public QWidget
{
    Q_OBJECT

public:
	explicit DisplayData(const QString &algorithmName, QWidget *parent = nullptr);
    ~DisplayData();
	int m_iAlgorithmNum = 0;

	void save_file(QTextStream &stream);
	void init_table(QTableWidget *table, const QString &title, const QStringList &ports);
	void updateTable(QTableWidget *table, const QVector<Param> &params);
	void initTableHeaders(const QStringList &inputPorts,const QStringList &outputPorts);
public slots:
	void slot_save_excel();
	void slot_onNewData(const Algorithm &algo);

private:
    Ui::DisplayData *ui;

	QString m_algorithmName;
};

#endif // DISPLAYDATA_H
