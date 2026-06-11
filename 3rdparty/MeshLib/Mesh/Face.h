#ifndef _MESHLIB_FACE_H_
#define _MESHLIB_FACE_H_

#include <assert.h>
#include <string>
#include <vector>
#include "../../Geometry/Point.h"

namespace MeshLib{

	class CHalfEdge;

	class CFace
	{
	public:
		CFace() {
			m_halfedge = NULL; pVoid = NULL; m_sharp = false;
			m_mask = true; m_areaID = 0;
		};
		~CFace(){};
		CHalfEdge    *		& halfedge() { return m_halfedge; };
		std::vector<CHalfEdge*>& hes() { return m_halfedges; };
		int		            & id()          { return m_id;      };
		const int             id() const { return m_id;      };
		std::string			& string()     { return m_string; };
		void                  _to_string()   {};
		void                  _from_string() {};
		void* pVoid;
		int& areaID() { return m_areaID; };
		bool& sharp() { return m_sharp; };
		CPoint& normal() { return m_normal; };
		bool& mask() { return m_mask; };
	protected:
		int			       m_id;
		CHalfEdge        * m_halfedge;
		std::string        m_string;
		std::vector<CHalfEdge*> m_halfedges;
	protected:
		bool m_sharp;
		bool m_mask;
		int m_areaID;
		CPoint m_normal;
	};


}

#endif