#ifndef _RigidTrans_H_
#define _RigidTrans_H_

#include"Point.h"
#include"../../3rdparty/Eigen/Core"
#include"../../3rdparty/Eigen/Eigen"
using namespace Eigen;

class CRigidTrans
{
public:
    CRigidTrans()
    {
        m_translation = CPoint(0, 0, 0);
        m_rX = CPoint(1, 0, 0);
        m_rY = CPoint(0, 1, 0);
        m_rZ = CPoint(0, 0, 1);
        m_rotation << 1, 0, 0, 0, 1, 0, 0, 0, 1;
        m_scale = 1;
        m_translated = false;
    }
    ~CRigidTrans() {};
public:
    CPoint translate(CPoint _p);
    CPoint inverse_translate(CPoint _p);
public:
    void setRigidTrans(double _scale, CPoint _rX, CPoint _rY, CPoint _rZ, CPoint _trans)
    {
       /* cout << "scale: " << _scale << endl;
        cout << "X: " << _rX[0] << " " << _rX[1] << " " << _rX[2] << endl;
        cout << "Y: " << _rY[0] << " " << _rY[1] << " " << _rY[2] << endl;
        cout << "Z: " << _rZ[0] << " " << _rZ[1] << " " << _rZ[2] << endl;
        cout << "trans: " << _trans[0] << " " << _trans[1] << " " << _trans[2] << endl;*/
        m_scale = _scale;
        m_rX = _rX;
        m_rY = _rY;
        m_rZ = _rZ;
        m_translation = _trans;
        updateEigen();
    }
public:
    Matrix3d & rotation() { return m_rotation;};
    CPoint & rX() { return m_rX; };
    CPoint & rY() { return m_rY; };
    CPoint & rZ() { return m_rZ; };
    CPoint & translation() { return m_translation; };
    bool & translated() { return m_translated; };
    double & scale() { return m_scale; };
protected:
    Matrix3d m_rotation;
    CPoint m_rX;
    CPoint m_rY;
    CPoint m_rZ;
    CPoint m_translation;
    bool m_translated;
    double m_scale;
private:
    void updateEigen() 
    {
        m_rotation << m_rX[0], m_rX[1], m_rX[2],
            m_rY[0], m_rY[1], m_rY[2],
            m_rZ[0], m_rZ[1], m_rZ[2];
    };
};

CPoint CRigidTrans::translate(CPoint _p)
{
    CPoint p = _p - m_translation;

    Vector3d point(p[0], p[1], p[2]);
    point = m_rotation * point;

    p[0] = point(0)/m_scale;
    p[1] = point(1)/m_scale;
    p[2] = point(2)/m_scale;
   
    return p;
}

CPoint CRigidTrans::inverse_translate(CPoint _p)
{
    CPoint p;
    Vector3d point(_p[0]*m_scale, _p[1]*m_scale, _p[2]*m_scale);
    point = m_rotation.inverse() * point;
    p[0] = point[0] + m_translation[0];
    p[1] = point[1] + m_translation[1];
    p[2] = point[2] + m_translation[2];
    return p;
}


#endif

