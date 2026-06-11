#ifndef _PolyLine_H_
#define _PolyLine_H_

#include<iostream>
#include<fstream>
#include<vector>
#include<list>
#include <queue>
#include<math.h>
using namespace std;

#include"Point.h"
using namespace MeshLib;

namespace Geometry
{

	class CPolyLine
	{
	public:
		CPolyLine() {};
		~CPolyLine() {};
		CPolyLine sample(vector<double> sample_paras);/* 要求折线参数域递增，采样参数递增 */
		CPolyLine sampleIsometric(int _sample_point_num);
		void savePolyLine(char* filename);
		void setEuclideanPara();
	public:
		vector<double> paras;
		vector<CPoint> points;
	};
	
	void CPolyLine::setEuclideanPara()
	{
		paras.clear();
		double length = 0;
		paras.push_back(length);
		for (int i = 1; i < points.size(); i++)
		{
			length += (points[i] - points[i - 1]).norm();
			paras.push_back(length);
		}
	}

	CPolyLine CPolyLine::sample(vector<double> sample_paras)
	{
		CPolyLine PL;
		double para = 0;
		int index = 0;
		for (int i = 0; i < sample_paras.size(); i++)
		{
			para = sample_paras[i];
			if (index >= points.size() - 1)
				break;
			for (int j = index; j < points.size() - 1; j++)
			{
				double a = paras[j];
				double b = paras[j + 1];
				if (!(a <= para && b >= para)) continue;
				CPoint pa = points[j];
				CPoint pb = points[j + 1];
				CPoint p = (pa * (b - para) + pb * (para - a)) / (b - a);
				PL.points.push_back(p);
				PL.paras.push_back(para);
				index = j;
				break;
			}
		}
		return PL;
	}

	CPolyLine CPolyLine::sampleIsometric(int _sample_point_num)
	{
		double minU = paras[0];
		double maxU = paras[paras.size() - 1];
		double gap = (maxU - minU) / (_sample_point_num-1);
		vector<double> samplePares;
		samplePares.push_back(minU);
		for (int i = 1; i < _sample_point_num - 1; i++)
		{
			samplePares.push_back(i * gap);
		}
		samplePares.push_back(maxU);
		return sample(samplePares);
	}
	
	void CPolyLine::savePolyLine(char* filename)
	{
		fstream os(filename, fstream::out);
		os << "line:" << endl;
		for (int i = 0; i < points.size(); i++)
		{
			CPoint p = points[i];
			os << p[0] << " " << p[1] << " " << p[2] << endl;
		}
		os.close();
	}

};
#endif