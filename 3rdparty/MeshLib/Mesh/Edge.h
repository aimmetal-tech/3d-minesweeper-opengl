/*!
*      \file Edge.h
*      \brief Base class of edge
*	   \author David Gu
*      \date 10/07/2010
*
*/
#ifndef _MESHLIB_EDGE_H_
#define _MESHLIB_EDGE_H_
#include <assert.h>
#include <stdlib.h>
#include <math.h>
#include <string>
#include<vector>
namespace MeshLib{
class CHalfEdge;
class CVertex;
class CEdge
{
public:
	CEdge() {
		m_halfedge[0] = NULL; m_halfedge[1] = NULL; pVoid = NULL; m_sharp = false;
		m_mask = true; m_mark = false;
	};
	~CEdge(){};	
	CHalfEdge * & halfedge( int id ) { assert( 0<=id && id < 2 ); return m_halfedge[id];};
	bool boundary() { return (m_halfedge[0] == NULL && m_halfedge[1] != NULL ) || (m_halfedge[0] != NULL && m_halfedge[1] == NULL ); };
	bool bifurcation() 
	{
		if (m_halfedges.size() > 2)
			return true;
		else
			return false;
	}
	CHalfEdge * & other( CHalfEdge * he ) { return (he != m_halfedge[0] )?m_halfedge[0]:m_halfedge[1]; };
   	std::string & string() { return m_string; };
	void _from_string() {};
	void _to_string() {};
	void* pVoid;
	bool& sharp() { return m_sharp; };
	bool& mask() { return m_mask; };
	bool& mark() { return m_mark; };
	int& id() { return m_id; };
	std::vector<CHalfEdge*>& hes() { return m_halfedges; };
protected:
	CHalfEdge      * m_halfedge[2];
	std::vector<CHalfEdge*>     m_halfedges;
    std::string      m_string;
	int m_id;
	bool m_sharp;
	bool m_mask;
	bool m_mark;
};





}//name space MeshLib

#endif //_MESHLIB_EDGE_H_ defined