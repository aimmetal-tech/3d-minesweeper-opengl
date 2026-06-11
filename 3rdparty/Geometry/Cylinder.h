#ifndef _Cylinder_H_
#define _Cylinder_H_

using namespace std;

#include"Point.h"
#include"RigidTrans.h"
#include"quat.h"

class CCylinder
{
public:
	CCylinder(CPoint _BCenter,CPoint _TCenter,double _BRadius,double _TRadius,CPoint _rX=CPoint(0,0,0)) {
		BCenter = _BCenter; TCenter = _TCenter; bc2tcn = TCenter - BCenter;Height = bc2tcn.norm(); 
		BRadius = _BRadius; TRadius = _TRadius; bc2tcn /= Height;
		CPoint rX, rY, rZ;
		if (_rX.norm() == 0) {
			rZ = bc2tcn;rX = CPoint(1, 0, 0);
			if (fabs(fabs(rX * rZ) - 1) < 1e-4) rX = CPoint(0, 1, 0);
			rY = rZ ^ rX;
		}
		else {
			rX = _rX / _rX.norm(); rZ = bc2tcn; rY = rZ ^ rX;
		}
		pRT = new CRigidTrans;
		pRT->setRigidTrans(1, rX, rY, rZ, (BCenter + TCenter) / 2);
	};
	~CCylinder() {};
	bool inIt(CPoint _p, double thresh = 1e-8);
public:
	CPoint BCenter;/* 底面圆心 */
	CPoint TCenter;/* 顶面圆心 */
	double BRadius;/* 底面半径 */
	double TRadius;/* 顶面半径 */
	double Height;/* 圆柱面高度 */
	CPoint bc2tcn;
	CRigidTrans* pRT;
private:
	bool inInterval(double a, double b, double x, double thresh) {
		if (x > a - thresh && x < b + thresh) return true;
		else return false;
	}
};

bool CCylinder::inIt(CPoint _p, double thresh) {
	CPoint p = _p - BCenter;
	double z = p * bc2tcn;
	double R = (BRadius * (Height - z) + TRadius * z) / Height;
	double r = (p - bc2tcn * z).norm();
	if (inInterval(0, Height, z,thresh) &&
		inInterval(0, R, r,thresh)) return true;
	else return false;
}
	

#endif