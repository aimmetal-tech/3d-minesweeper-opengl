#ifndef _MESHLIB_NHALFEDGE_H_
#define _MESHLIB_NHALFEDGE_H_

#include"NVertex.h"
#include"NEdge.h"
#include"NFace.h"
#include"../Mesh/HalfEdge.h"
using namespace MeshLib;

namespace MeshLib{

	class CNVertex;
	class CNEdge;
	class CNFace;

	class CNHalfEdge : public CHalfEdge
	{
	public:
		CNHalfEdge() {
			m_rot_next = NULL; m_rot_prev = NULL;
		};
		~CNHalfEdge(){};
		CNHalfEdge *  &  rot_next() { return m_rot_next;};
		CNHalfEdge *  &  rot_prev() { return m_rot_prev;};
	protected:
		CNHalfEdge	*	  m_rot_next;
		CNHalfEdge	*     m_rot_prev;
	};

}

#endif