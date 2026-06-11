/*!
*      \file HalfEdge.h
*      \brief Base class of HalfEdge
*	   \author David Gu
*      \date 10/07/2010
*
*/

#ifndef _MESHLIB_HALFEDGE_H_
#define _MESHLIB_HALFEDGE_H_

#include  <assert.h>
#include <math.h>
#include <string>
#include "Edge.h"
#include"Vertex.h"

namespace MeshLib{

class CVertex;
class CEdge;
class CFace;

/*!
*	\brief CHalfEdge Base class of all kinds of halfedges.
*/
class CHalfEdge
{
public:
	CHalfEdge() {
		m_face = NULL; m_edge = NULL; m_vertex = NULL; 
		m_prev = NULL; m_next = NULL;
		m_upper = NULL; m_lower = NULL;
		pVoid = NULL; m_sharp = false; m_mask = true;
	};
	~CHalfEdge(){};
	CEdge       *   &  edge()    { return m_edge;   };
	CVertex     *   &  vertex()  { return m_vertex; };
	CVertex     *   &  target()  { return m_vertex; };
	CVertex     *   &  source()  { return m_prev->vertex();};
	CHalfEdge *  &  he_prev() { return m_prev;};
	CHalfEdge *  &  he_next() { return m_next;};
	CHalfEdge *  &  he_upper() { return m_upper;};
	CHalfEdge *  &  he_lower() { return m_lower;};
	CHalfEdge * & he_sym()  { return m_edge->other( this ); };
	CFace     * & face()    { return m_face;};
	CHalfEdge* he_next_sb();
	CHalfEdge *   ccw_rotate_about_target();
	CHalfEdge *   clw_rotate_about_target();
	CHalfEdge *   ccw_rotate_about_source();
	CHalfEdge *   clw_rotate_about_source();
	std::string & string() { return m_string; };
	void _to_string()   {};
	void _from_string() {};
	void* pVoid;
	bool& sharp() { return m_sharp; };
	CPoint2& uv() { return m_uv; };
	bool& mask() { return m_mask; };
protected:
	CEdge       *     m_edge;
	CFace       *     m_face;
	CVertex     *     m_vertex;		//target vertex
	CHalfEdge	*	  m_prev;
	CHalfEdge	*     m_next;
	CHalfEdge	*	  m_upper;
	CHalfEdge	*     m_lower;
	std::string       m_string;
	bool m_sharp;
	CPoint2 m_uv;
	bool m_mask;
};

inline CHalfEdge * CHalfEdge::he_next_sb()
{
	CHalfEdge* he = he_next();
	do {
		if (he->edge()->sharp()) break;
		if (he->he_sym() == NULL) break;
		he = he->he_sym()->he_next();
	} while (he != he_next()->he_prev());
	if (he != he_next()->he_prev()) return he;
	else return NULL;
};

//roate the halfedge about its target vertex CCWly

inline CHalfEdge * CHalfEdge::ccw_rotate_about_target()
{
	CHalfEdge * he_dual = he_sym();
	if( he_dual == NULL ) return NULL;

	return he_dual->he_prev();
};

//roate the halfedge about its target vertex CLWly

inline CHalfEdge * CHalfEdge::clw_rotate_about_target()
{
	CHalfEdge * he = he_next()->he_sym();
	return he;
};

//roate the halfedge about its source vertex CCWly


inline CHalfEdge * CHalfEdge::ccw_rotate_about_source()
{

	CHalfEdge * he = he_prev()->he_sym();
	return he;
};

//roate the halfedge about its source vertex CLWly

inline CHalfEdge * CHalfEdge::clw_rotate_about_source()
{
	CHalfEdge * he = he_sym();
	if( he == NULL ) return NULL;
	return he->he_next();
};

}//namespace MeshLib

#endif //_MESHLIB_HALFEDGE_H_ defined