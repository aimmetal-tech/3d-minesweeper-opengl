#ifndef _MESHLIB_BASE_NMESH_H_
#define _MESHLIB_BASE_NMESH_H_

#include"../Mesh/BaseMesh.h"
using namespace MeshLib;

namespace MeshLib{
	
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	class CBaseNMesh : public CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>
	{
	public:
		CBaseNMesh(){
			m_manifold = true;
		};
		~CBaseNMesh();
		void read_nm(char* filename);
		void write_nm(char* filename);
	public:
		bool& manifold() { return m_manifold; };
		int& areaNum() { return m_areaNum; };
		bool	IfMeshWithBoundary() { return mIfMeshWithBoundary; }
	public:
		CVertex* NCreateVertex(int id = -1);
		CVertex* NCreateEdge(CVertex* v1,CVertex* v2);
		CFace* NCreateFace(CVertex* v[], int fid = -1);
		int		GetNewVId() { currentVId++; return currentVId; }
		int		GetNewEId() { currentEId++; return currentEId; }
		int		GetNewFId() { currentFId++; return currentFId; }
	protected:
		bool m_manifold;
		int m_areaNum;
		int currentVId = 0;
		int currentEId = 0;
		int currentFId = 0;
		bool	mIfMeshWithBoundary = false;
	};






}

#endif
