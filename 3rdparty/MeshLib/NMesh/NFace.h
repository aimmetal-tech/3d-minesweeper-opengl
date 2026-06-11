#ifndef _MESHLIB_NFACE_H_
#define _MESHLIB_NFACE_H_

#include"../Mesh/Face.h"
#include"NHalfEdge.h"
using namespace MeshLib;

namespace MeshLib{

	class CNHalfEdge;
	class CNFace : public CFace
	{
	public:
		CNFace() {};
		~CNFace(){};		
		int& areaID() { return m_areaID; };
	protected:
		int m_areaID;
	};


}

#endif