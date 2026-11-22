#pragma once
#include <QString>
#include <QVector>
struct Param
{
	QString name; // 参数名
	double value; // 参数值
	bool fault = false;   // 是否为0
};

struct Algorithm
{
	QString name;          // 算法名称
	QVector<Param> inputs; // 输入参数
	QVector<Param> outputs;// 输出参数
};