#ifndef  _MESHLIB_NVERTEX_H_
#define  _MESHLIB_NVERTEX_H_

#include<vector>
#include"../Mesh/Vertex.h"
#include"NHalfEdge.h"
using namespace MeshLib;

namespace MeshLib{

	class CNHalfEdge;
	class CNEdge;
	class CNVertex : public CVertex
	{
	public:
		CNVertex() {};
		~CNVertex() {};

		bool isolated()
		{
			return m_inHalfEdges.size() == 0;
		}
		bool manifold()
		{
			/* insert the code */
		}
		std::vector<CNHalfEdge*> inHalfEdges() { return m_inHalfEdges; };

	protected:
		std::vector<CNHalfEdge*> m_inHalfEdges;
	}; 

}

#endif