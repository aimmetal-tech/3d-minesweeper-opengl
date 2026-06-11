#ifndef _MESHLIB_NEDGE_H_
#define _MESHLIB_NEDGE_H_

#include"../Mesh/Edge.h"
#include"NHalfEdge.h"
using namepace MeshLib;

namespace MeshLib{
	class CNHalfEdge;
	class CNVertex;
	class CNEdge : public CEdge
	{
	public:
		CNEdge() {};
		~CNEdge(){};
		bool bifurcation() 
		{
			return m_halfedges.size() > 2;
		}
		bool nboundary()
		{
			return m_halfedges.size() <= 1;
		}
		std::vector<CHalfEdge*>& halfedges() { return m_halfedges; };
		virtual void setHalfEdgeRotLink();

	protected:
		std::vector<CHalfEdge*>  m_halfedges;
	};

	void CNEdge::setHalfEdgeRotLink()
	{
		int num = m_halfedges.size();
		for (int i = 0; i < num; i++)
		{
			m_halfedgs[i]->rot_next() = m_halfedges[(i + 1) % num];
			m_halfedges[(i + 1) % num] ->rot_prev() = m_halfedgs[i];
		}
	}
}

#endif