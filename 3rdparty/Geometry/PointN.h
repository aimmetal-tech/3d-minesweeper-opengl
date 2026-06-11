#ifndef _POINTN_H_
#define _POINTN_H_

#include <math.h>
#include <string>
#include <sstream>


	class CPointN {

	public:
		CPointN(vector<double> _v) { v = _v; };
	
		CPointN(int _n) { for (int i = 0; i < _n; i++) v.push_back(0); };
	
		CPointN() {};

		~CPointN() { v.clear(); };	

		double norm() 
		{
			double a = 0;
			for (int i = 0; i < v.size(); i++)
				a += v[i] * v[i];
			return sqrt(a);
		}		

		double& operator[](int i) { return v[i]; };

		double   operator*(CPointN& p)
		{
			double d = 0;
			for (int i = 0; i < v.size(); i++)
				d += (v[i]) * (p.v[i]);
			return d;
		};

		CPointN   operator+(CPointN& p)
		{
			CPointN r;
			for (int i = 0; i < v.size(); i++)
				r.v.push_back(v[i] + p.v[i]);
			return r;
		};

		CPointN   operator-(CPointN& p)
		{
			CPointN r;
			for (int i = 0; i < v.size(); i++)
				r.v.push_back(v[i]-(p.v)[i]);
			return r;
		};

		CPointN   operator*(const double s) const
		{
			CPointN r;
			for (int i = 0; i < v.size(); i++)
				r.v.push_back(v[i] * s);
			return r;
		};

		CPointN   operator/(const double s) const
		{
			CPointN r;
			for (int i = 0; i < v.size(); i++)
				r.v.push_back(v[i] / s);
			return r;
		};

		CPointN inv()
		{
			CPointN r;
			for (int i = v.size() - 1; i >= 0; i--)
				r.v.push_back(v[i]);
			return r;
		}
		
	public:
		vector<double> v;
	};


#endif 