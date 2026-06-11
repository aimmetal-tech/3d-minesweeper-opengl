#ifndef _Cuboid_H_
#define _Cuboid_H_

using namespace std;

#include"Point.h"
#include"RigidTrans.h"

class CCuboid
{
public:
	CCuboid(CPoint _Origin,CPoint _X, CPoint _Y, CPoint _Z) {
		Origin = _Origin;
		X = _X; Y = _Y; Z = _Z; lx = X.norm(); ly = Y.norm(); lz = Z.norm();
		xn = X / lx; yn = Y / ly; zn = Z / lz;
		pRT = new CRigidTrans;
		pRT->setRigidTrans(1, xn, yn, zn, Origin + X / 2 + Y / 2 + Z / 2);
	};
	~CCuboid() {};
	bool inIt(CPoint _p, double _thresh=1e-8);
public:
	CPoint Origin;
	CPoint X, Y, Z;
	CPoint xn, yn, zn;
	double lx, ly, lz;
	CRigidTrans* pRT;
private:
	bool inInterval(double a, double b, double x,double thresh) {
		if (x > a - thresh && x < b + thresh) return true;
		else return false;
	}
};

bool CCuboid::inIt(CPoint _p, double _thresh) {
	CPoint p = _p - Origin;
	double x = p * xn;
	double y = p * yn;
	double z = p * zn;
	if (inInterval(0, lx, x, _thresh) &&
		inInterval(0, ly, y, _thresh) &&
		inInterval(0, lz, z, _thresh)) return true;
	else return false;
}
	

#endif