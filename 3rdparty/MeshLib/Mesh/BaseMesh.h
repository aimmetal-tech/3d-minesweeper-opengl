/*!
*      \file BaseMesh.h
*      \brief Base Mesh Class for all types of Mesh Classes
*
*		This is the fundamental class for meshes
*	   \author David Gu
*      \date 10/07/2010
*
*/

#ifndef _MESHLIB_BASE_MESH_H_
#define _MESHLIB_BASE_MESH_H_

#define MAX_LINE 2048

#include <math.h>
#include <assert.h>
#include <iostream>
#include <fstream>
#include <list>
#include <vector>
#include <map>
using namespace std;

#include "../../Geometry/Point.h"
#include "../../Geometry/Point2.h"
#include "../../Parser/strutil.h"

namespace MeshLib{

	/*!
	* \brief CBaseMesh, base class for all types of mesh classes
	*
	*  This is the fundamental class for meshes. It includes a list of vertices,
	*  a list of edges, a list of faces. All the geometric objects are connected by pointers,
	*  vertex, edge, face are connected by halfedges. The mesh class has file IO functionalities,
	*  supporting .obj, .m and .off file formats. It offers Euler operators, each geometric primative
	*  can access its neighbors freely. 
	*  
	* \tparam CVertex   vertex   class, derived from MeshLib::CVertex   class
	* \tparam CEdge     edge     class, derived from MeshLib::CEdge     class
	* \tparam CFace     face     class, derived from MeshLib::CFace     class
	* \tparam CHalfEdge halfedge class, derived from MeshLib::CHalfEdge class
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	class CBaseMesh
	{
	public:
		typedef CVertex   * tVertex;
		typedef CHalfEdge * tHalfEdge;
		typedef CEdge     * tEdge;
		typedef CFace     * tFace;
		CBaseMesh(){
			m_manifold = true;
		};
		~CBaseMesh();
		void pVoidNULL();
		void copy( CBaseMesh & mesh );
		void read_obj(  const char * filename );
		void write_obj( const char * output);
		bool read_m(  const char * input );
		void read_ply(const char* input);
		void write_m( const char * output);	
		void write_g(const char* output);
		void read_vtk(const char* filename);
		void write_vtk(const char* output);
		void read_off( const char * input );
		void write_off( const char * output);
		void general_read_m(const char* input);
		void general_read_bdf(const char* input);
		bool& manifold() { return m_manifold; };
		int  numVertices();
		int  numEdges();
		int  numFaces();
		bool    isBoundary( tVertex  v );
		bool    isBoundary( tEdge    e );
		bool    isBoundary( tHalfEdge  he );
		tVertex idVertex( int id );
		int     vertexId( tVertex  v );
		tFace   idFace( int id );
		int     faceId( tFace  f );
		tEdge   _vertexEdge( tVertex v0, tVertex v1 );
		tEdge   vertexEdge( tVertex v0, tVertex v1 );
		CEdge*  vertexIDEdge(int id0, int id1);
		tHalfEdge   vertexHalfedge( tVertex v0, tVertex v1 );
		tHalfEdge   corner( tVertex v, tFace f);
		tFace   halfedgeFace( tHalfEdge he );
		tVertex halfedgeVertex( tHalfEdge he );
		tVertex halfedgeTarget( tHalfEdge he );
		tVertex halfedgeSource( tHalfEdge he );
		tHalfEdge   halfedgeNext( tHalfEdge he );
		tHalfEdge   halfedgePrev( tHalfEdge he );
		tHalfEdge   halfedgeSym( tHalfEdge he );
		tEdge       halfedgeEdge( tHalfEdge he );
		tHalfEdge   vertexHalfedge( tVertex v );
		std::list<tEdge> &  vertexEdges( tVertex v );
		tVertex edgeVertex1( tEdge  e );
		tVertex edgeVertex2( tEdge  e );
		tFace edgeFace1( tEdge  e );
		tFace edgeFace2( tEdge  e );
		tHalfEdge edgeHalfedge( tEdge  e, int id);
		tHalfEdge faceHalfedge( tFace f );
		tHalfEdge vertexMostClwOutHalfEdge( tVertex  v );
		tHalfEdge vertexNextCcwOutHalfEdge( tHalfEdge  he );
		tHalfEdge vertexMostCcwOutHalfEdge( tVertex  v );
		tHalfEdge vertexNextClwOutHalfEdge( tHalfEdge  he );
		tHalfEdge vertexMostClwInHalfEdge( tVertex  v );
		tHalfEdge vertexNextCcwInHalfEdge( tHalfEdge  he );
		tHalfEdge vertexMostCcwInHalfEdge( tVertex  v );
		tHalfEdge vertexNextClwInHalfEdge( tHalfEdge  he );
		tHalfEdge faceMostClwHalfEdge( tFace  face );
		tHalfEdge faceMostCcwHalfEdge( tFace  face );
		tHalfEdge faceNextCcwHalfEdge( tHalfEdge  he );
		tHalfEdge faceNextClwHalfEdge( tHalfEdge  he );
		double edgeLength( tEdge e );
		std::list<tEdge>   & edges()		{ return m_edges; };
		std::list<tFace>   & faces()		{ return m_faces; };
		std::list<tVertex> & vertices()	{ return m_verts; };
		std::map<int, tVertex> & map_vertex() { return m_map_vert; };
		std::map<int, tFace>& map_face() { return m_map_face; };
		void arrangeHalfedges();
	protected:
		bool m_manifold;
		std::list<tEdge>                          m_edges;
		std::list<tVertex>                        m_verts;
		std::list<tFace>							m_faces;
		std::map<int, tVertex>                    m_map_vert;
		std::map<int, tFace>						m_map_face;
	public:		
		tVertex   createVertex(   int id = 0 );
		tEdge     createEdge(	tVertex v1, tVertex v2 );
		tFace     createFace(   tVertex  v[], int id );
		tFace     createFace(   std::vector<tVertex> &  v, int id );
		void      deleteFace( tFace  pFace );
		bool      m_with_texture;
		bool      m_with_normal;
		void labelBoundary( void );
		double m_aveEdgeLength;
	};

	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CVertex * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::edgeVertex1( tEdge   e )
	{
		assert( e->halfedge(0 ) != NULL );
		return (CVertex*)e->halfedge(0)->source();
	};
	
	
	
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex, CEdge, CFace, CHalfEdge>::read_ply(const char* input)
	{

		std::ifstream is(input, std::fstream::in);
		if (is.fail())
		{
			fprintf(stderr, "Error in opening file %s\n", input);
			return;
		}


		string _line;
		int flag = 0;
		int v_id = 0;
		int f_id = 0;
		while (getline(is, _line))
		{
			if (flag == 0)
			{
				stringstream ss(_line);
				string token;
				ss >> token;
				if (token == "end_header")
				{
					flag = 1;
				}
			}
			else if (flag == 1)
			{
				istringstream iss(_line);
				vector<std::string> tokens;
				string v_token;

				while (iss >> v_token)
				{
					tokens.push_back(v_token);
				}
				if (tokens.size() == 3)
				{

					CPoint p;
					for (int i = 0; i < 3; i++)
					{
						p[i] = std::stof(tokens[i]);
					}
					tVertex v = createVertex(v_id);
					v->point() = p;
					v->id() = v_id;
					v_id++;

				}
				else
				{
					vector<CVertex*> v;
					for (int i = 0; i < tokens.size() - 1; i++)
					{
						int vid = std::stoi(tokens[i + 1]);
						v.push_back(idVertex(vid));
					}
					tFace f = createFace(v, f_id);
					f_id++;
				}
			}

		}
		//Label boundary edges
		for (std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); ++eiter)
		{
			CEdge* edge = *eiter;
			CHalfEdge* he[2];

			he[0] = edgeHalfedge(edge, 0);
			he[1] = edgeHalfedge(edge, 1);

			assert(he[0] != NULL);


			if (he[1] != NULL)
			{
				assert(he[0]->target() == he[1]->source() && he[0]->source() == he[1]->target());

				if (he[0]->target()->id() < he[0]->source()->id())
				{
					edge->halfedge(0) = he[1];
					edge->halfedge(1) = he[0];
				}

				assert(edgeVertex1(edge)->id() < edgeVertex2(edge)->id());
			}
			else
			{
				he[0]->vertex()->boundary() = true;
				he[0]->he_prev()->vertex()->boundary() = true;
			}
			if (edge->hes().size() > 2)
			{
				he[0]->vertex()->bifurcation() = true;
				he[0]->he_prev()->vertex()->bifurcation() = true;
			}
		}

		std::list<CVertex*> dangling_verts;
		//Label boundary edges
		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			if (v->halfedge() != NULL) continue;
			dangling_verts.push_back(v);
		}

		for (std::list<CVertex*>::iterator viter = dangling_verts.begin(); viter != dangling_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			m_verts.remove(v);
			delete v;
			v = NULL;
		}

		//Arrange the boundary half_edge of boundary vertices, to make its halfedge
		//to be the most ccw in half_edge

		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			if (!v->boundary()) continue;

			CHalfEdge* he = vertexMostCcwInHalfEdge(v);
			while (he->he_sym() != NULL)
			{
				he = vertexNextCcwInHalfEdge(he);
			}
			v->halfedge() = he;
		}

		//read in the traits



		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			v->_from_string();
			v->id() += 1;
		}


		for (std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); ++eiter)
		{
			CEdge* e = *eiter;
			e->_from_string();
		}


		for (std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); ++fiter)
		{
			CFace* f = *fiter;
			f->_from_string();
		}


		for (std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter++)
		{
			CFace* pF = *fiter;

			CHalfEdge* pH = faceMostCcwHalfEdge(pF);
			do {
				pH->_from_string();
				pH = faceNextCcwHalfEdge(pH);
			} while (pH != faceMostCcwHalfEdge(pF));
		}

	};

	
	
	
	/*!
	The second vertex of an edge.
	\param e the input edge.
	\return the first vertex of e.
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CVertex *  CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::edgeVertex2( tEdge   e )
	{
		assert( e->halfedge(0 ) != NULL );
		return (CVertex*)e->halfedge(0)->target();
	};
	/*!
	The first face attaching to an edge.
	\param e the input edge.
	\return the first face attaching to e.
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CFace * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::edgeFace1( tEdge   e )
	{
		assert( e->halfedge(0) != NULL );
		return (CFace*) e->halfedge(0)->face();
	};
	//access he->f
	/*!
	The halfedge attaching to an edge.
	\param e the input edge.
	\param id the index of the halfedge, either 0 or 1
	\return the halfedge[i] attaching to edge e.
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::edgeHalfedge( tEdge   e, int id )
	{
		return (CHalfEdge*)e->halfedge(id);
	};
	//access e->f
	/*!
	The second face attaching to an edge.
	\param e the input edge.
	\return the first face attaching to e.
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CFace * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::edgeFace2( tEdge   e )
	{
		assert( e->halfedge(1) != NULL );
		return (CFace*) e->halfedge(1)->face();
	};
	//access he->f
	/*!
		The face a halfedge attaching to. 
		\param he the input halfedge
		\return the face he attaches
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CFace * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::halfedgeFace( tHalfEdge   he )
	{
		return (CFace*)he->face();
	};
	//access f->he
	/*!
		The first halfedge attaching to a face f.
		\param f the input face.
		\return the first halfedge attaching to f.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::faceHalfedge( tFace   f )
	{
		return (CHalfEdge*)f->halfedge();
	};
	//access he->next
	/*!
		The next halfedge of a halfedge. 
		\param he the input halfedge.
		\return the next halfedge of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::halfedgeNext( tHalfEdge   he )
	{
		return (CHalfEdge*)he->he_next();
	};
	//access he->prev
	/*!
		The previous halfedge of a halfedge. 
		\param he the input halfedge.
		\return the next halfedge of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::halfedgePrev( tHalfEdge  he )
	{
		return (CHalfEdge*)he->he_prev();
	};
	//access he->sym
	/*!
		The dual halfedge of a halfedge. 
		\param he the input halfedge.
		\return the dual halfedge of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::halfedgeSym( tHalfEdge   he )
	{
		return (CHalfEdge*)he->he_sym();
	};
	//access he->edge
	/*!
		The edge of a halfedge. 
		\param he the input halfedge.
		\return the edge of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::halfedgeEdge( tHalfEdge  he )
	{
		return (CEdge*)he->edge();
	};
	//access he->v
	/*!
		The target vertex of a halfedge. 
		\param he the input halfedge.
		\return the target vertex of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CVertex * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::halfedgeVertex( tHalfEdge  he )
	{
		return (CVertex*)he->vertex();
	};
	//access he->v
	/*!
		The target vertex of a halfedge. 
		\param he the input halfedge.
		\return the target vertex of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CVertex * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::halfedgeTarget( tHalfEdge   he )
	{
		return (CVertex*)he->vertex();
	};
	//access he->v
	/*!
		The source vertex of a halfedge. 
		\param he the input halfedge.
		\return the source vertex of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CVertex * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::halfedgeSource( tHalfEdge   he )
	{
		return (CVertex*)he->he_prev()->vertex();
	};
	/*! whether a vertex is on the boundary
		\param v the pointer to the vertex
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline bool CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::isBoundary( tVertex   v )
	{
		return v->boundary();
	};
	/*! whether an edge is on the boundary
		\param e the pointer to the edge
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline bool CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::isBoundary( tEdge   e )
	{
		if( e->halfedge(0) == NULL || e->halfedge(1) == NULL ) return true;
		return false;
	};
	/*! whether a halfedge is on the boundary
		\param he the pointer to the halfedge
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline bool CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::isBoundary( tHalfEdge   he )
	{
		if( he->he_sym() == NULL ) return true;
		return false;
	};
	/*! Number of vertices of the mesh
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline int CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::numVertices() 
	{
		return (int) m_verts.size();
	};
	/*! Number of edges of the mesh
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline int CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::numEdges() 
	{
		return (int) m_edges.size();
	};
	/*! Number of faces of the mesh
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline int CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::numFaces() 
	{
		return (int) m_faces.size();
	};
	//Euler operation
	/*!
		The most Clw Out HalfEdge of a vertex
		\param v the input vertex.
		\return the most Clw Out HalfEdge of v.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge *  CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexMostClwOutHalfEdge( tVertex   v )
	{
		return (CHalfEdge*)v->most_clw_out_halfedge();
	};
	/*!
		The next Ccw Out HalfEdge 
		\param v the input vertex.
		\return the next Ccw Out HalfEdge, sharing the same source of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexMostCcwOutHalfEdge( tVertex   v )
	{
		return (CHalfEdge*)v->most_ccw_out_halfedge();
	};
	/*!
		Access a halfedge by its target vertex, and attaching face.
		\param v target vertex 
		\param f attaching face
		\return halfedge, whose target is v, attaching face is f. NULL if no such an halfedge exists.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::corner( tVertex  v, tFace  f)
	{
		CHalfEdge * he = faceMostCcwHalfEdge( f );
		do{
			if( he->vertex() == v )
				return (CHalfEdge*) he;
			he = faceNextCcwHalfEdge( he );
		}while( he != faceMostCcwHalfEdge(f) );
		/* all boundary */
		for (int i = 0; i < f->hes().size(); i++)
		{
			CHalfEdge* he = (CHalfEdge*)(f->hes()[i]);
			do {
				if (he->vertex() == v)
					return he;
				he = (CHalfEdge*)(he->he_next());
			} while (he != f->hes()[i]);
		}
		return NULL;
	};
	/*!
		The next Ccw Out HalfEdge 
		\param he the input halfedge .
		\return the next Ccw Out HalfEdge, sharing the same source of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexNextCcwOutHalfEdge( tHalfEdge  he )
	{
		return (CHalfEdge*) he->ccw_rotate_about_source();
	};
	/*!
		The next Clw Out HalfEdge 
		\param he the input halfedge .
		\return the next Clw Out HalfEdge, sharing the same source of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexNextClwOutHalfEdge( tHalfEdge   he )
	{
		assert( he->he_sym() != NULL );
		return (CHalfEdge*)he->clw_rotate_about_source();
	};
	/*!
		The most Clw In HalfEdge of a vertex
		\param v the input vertex.
		\return the most Clw In HalfEdge of v.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexMostClwInHalfEdge( tVertex   v )
	{
		return (CHalfEdge*)v->most_clw_in_halfedge();
	};
	/*!
		The most Ccw In HalfEdge of a vertex
		\param v the input vertex.
		\return the most Clw In HalfEdge of v.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexMostCcwInHalfEdge( tVertex   v )
	{
		return (CHalfEdge*)v->most_ccw_in_halfedge();
	};
	/*!
		The next Ccw In HalfEdge 
		\param he the input halfedge .
		\return the next Ccw In HalfEdge, sharing the same target of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexNextCcwInHalfEdge( tHalfEdge   he )
	{
		assert( he->he_sym() != NULL );
		return (CHalfEdge*)he->ccw_rotate_about_target();
	};
	/*!
		The next Clw In HalfEdge 
		\param he the input halfedge .
		\return the next Clw In HalfEdge, sharing the same target of he.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexNextClwInHalfEdge( tHalfEdge   he )
	{
		return (CHalfEdge*)he->clw_rotate_about_target();
	};
	/*!
		The next Clw HalfEdge of a halfedge in a face
		\param he the input halfedge.
		\return the next Clw HalfEdge of he in a face.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::faceNextClwHalfEdge( tHalfEdge   he )
	{
		return (CHalfEdge*)he->he_prev();
	};
	/*!
		The next Ccw HalfEdge of a halfedge in a face
		\param he the input halfedge.
		\return the next Ccw HalfEdge of he in a face.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::faceNextCcwHalfEdge( tHalfEdge   he )
	{
		return (CHalfEdge*)he->he_next();
	};
	/*!
		The most Ccw HalfEdge of a face
		\param face the input face.
		\return the most Ccw HalfEdge of f.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge *  CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::faceMostCcwHalfEdge( tFace   face )
	{
		return (CHalfEdge*)face->halfedge();
	};
	/*!
		The most Clw HalfEdge in a face
		\param face the input face.
		\return the most Clw HalfEdge in a face.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::faceMostClwHalfEdge( tFace   face )
	{
		return (CHalfEdge*)face->halfedge()->he_next();
	};
	/*!
	 CBaseMesh destructor
	 */
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::~CBaseMesh()
	{
		//remove vertices

	  for( std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter ++ )
	  {
		  CVertex * pV = *viter;
		  delete pV;
	  }
	  m_verts.clear();

		//remove faces

	  for( std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter ++ )
	  {
		  CFace * pF = *fiter;

		  tHalfEdge he = faceHalfedge( pF );
 
		  std::list<CHalfEdge*> hes;
		  do{
			he = halfedgeNext( he );
			hes.push_back( he );
		  }while( he != pF->halfedge() );

		  for( std::list<CHalfEdge*>::iterator hiter = hes.begin(); hiter != hes.end(); hiter ++)
		  {
			  CHalfEdge * pH = *hiter;
			  delete pH;
		  }
		  hes.clear();

		  delete pF;
	  }
	  m_faces.clear();
	
	  //remove edges
	  for( std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); eiter ++ )
	  {
		  CEdge * pE = *eiter;
		  delete pE;
	  }

	  m_edges.clear();
	
	  //clear all the maps
	  m_map_vert.clear();
	  m_map_face.clear();
	  //m_map_edge.clear();
	};
	/*!
		Edge length
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	double CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::edgeLength( tEdge  e )
	{
		CVertex * v1 = edgeVertex1(e);
		CVertex * v2 = edgeVertex2(e);

		return ( v1->point() - v2->point() ).norm();
	}
	//create new gemetric simplexes
	/*! Create a vertex 
	\param id Vertex id
	\return pointer to the new vertex
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CVertex * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::createVertex( int id )
	{
		CVertex * v = new CVertex();
		assert( v != NULL );
		v->id() = id;
		m_verts.push_back( v );
		m_map_vert.insert( std::pair<int,CVertex*>(id,v));
		return v;
	};
	/*!
	Read an .obj file.
	\param filename the filename .obj file name
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::read_obj( const char * filename )
	{

		std::fstream f(filename, std::fstream::in);
		if( f.fail() ) return;

		char cmd[1024];

		int  vid = 1;
		int  fid = 1;
	
		bool with_uv = false;
		bool with_normal = false;

		std::vector<CPoint2> uvs;
		std::vector<CPoint> normals;


		while ( f.getline( cmd, 1024) )
		{
			std::string line( cmd );
			line = strutil::trim( line );

			strutil::Tokenizer stokenizer( line, " \t\r\n" );

			stokenizer.nextToken();
			std::string token = stokenizer.getToken();
		
			if( token == "v" )
			{
				CPoint p;
				for( int i = 0; i < 3; i ++ )
				{
					stokenizer.nextToken();
					token = stokenizer.getToken();
					p[i] = strutil::parseString<float>(token);
				}
			
				CVertex * v = createVertex( vid);
				v->point() = p;
				vid ++;
				continue;
			}


			if( token == "vt" )
			{
				with_uv = true;
				CPoint2 uv;
				for( int i = 0; i < 2; i ++ )
				{
					stokenizer.nextToken();
					token = stokenizer.getToken();
					uv[i] = strutil::parseString<float>(token);
				}
				uvs.push_back( uv );
				continue;
			}


			if ( token ==  "vn" )
			{
				with_normal = true;

				CPoint n;
				for( int i = 0; i < 3; i ++ )
				{
					stokenizer.nextToken();
					token = stokenizer.getToken();
					n[i] = strutil::parseString<float>(token);
				}
				normals.push_back( n );
				continue;
			}




			if ( token == "f" )
			{

				std::vector<CVertex*> v;
				while (stokenizer.nextToken())
				{
					token = stokenizer.getToken();
				
				
					strutil::Tokenizer tokenizer( token, " /\t\r\n" );
				
					int ids[3];
					int k = 0;
					while( tokenizer.nextToken() )
					{
						std::string token = tokenizer.getToken();
						ids[k] = strutil::parseString<int>(token);
						k ++;
					}

					CVertex* pv = m_map_vert[ids[0]];
					v.push_back(pv);
					k = 0;
					if (with_uv)
					{
						k++;
						pv->uv() = uvs[ ids[k] -1];
					}
					if (with_normal)
					{
						k++;
						pv->normal() = normals[ ids[k]-1 ];
					}
				}
				createFace( v, fid++ );
			}
		}

		f.close();

		labelBoundary();
	}
	/*! Create a face
		\param v an array of vertices
		\param id face id
		\return pointer to the new face
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CFace * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::createFace( tVertex  v[] , int id )
	{
		  CFace * f = new CFace();
		  assert( f != NULL );
		  f->id() = id;
		  m_faces.push_back( f );
		  m_map_face.insert( std::pair<int,tFace>(id,f) );

			//create halfedges
			tHalfEdge hes[3];

			for(int i = 0; i < 3; i ++ )
			{
				hes[i] = new CHalfEdge;
				assert( hes[i] );
				CVertex * vert =  v[i];
				hes[i]->vertex() = vert;
				vert->halfedge() = hes[i];
			}

			//linking to each other
			for(int i = 0; i < 3; i ++ )
			{
				hes[i]->he_next() = hes[(i+1)%3];
				hes[i]->he_prev() = hes[(i+2)%3];
			}

			//linking to face
			for(int i = 0; i < 3; i ++ )
			{
				hes[i]->face()   = f;
				f->halfedge()    = hes[i];
			}

			//connecting with edge
			for(int i = 0; i < 3; i ++ )
			{
				tEdge e = createEdge( v[i], v[(i+2)%3] );
				if( e->halfedge(0)  == NULL )
				{
					e->halfedge(0) = hes[i];
				}
				else
				{
					assert( e->halfedge(1) == NULL );
					e->halfedge(1) = hes[i];
				}
				hes[i]->edge() = e;
			}

			return f;
	};
	//access id->v
	/*!
	Access a vertex by its id
	\param id the vertex id
	\return the vertex, whose ID equals to id. NULL, if there is no such a vertex.
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CVertex * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::idVertex( int id ) 
	{
		return m_map_vert[id];
	};
	//access v->id
	/*!
		The vertex id
		\param v the input vertex
		\return the vertex id.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline int CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexId( tVertex   v )
	{
		return v->id();
	};
	//access id->f
	/*!
		Access a face by its id
		\param id the face id
		\return the face, whose ID equals to id. NULL, if there is no such a face.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CFace * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::idFace( int id )
	{
		return m_map_face[id];
	};
	//acess f->id
	/*!
		The face id
		\param f the input face
		\return the face id.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline int CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::faceId( tFace   f )
	{
		return f->id();
	};
	/*! Create an edge
	\param v1 end vertex of the edge
	\param v2 end vertex of the edge
	\return pointer to the new edge
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::createEdge( tVertex  v1, tVertex  v2 )
	{
		tVertex pV = ( v1->id()<v2->id())?v1:v2;
		std::list<CEdge*> & ledges = (std::list<CEdge*> &) pV->edges();	
		for( std::list<CEdge*>::iterator te = ledges.begin(); te != ledges.end(); te ++ )
		{
			CEdge	  * pE = *te;
			CHalfEdge * pH = (CHalfEdge*) pE->halfedge(0);	
			if( pH->source() == v1 && pH->target() == v2 ) 
			{
				return pE;		
			}
			if( pH->source() == v2 && pH->target() == v1 )
			{
				return pE;
			}
		}
		//new edge
		CEdge * e = new CEdge;
		assert( e != NULL );
		m_edges.push_back( e );
		ledges.push_back( e );
		return e;
	};
	//access vertex->edge
	/*!
	Access an edge by its two end vertices
	\param v0 one vertex of the edge
	\param v1 the other vertex of the edge
	\return the edge connecting both v0 and v1, NULL if no such edge exists.
	*/
	//use the edge list associated with each vertex to locate the edge
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::_vertexEdge( tVertex  v0, tVertex  v1 )
	{
		CVertex * pV = (v0->id() < v1->id() )? v0: v1;
		std::list<CEdge*> & ledges = vertexEdges( pV );

		for( std::list<CEdge*>::iterator eiter = ledges.begin(); eiter != ledges.end(); eiter ++ )
		{
			CEdge * pE = *eiter;
			CHalfEdge * pH =  edgeHalfedge(pE,0);
			if( pH->source() == v0 && pH->target() == v1 ) return pE;
			if( pH->source() == v1 && pH->target() == v0 ) return pE;
		}
		return NULL;
	};
	/* find edge by two vertex pointer */
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexEdge( tVertex  v0, tVertex  v1 )
	{
		CHalfEdge* he = (CHalfEdge*)(v1->most_ccw_in_halfedge());
		CHalfEdge* pfirst=he;
		CHalfEdge* preH=NULL;
		do {
			if (he->source() == v0) {
				return (CEdge*)(he->edge());
			}
			preH = he;
			he = (CHalfEdge*)(he->clw_rotate_about_target());
		} while (he != NULL && he != pfirst);
		preH = (CHalfEdge*)(preH->he_next());
		if (preH->target() == v0) {
			return (CEdge*)(preH->edge());
		}
		return NULL;
	};
	/* find edge by two vertex id */
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexIDEdge( int id0, int id1 )
	{
		CVertex* v0 = idVertex(id0);
		CVertex* v1 = idVertex(id1);
		CHalfEdge* he = (CHalfEdge*)(v1->most_ccw_in_halfedge());
		CHalfEdge* pfirst=he;
		CHalfEdge* preH=NULL;
		do {
			if (he->source() == v0) {
				return (CEdge*)(he->edge());
			}
			preH = he;
			he = (CHalfEdge*)(he->clw_rotate_about_target());
		} while (he != NULL && he != pfirst);
		preH = (CHalfEdge*)(preH->he_next());
		if (preH->target() == v0) {
			return (CEdge*)(preH->edge());
		}
		return NULL;
	};
	/*!
	Access a halfedge by its two end vertices
	\param v0 one vertex of the halfedge
	\param v1 the other vertex of the halfedge
	\return the halfedge connecting both v0 and v1, NULL if no such edge exists.
	*/
	//access vertex->halfedge
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexHalfedge( tVertex  v0, tVertex  v1 )
	{
		CEdge * e = _vertexEdge( v0, v1 );
		assert( e != NULL );
		CHalfEdge * he = (CHalfEdge*) e->halfedge(0);
		if( he->vertex() == v1 && he->he_prev()->vertex() == v0 ) return he;
		he = (CHalfEdge*) e->halfedge(1);
		assert( he->vertex() == v1 && he->he_prev()->vertex() == v0 );
		return he;
	};
	/*!
	Access the edge list of a vertex, {e} such that e->vertex1() == v
	\param v vertex
	\return the list of adjacent edges
	*/
	//access vertex->edges
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline std::list<CEdge*> & CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexEdges( tVertex  v0 )
	{
		return (std::list<CEdge*> &)v0->edges();
	};
	//access vertex->halfedge
	/*!
		The halfedge targeting at a vertex. 
		\param v the input vertex.
		\return the halfedge targeting at v, which is the most ccw in halfedge of v.
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	inline CHalfEdge * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::vertexHalfedge( tVertex  v  )
	{
		return (CHalfEdge*) v->halfedge();
	};
	/*!
		Read an .m file.
		\param input the input obj file name
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	bool CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::read_m( const char * input )
	{
		std::fstream is( input, std::fstream::in );

		if( is.fail() )
		{
			//fprintf(stderr,"Error in opening file %s\n", input );
			return false;
		}

		char buffer[MAX_LINE];
		int id;

		while( is.getline(buffer, MAX_LINE )  )
		{		
	
			std::string line( buffer );
			line = strutil::trim( line );

			strutil::Tokenizer stokenizer( line, " \r\n" );

			stokenizer.nextToken();
			std::string token = stokenizer.getToken();
	
			if( token == "Vertex"  ) 
			{
				stokenizer.nextToken();
				token = stokenizer.getToken();
				id = strutil::parseString<int>(token);

				CPoint p;
				for( int i = 0 ; i < 3; i ++ )
				{
					stokenizer.nextToken();
					token = stokenizer.getToken();
					p[i] = strutil::parseString<float>(token);
				}
		
				tVertex v  = createVertex( id );
				v->point() = p;
				v->id()    = id;

				if( ! stokenizer.nextToken("\t\r\n") ) continue;
				token = stokenizer.getToken();

				int sp = (int) token.find("{");
				int ep = (int) token.find("}");

				if( sp >= 0 && ep >= 0 )
				{
					v->string() = token.substr( sp+1, ep-sp-1 );
				}
				continue;
			}
		

			if( token == "Face" ) 
			{

				stokenizer.nextToken();
				token = stokenizer.getToken();
				id = strutil::parseString<int>(token);
	
				std::vector<CVertex*> v;
				while( stokenizer.nextToken() )
				{
					token = stokenizer.getToken();
					if( strutil::startsWith( token, "{" ) ) break;
					int vid = strutil::parseString<int>(token);
					v.push_back( idVertex( vid ) );
				}

				tFace f = createFace( v, id );
				if( strutil::startsWith( token, "{" ) )
				{
					f->string() = strutil::trim( token, "{}" );
				}
				continue;
			}

			//read in edge attributes
			if( token == "Edge" )
			{
				stokenizer.nextToken();
				token = stokenizer.getToken();
				int id0 = strutil::parseString<int>( token );

				stokenizer.nextToken();
				token = stokenizer.getToken();
				int id1 = strutil::parseString<int>( token );


				CVertex * v0 = idVertex( id0 );
				CVertex * v1 = idVertex( id1 );

				tEdge edge = _vertexEdge( v0, v1 );

				if( !stokenizer.nextToken("\t\r\n") ) continue;
				token = stokenizer.getToken();	
			
				int sp = (int) token.find("{");
				int ep = (int) token.find("}");

				if( sp >= 0 && ep >= 0 )
				{
					  edge->string() = token.substr( sp+1, ep-sp-1 );
				}
				continue;
			}

			//read in edge attributes
			if( token == "Corner" ) 
			{
				stokenizer.nextToken();
				token = stokenizer.getToken();
				int vid = strutil::parseString<int>( token );

				stokenizer.nextToken();
				token = stokenizer.getToken();
				int fid = strutil::parseString<int>( token );


				CVertex * v = idVertex( vid );
				CFace   * f = idFace( fid );
				tHalfEdge he = corner( v, f );


				if( !stokenizer.nextToken("\t\r\n") ) continue;
				token = stokenizer.getToken();	

				int sp = (int) token.find("{");
				int ep = (int) token.find("}");

				if( sp >= 0 && ep >= 0 )
				{
					he->string() = token.substr( sp+1, ep-sp-1 );
				}
				continue;
			}
		}
	
		//labelBoundary();

		//Label boundary edges
		for(std::list<CEdge*>::iterator eiter= m_edges.begin() ; eiter != m_edges.end() ; ++ eiter )
		{
			CEdge *     edge = *eiter;
			CHalfEdge * he[2];

			he[0] = edgeHalfedge( edge, 0 );
			he[1] = edgeHalfedge( edge, 1 );
		
			assert( he[0] != NULL );
		

			if( he[1] != NULL )
			{
				assert( he[0]->target() == he[1]->source() && he[0]->source() == he[1]->target() );

				if( he[0]->target()->id() < he[0]->source()->id() )
				{
					edge->halfedge(0 ) = he[1];
					edge->halfedge(1 ) = he[0];
				}

				assert( edgeVertex1(edge)->id() < edgeVertex2(edge)->id() );
			}
			else
			{
				he[0]->vertex()->boundary() = true;
				he[0]->he_prev()->vertex()->boundary()  = true;
				he[0]->vertex()->halfedge() = he[0];
			}
			if (edge->hes().size() > 2)
			{
				he[0]->vertex()->bifurcation() = true;
				he[0]->he_prev()->vertex()->bifurcation() = true;
			}
		}

		std::list<CVertex*> dangling_verts;
		//Label boundary edges
		for(std::list<CVertex*>::iterator viter = m_verts.begin();  viter != m_verts.end() ; ++ viter )
		{
			CVertex *     v = *viter;
			if( v->halfedge() != NULL ) continue;
			dangling_verts.push_back( v );
		}

		for( std::list<CVertex*>::iterator  viter = dangling_verts.begin() ; viter != dangling_verts.end(); ++ viter )
		{
			CVertex * v = *viter;
			m_verts.remove( v );
			delete v;
			v = NULL;
		}		

		//read in the traits
		for(std::list<CVertex*>::iterator viter = m_verts.begin();  viter != m_verts.end() ; ++ viter )
		{
			CVertex *     v = *viter;
			v->_from_string();
		}

		for(std::list<CEdge*>::iterator eiter = m_edges.begin();  eiter != m_edges.end() ; ++ eiter )
		{
			CEdge *     e = *eiter;
			e->_from_string();
		}

		for(std::list<CFace*>::iterator fiter = m_faces.begin();  fiter != m_faces.end() ; ++ fiter )
		{
			CFace *     f = *fiter;
			f->_from_string();
		}

		for( std::list<CFace*>::iterator fiter=m_faces.begin(); fiter != m_faces.end(); fiter ++ )
		{
			CFace * pF = *fiter;

			CHalfEdge * pH  = faceMostCcwHalfEdge( pF );
			do{
				pH->_from_string();
				pH = faceNextCcwHalfEdge( pH );
			}while( pH != faceMostCcwHalfEdge(pF ) );
		}

		return true;
	};
	/* read in m file of manifold and non-manifold */
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex, CEdge, CFace, CHalfEdge>::general_read_m(const char* input)
	{
		std::fstream is(input, std::fstream::in);
		if (is.fail())
		{
			fprintf(stderr, "Error in opening file %s\n", input);
			return;
		}
		char buffer[MAX_LINE];
		int id;
		while (is.getline(buffer, MAX_LINE))
		{
			std::string line(buffer);
			line = strutil::trim(line);
			strutil::Tokenizer stokenizer(line, " \r\n");
			stokenizer.nextToken();
			std::string token = stokenizer.getToken();
			//basic construction
			if (token == "Vertex")
			{
				stokenizer.nextToken();
				token = stokenizer.getToken();
				id = strutil::parseString<int>(token);
				CPoint p;
				for (int i = 0; i < 3; i++)
				{
					stokenizer.nextToken();
					token = stokenizer.getToken();
					p[i] = strutil::parseString<float>(token);
				}
				tVertex v = createVertex(id);
				v->point() = p;
				v->id() = id;
				if (!stokenizer.nextToken("\t\r\n")) continue;
				token = stokenizer.getToken();
				int sp = (int)token.find("{");
				int ep = (int)token.find("}");
				if (sp >= 0 && ep >= 0)
				{
					v->string() = token.substr(sp + 1, ep - sp - 1);
				}
				continue;
			}
			if (token == "Face")
			{
				stokenizer.nextToken();
				token = stokenizer.getToken();
				id = strutil::parseString<int>(token);
				std::vector<CVertex*> v;
				while (stokenizer.nextToken())
				{
					token = stokenizer.getToken();
					if (strutil::startsWith(token, "{")) break;
					int vid = strutil::parseString<int>(token);
					v.push_back(idVertex(vid));
				}
				tFace f = createFace(v, id);
				if (strutil::startsWith(token, "{"))
				{
					f->string() = strutil::trim(token, "{}");
				}
				continue;
			}
			//read in edge attributes
			if (token == "Edge")
			{
				stokenizer.nextToken();
				token = stokenizer.getToken();
				int id0 = strutil::parseString<int>(token);
				stokenizer.nextToken();
				token = stokenizer.getToken();
				int id1 = strutil::parseString<int>(token);
				CVertex* v0 = idVertex(id0);
				CVertex* v1 = idVertex(id1);
				tEdge edge = _vertexEdge(v0, v1);
				if (!stokenizer.nextToken("\t\r\n")) continue;
				token = stokenizer.getToken();
				int sp = (int)token.find("{");
				int ep = (int)token.find("}");
				if (sp >= 0 && ep >= 0)
				{
					edge->string() = token.substr(sp + 1, ep - sp - 1);
				}
				continue;
			}
			//read in halfedge attributes
			if (token == "Corner")
			{
				stokenizer.nextToken();
				token = stokenizer.getToken();
				int vid = strutil::parseString<int>(token);
				stokenizer.nextToken();
				token = stokenizer.getToken();
				int fid = strutil::parseString<int>(token);
				CVertex* v = idVertex(vid);
				CFace* f = idFace(fid);
				tHalfEdge he = corner(v, f);
				if (!stokenizer.nextToken("\t\r\n")) continue;
				token = stokenizer.getToken();
				int sp = (int)token.find("{");
				int ep = (int)token.find("}");
				if (sp >= 0 && ep >= 0)
				{
					he->string() = token.substr(sp + 1, ep - sp - 1);
				}
				continue;
			}
		}
		//remove isolated vertices
		std::list<CVertex*> dangling_verts;
		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			if (v->halfedge() != NULL) continue;
			dangling_verts.push_back(v);
		}
		for (std::list<CVertex*>::iterator viter = dangling_verts.begin(); viter != dangling_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			m_verts.remove(v);
			delete v;
			v = NULL;
		}
		//read in the traits
		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			v->_from_string();
		}
		for (std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); ++eiter)
		{
			CEdge* e = *eiter;
			e->_from_string();
		}
		for (std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); ++fiter)
		{
			CFace* f = *fiter;
			f->_from_string();
		}
		for (std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter++)
		{
			CFace* pF = *fiter;

			CHalfEdge* pH = faceMostCcwHalfEdge(pF);
			do {
				pH->_from_string();
				pH = faceNextCcwHalfEdge(pH);
			} while (pH != faceMostCcwHalfEdge(pF));
		}
		//Label vertices on the boundary edges
		for (std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); ++eiter)
		{
			CEdge* edge = *eiter;
			CHalfEdge* he[2];
			he[0] = edgeHalfedge(edge, 0);
			he[1] = edgeHalfedge(edge, 1);
			assert(he[0] != NULL);
			if (he[1] != NULL)
			{
				assert(he[0]->target() == he[1]->source() && he[0]->source() == he[1]->target());
				if (he[0]->target()->id() < he[0]->source()->id())
				{
					edge->halfedge(0) = he[1];
					edge->halfedge(1) = he[0];
				}
				assert(edgeVertex1(edge)->id() < edgeVertex2(edge)->id());
			}
			else
			{
				he[0]->vertex()->boundary() = true;
				he[0]->he_prev()->vertex()->boundary() = true;
			}
		}
		//Label vertices on the bifurcation edges
		for (std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); ++eiter)
		{
			CEdge* edge = *eiter;
			if (edge->bifurcation())
			{
				edge->halfedge(0)->vertex()->bifurcation() = true;
				edge->halfedge(0)->he_prev()->vertex()->bifurcation() = true;
			}
		}
		//Arrange the boundary half_edge of boundary vertices, to make its halfedge to be the most ccw in half_edge
		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			if (!v->boundary()) continue;
			if (v->bifurcation()) continue;
			CHalfEdge* he = vertexMostCcwInHalfEdge(v);
			while (he->he_sym() != NULL)
			{
				he = vertexNextCcwInHalfEdge(he);
			}
			v->halfedge() = he;
		}
	};
	/* read in bdf file of manifold and non-manifold */
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex, CEdge, CFace, CHalfEdge>::general_read_bdf(const char* input)
	{
		std::fstream is(input, std::fstream::in);
		if (is.fail())
		{
			fprintf(stderr, "Error in opening file %s\n", input);
			return;
		}
		char buffer[MAX_LINE];
		int id;
		int areaID;
		while (is.getline(buffer, MAX_LINE))
		{
			std::string line(buffer);
			line = strutil::trim(line);
			strutil::Tokenizer stokenizer(line, " \r\n");
			stokenizer.nextToken();
			std::string token = stokenizer.getToken();
			if (token == "GRID*")
			{
				//注意一个grid* 要扫描两行
				stokenizer.nextToken();
				token = stokenizer.getToken();
				id = strutil::parseString<int>(token);
				//info
				CPoint p;
				int vIndex = 0;
				//第一行只有前两个坐标
				for (; vIndex < 2; vIndex++)
				{
					stokenizer.nextToken();
					token = stokenizer.getToken();
					p[vIndex] = strutil::parseString<double>(token);
				}
				if (!stokenizer.nextToken(" *\t\r\n")) {
					//转到第二行
					is.getline(buffer, MAX_LINE);
					std::string line2(buffer);
					line2 = strutil::trim(line2);
					strutil::Tokenizer stokenizer2(line2, " \r\n*");
					stokenizer2.nextToken();
					std::string token2 = stokenizer2.getToken();
					p[vIndex++] = strutil::parseString<double>(token2);
					//create vertex
					tVertex v = createVertex(id);
					v->point() = p;
					v->id() = id;
				}
				continue;
			}
			if (token == "CTRIA3")
			{
				stokenizer.nextToken();
				token = stokenizer.getToken();
				id = strutil::parseString<int>(token);
				stokenizer.nextToken();
				token = stokenizer.getToken();
				areaID = strutil::parseString<int>(token);
				std::vector<CVertex*> v;
				while (stokenizer.nextToken())
				{
					token = stokenizer.getToken();
					int vid = strutil::parseString<int>(token);
					v.push_back(idVertex(vid));
				}
				CFace* f = createFace(v, id);
				f->areaID() = areaID;
			}
		}
		//remove isolated vertices
		std::list<CVertex*> dangling_verts;
		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			if (v->halfedge() != NULL) continue;
			dangling_verts.push_back(v);
		}
		for (std::list<CVertex*>::iterator viter = dangling_verts.begin(); viter != dangling_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			m_verts.remove(v);
			delete v;
			v = NULL;
		}
		//Label vertices on the boundary edges
		for (std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); ++eiter)
		{
			CEdge* edge = *eiter;
			CHalfEdge* he[2];
			he[0] = edgeHalfedge(edge, 0);
			he[1] = edgeHalfedge(edge, 1);
			assert(he[0] != NULL);
			if (he[1] != NULL)
			{
				assert(he[0]->target() == he[1]->source() && he[0]->source() == he[1]->target());
				if (he[0]->target()->id() < he[0]->source()->id())
				{
					edge->halfedge(0) = he[1];
					edge->halfedge(1) = he[0];
				}
				assert(edgeVertex1(edge)->id() < edgeVertex2(edge)->id());
			}
			else
			{
				he[0]->vertex()->boundary() = true;
				he[0]->he_prev()->vertex()->boundary() = true;
			}
		}
		//Label vertices on the bifurcation edges
		for (std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); ++eiter)
		{
			CEdge* edge = *eiter;
			if (edge->bifurcation())
			{
				edge->halfedge(0)->vertex()->bifurcation() = true;
				edge->halfedge(0)->he_prev()->vertex()->bifurcation() = true;
			}
		}
		//Arrange the boundary half_edge of boundary vertices, to make its halfedge to be the most ccw in half_edge
		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			if (!v->boundary()) continue;
			if (v->bifurcation()) continue;
			CHalfEdge* he = vertexMostCcwInHalfEdge(v);
			while (he->he_sym() != NULL)
			{
				he = vertexNextCcwInHalfEdge(he);
			}
			v->halfedge() = he;
		}
	};
	/* label boundary, remove isolated vertex and arrange boundary vertex halfedge */
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex, CEdge, CFace, CHalfEdge>::arrangeHalfedges()
	{
		//Label boundary
		for (std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); ++eiter)
		{
			CEdge* edge = *eiter;
			CHalfEdge* he[2];

			he[0] = edgeHalfedge(edge, 0);
			he[1] = edgeHalfedge(edge, 1);

			assert(he[0] != NULL);

			if (he[1] != NULL)
			{
				assert(he[0]->target() == he[1]->source() && he[0]->source() == he[1]->target());

				if (he[0]->target()->id() < he[0]->source()->id())
				{
					edge->halfedge(0) = he[1];
					edge->halfedge(1) = he[0];
				}

				assert(edgeVertex1(edge)->id() < edgeVertex2(edge)->id());
			}
			else
			{
				he[0]->vertex()->boundary() = true;
				he[0]->he_prev()->vertex()->boundary() = true;
			}
		}

		std::list<CVertex*> dangling_verts;
		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			if (v->halfedge() != NULL) continue;
			dangling_verts.push_back(v);
		}
		for (std::list<CVertex*>::iterator viter = dangling_verts.begin(); viter != dangling_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			m_verts.remove(v);
			delete v;
			v = NULL;
		}

		//Arrange the boundary half_edge of boundary vertices, to make its halfedge
		//to be the most ccw in half_edge
		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); ++viter)
		{
			CVertex* v = *viter;
			if (!v->boundary()) continue;

			CHalfEdge* he = vertexMostCcwInHalfEdge(v);
			while (he->he_sym() != NULL)
			{
				he = vertexNextCcwInHalfEdge(he);
			}
			v->halfedge() = he;
		}
	};


	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex, CEdge, CFace, CHalfEdge>::pVoidNULL()
	{
		for (std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter++)
		{
			CVertex* pV = *viter;
			pV->pVoid=NULL;
		}

		for (std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); eiter++)
		{
			CEdge* pE = *eiter;
			pE->pVoid=NULL;
		}

		for (std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter++)
		{
			CFace* pF = *fiter;
			pF->pVoid = NULL;
		}

		for (std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter++)
		{
			CFace* pF = *fiter;
			CHalfEdge* pH = faceMostCcwHalfEdge(pF);
			do {
				pH->pVoid=NULL;
				pH = faceNextCcwHalfEdge(pH);
			} while (pH != faceMostCcwHalfEdge(pF));
		}
	};





	/* Write an .m file. */
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::write_m( const char * output )
	{
		//write traits to string
		for( std::list<CVertex*>::iterator viter=m_verts.begin(); viter != m_verts.end(); viter ++ )
		{
			CVertex * pV = *viter;
			pV->_to_string();
		}

		for( std::list<CEdge*>::iterator eiter=m_edges.begin(); eiter != m_edges.end(); eiter ++ )
		{
			CEdge * pE = *eiter;
			pE->_to_string();
		}

		for( std::list<CFace*>::iterator fiter=m_faces.begin(); fiter != m_faces.end(); fiter ++ )
		{
			CFace * pF = *fiter;
			pF->_to_string();
		}

		for( std::list<CFace*>::iterator fiter=m_faces.begin(); fiter != m_faces.end(); fiter ++ )
		{
			CFace * pF = *fiter;
			CHalfEdge * pH  = faceMostCcwHalfEdge( pF );
			do{
				pH->_to_string();
				pH = faceNextCcwHalfEdge( pH );
			}while( pH != faceMostCcwHalfEdge(pF ) );
		}


		std::fstream _os( output, std::fstream::out );
		if( _os.fail() )
		{
			fprintf(stderr,"Error is opening file %s\n", output );
			return;
		}

		_os << std::setiosflags(std::ios::fixed) << std::setprecision(12);

		//remove vertices
	  for( std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter ++)
	  {
			tVertex v = *viter;

			_os << "Vertex " << v->id();
		
			for( int i = 0; i < 3; i ++ )
			{
				_os << " " << v->point()[i];
			}
			if( v->string().size() > 0 )
			{
				_os << " " <<"{"<< v->string() << "}";
			}
			_os << std::endl;
		}

	  for( std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter ++ )
		{
			tFace f = *fiter;

			_os << "Face " << f->id();
			tHalfEdge he = faceHalfedge( f );
			do{
				_os << " " <<  he->target()->id();
				he = halfedgeNext( he );
			}while( he != f->halfedge() );

			if( f->string().size() > 0 )
			{
				_os << " " << "{"<< f->string() << "}";
			}
			_os << std::endl;
		}

	  for( std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); eiter ++ )
		{
			tEdge e = *eiter;
			if( e->string().size() > 0 )
			{
				_os << "Edge "<<  edgeVertex1(e)->id() <<" " << edgeVertex2(e)->id() << " ";
				_os << "{" << e->string() << "}" << std::endl;
			}
		}

	  for( std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter ++  )
		{
			tFace f = *fiter;

			tHalfEdge he = faceHalfedge( f );

		do{
  				if( he->string().size() > 0 )
				  {
					  _os << "Corner "<< he->vertex()->id() << " " << f->id() << " ";
					  _os << "{" << he->string() << "}" << std::endl;
				  }
				  he = halfedgeNext( he );
			}while( he != f->halfedge() );

	  }

		_os.close();
	};
	//assume the mesh is with uv coordinates and normal vector for each vertex
	/*!
		Write an .obj file.
		\param output the output .obj file name
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::write_obj( const char * output )
	{
		std::fstream _os( output, std::fstream::out );
		if( _os.fail() )
		{
			fprintf(stderr,"Error is opening file %s\n", output );
			return;
		}

		int vid = 1;
		for( std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter ++)
		{
			tVertex v = *viter;
			v->id() = vid ++;
		}

		for( std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter ++)
		{
			tVertex v = *viter;

			_os << "v";
		
			for( int i = 0; i < 3; i ++ )
			{
				_os << " " << v->point()[i];
			}
			_os << std::endl;
		}

		for( std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter ++)
		{
			tVertex v = *viter;

			_os << "vt";
		
			for( int i = 0; i < 2; i ++ )
			{
				_os << " " << v->uv()[i];
			}
			_os << std::endl;
		}

		for( std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter ++)
		{
			tVertex v = *viter;

			_os << "vn";
		
			for( int i = 0; i < 3; i ++ )
			{
				_os << " " << v->normal()[i];
			}
			_os << std::endl;
		}


	  for( std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter ++ )
		{
			tFace f = *fiter;

			_os << "f";

			tHalfEdge he = faceHalfedge( f );
		
			do{
				int vid = he->target()->id();
				_os << " " <<  vid << "/" << vid << "/" << vid;
				he = halfedgeNext( he );
			}while( he != f->halfedge() );
			_os << std::endl;
		}

		_os.close();
	};
	/*!
		Write an .off file.
		\param output the output .off file name
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::write_off( const char * output )
	{
		std::fstream _os( output, std::fstream::out );
		if( _os.fail() )
		{
			fprintf(stderr,"Error is opening file %s\n", output );
			return;
		}

		_os << "OFF" << std::endl;
		_os << m_verts.size() << " " << m_faces.size() << " " << m_edges.size() << std::endl;


		int vid = 0;
		for( std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter ++)
		{
			tVertex v = *viter;
			v->id() = vid ++;
		}

		for( std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter ++)
		{
			tVertex v = *viter;
			_os << v->point()[0]  << " " << v->point()[1] << " " << v->point()[2]<< std::endl;
			//_os << v->normal()[0] << " " << v->normal()[1]<< " " << v->normal()[2]<< std::endl;
		}


		for( std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter ++ )
		{
			tFace f = *fiter;

			_os << "3";

			tHalfEdge he = faceHalfedge( f );
		
			do{
				int vid = he->target()->id();
				_os << " " <<  vid;
				he = halfedgeNext( he );
			}while( he != f->halfedge() );
			_os << std::endl;
		}

		_os.close();
	};
	//template pointer converting to base class pointer is OK (BasePointer) = (TemplatePointer)
	//(TemplatePointer)=(BasePointer) is incorrect
	/*! delete one face
	\param pFace the face to be deleted
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::deleteFace( tFace  pFace )
	{  	  
		  std::map<int,tFace>::iterator fiter = m_map_face.find( pFace->id() );
		  if( fiter != m_map_face.end() )
		  {
			  m_map_face.erase( fiter );
		  }	
		  m_faces.remove( pFace );

		
		 //create halfedges
		 tHalfEdge hes[3];

		 hes[0] = faceHalfedge( pFace );
		 hes[1] = faceNextCcwHalfEdge( hes[0] );
		 hes[2] = faceNextCcwHalfEdge( hes[1] );

		 for(int i = 0; i < 3; i ++ )
		 {
			//connection with edge
			CHalfEdge * pH = hes[i];

			//connection to target
			CVertex * pV = halfedgeTarget( pH );
			if( pV->halfedge() == pH )
			{
				if( pH->he_next()->he_sym() != NULL )
					pV->halfedge() = pH->he_next()->he_sym();
				else
				{
					assert( pH->he_sym() != NULL ); //otherwise the mesh is not a manifold
					pV->halfedge() = pH->he_sym()->he_prev();
				}
			}
		 }

			for(int i = 0; i < 3; i ++ )
			{
				//connection with edge
				CHalfEdge * pH = hes[i];
				CHalfEdge * pS = halfedgeSym( pH );
				CEdge * pE = halfedgeEdge( pH );

				pE->halfedge(0) = pS;
				pE->halfedge(1) = NULL;

				if( pS == NULL )
				{
					//assert(0);
					m_edges.remove( pE );
					CVertex * v0 = halfedgeSource( pH );
					CVertex * v1 = halfedgeTarget( pH );
					delete pE;
				}

			
			}
		
			//remove half edges
			for(int i = 0; i < 3; i ++ )
			{
				delete hes[i];
			}
		
			delete pFace;
	};
	/*!
		Read an .off file
		\param input the input .off filename
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::read_off( const char * input )
	{
		std::fstream is( input, std::fstream::in );

		if( is.fail() )
		{
			fprintf(stderr,"Error is opening file %s\n", input );
			return;
		}

		char buffer[MAX_LINE];

		//read in the first line "OFF"

		while( is.getline(buffer, MAX_LINE )  )
		{		
			std::string line( buffer );
	
			strutil::Tokenizer stokenizer( line, " \r\n" );

			stokenizer.nextToken();
			std::string token = stokenizer.getToken();
			if( token == "OFF"  || token == "NOFF" ) break;
		}

		int nVertices, nFaces, nEdges;

		//read in Vertex Number, Face Number, Edge Number

			is.getline(buffer, MAX_LINE );
			std::string line( buffer );
	
			strutil::Tokenizer stokenizer( line, " \r\n" );

			stokenizer.nextToken();
			std::string token = stokenizer.getToken();
			nVertices = strutil::parseString<int>( token );

			stokenizer.nextToken();
			token = stokenizer.getToken();
			nFaces = strutil::parseString<int>( token );

			stokenizer.nextToken();
			token = stokenizer.getToken();
			nEdges = strutil::parseString<int>( token );

			//printf("V %d F %d E %d\n" , nVertices, nFaces, nEdges);
	

		for( int id = 0; id < nVertices; id ++ )
		{
			is.getline(buffer, MAX_LINE );
			std::string line( buffer );
		
			strutil::Tokenizer stokenizer( line, " \r\n" );
			CPoint p;
			for( int j = 0; j < 3; j ++ )
			{
				stokenizer.nextToken();
				std::string token = stokenizer.getToken();
				p[j] = strutil::parseString<float>( token );
			}

				CVertex * v = createVertex( id + 1 );
				v->point() = p;
		}


		for( int id = 0; id < nFaces; id ++ )
		{

			is.getline(buffer, MAX_LINE );
			std::string line( buffer );
		
			strutil::Tokenizer stokenizer( line, " \r\n" );
			stokenizer.nextToken();
			std::string token = stokenizer.getToken();
		
			int n = strutil::parseString<int>(token);
			assert( n == 3 );

			CVertex * v[3];
			for( int j = 0; j < 3; j ++ )
			{
				stokenizer.nextToken();
				std::string token = stokenizer.getToken();
				int vid = strutil::parseString<int>( token );
				v[j] = idVertex( vid + 1);
			}
		
			createFace( v, id + 1 );
		}

		is.close();

		labelBoundary();

	};
	/*!
		Label boundary edges, vertices
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::labelBoundary( void )
	{
	
		//Label boundary edges
		for(std::list<CEdge*>::iterator eiter= m_edges.begin() ; eiter != m_edges.end() ; ++ eiter )
		{
			CEdge *     edge = *eiter;
			CHalfEdge * he[2];

			he[0] = (CHalfEdge*)edge->halfedge(0);
			he[1] = (CHalfEdge*)edge->halfedge(1);
		
			assert( he[0] != NULL );
		

			if( he[1] != NULL )
			{
				assert( he[0]->target() == he[1]->source() && he[0]->source() == he[1]->target() );

				if( he[0]->target()->id() < he[0]->source()->id() )
				{
					edge->halfedge(0 ) = he[1];
					edge->halfedge(1 ) = he[0];
				}

				assert( edgeVertex1(edge)->id() < edgeVertex2(edge)->id() );
			}
			else
			{
				he[0]->vertex()->boundary() = true;
				he[0]->he_prev()->vertex()->boundary()  = true;
			}

		}

		std::list<CVertex*> dangling_verts;
		//Label boundary edges
		for(std::list<CVertex*>::iterator viter = m_verts.begin();  viter != m_verts.end() ; ++ viter )
		{
			tVertex     v = *viter;
			if( v->halfedge() != NULL ) continue;
			dangling_verts.push_back( v );
		}

		for( std::list<CVertex*>::iterator  viter = dangling_verts.begin() ; viter != dangling_verts.end(); ++ viter )
		{
			tVertex v = *viter;
			m_verts.remove( v );
			delete v;
			v = NULL;
		}

		//Arrange the boundary half_edge of boundary vertices, to make its halfedge
		//to be the most ccw in half_edge

		for(std::list<CVertex*>::iterator viter = m_verts.begin();  viter != m_verts.end() ; ++ viter )
		{
			tVertex     v = *viter;
			if( !v->boundary() ) continue;

			CHalfEdge * he = (CHalfEdge*)v->halfedge();
			while( he->he_sym() != NULL )
			{
				he = (CHalfEdge*)he->ccw_rotate_about_target();
			}
			v->halfedge() = he;
		}


	};
	/*! Create a face
		\param v an array of vertices
		\param id face id
		\return pointer to the new face
		*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	CFace * CBaseMesh<CVertex,CEdge,CFace,CHalfEdge>::createFace( std::vector<tVertex> &  v, int id )
	{
		CFace* f = NULL;
		std::map<int, CFace*>::iterator it = m_map_face.find(id);
		if (it != m_map_face.end())
		{
			f = m_map_face[id];
		}
		else
		{
			f = new CFace();
			assert(f != NULL);
			f->id() = id;
			m_faces.push_back(f);
			m_map_face.insert(std::pair<int, tFace>(id, f));
		}
		//create halfedges
		std::vector<tHalfEdge> hes;
		for(size_t i = 0; i < v.size(); i ++ )
		{
			//create and link to vertex
			tHalfEdge pH = new CHalfEdge;
			assert( pH );
			CVertex * vert =  v[i];
			vert->hes().push_back(pH);
			pH->vertex() = vert;
			vert->halfedge() = pH;
			hes.push_back( pH );
		}
		//linking to each other
		for( size_t i = 0; i < hes.size(); i ++ )
		{
			hes[i]->he_next() = hes[(i+1)%hes.size()];
			hes[i]->he_prev() = hes[(i+hes.size()-1)%hes.size()];
		}
		//linking to face
		f->hes().push_back(hes[0]);
		f->halfedge()    = hes[0];
		for(size_t i = 0; i < hes.size(); i ++ )
		{
			hes[i]->face()   = f;
		}
		//connecting with edge
		for( size_t i = 0; i < hes.size(); i ++ )
		{
			tEdge e = createEdge( v[i], v[(i+hes.size()-1)%hes.size()] );
			hes[i]->edge() = e;
			e->hes().push_back(hes[i]);
			if( e->halfedge(0)  == NULL )
			{
				e->halfedge(0) = hes[i];
			}
			else if(e->halfedge(1) == NULL)
			{
				e->halfedge(1) = hes[i];
			}
			else
			{
				m_manifold = false;
			}
		}
		return f;
	};
	/*!
		Write an .g file.
		\param output the output .g file name
	*/
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex, CEdge, CFace, CHalfEdge>::write_g(const char* output)
	{

		std::fstream _os(output, std::fstream::out);
		if (_os.fail())
		{
			fprintf(stderr, "Error is opening file %s\n", output);
			return;
		}


		//remove vertices
		for (typename std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter++)
		{
			tVertex v = *viter;

			_os << "Vertex " << v->id();

			for (int i = 0; i < 3; i++)
			{
				_os << " " << v->point()[i];
			}
			if (v->string().size() > 0)
			{
				_os << " " << "{" << v->string() << "}";
			}
			_os << std::endl;
		}

		for (typename std::list<CEdge*>::iterator eiter = m_edges.begin(); eiter != m_edges.end(); eiter++)
		{
			tEdge e = *eiter;

			_os << "Edge " << e->id() << " ";
			tVertex v1 = edgeVertex1(e);
			tVertex v2 = edgeVertex2(e);
			_os << v1->id() << " " << v2->id() << std::endl;
		}
		for (typename std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter++)
		{
			tFace f = *fiter;

			_os << "Face " << f->id();
			tHalfEdge he = faceHalfedge(f);
			do {
				_os << " " << he->edge()->id();
				he = halfedgeNext(he);
			} while (he != f->halfedge());

			if (f->string().size() > 0)
			{
				_os << " " << "{" << f->string() << "}";
			}
			_os << std::endl;
		}

		_os.close();
	};
	/* read vtk file */
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex, CEdge, CFace, CHalfEdge>::read_vtk(const char* filename)
	{
		std::string line;
		std::ifstream input_file(filename);

		if (!input_file.is_open())
		{
			std::cout << "Unable to open file %s", filename;
			return;
		}

		int num = 0; // to record the line num
		int num_vertices = 0;
		int num_faces = 0;
		int vid = 1;
		int fid = 1;
		while (std::getline(input_file, line))
		{
			num++;
			// read the head tails
			if (num < 5)
				continue;
			std::istringstream iss(line);
			// read points and create vertices
			if (num == 5)
			{
				string trash1, trash2; // POINTS num_vertices duoble
				iss >> trash1 >> num_vertices >> trash2;
			}
			if (num > 5 && num < num_vertices + 5 + 1)
			{
				CPoint p;
				iss >> p[0] >> p[1] >> p[2];
				CVertex* v = createVertex(vid);
				v->point() = p;
				v->id() = vid;
				vid++;
			}
			if (num == num_vertices + 5 + 1)
			{
				string trash1, trash2; // CELLS num_faces num_faces*4
				iss >> trash1 >> num_faces >> trash2;
			}
			if (num > (num_vertices + 5 + 1) && num < (num_vertices + 5 + 1 + num_faces + 1))
			{
				line = strutil::trim(line);
				strutil::Tokenizer tokenizer(line);
				tokenizer.nextToken();
				int edgenum = strutil::parseString<int>(tokenizer.getToken());
				vector<tVertex> vs;
				for(int i=0;i<edgenum;i++)
				{
					tokenizer.nextToken();
					int id = strutil::parseString<int>(tokenizer.getToken());
					vs.push_back(m_map_vert[id+1]);
				}
				this->createFace(vs, fid++);
			}
		}
	}
	/* write vtk file */
	template<typename CVertex, typename CEdge, typename CFace, typename CHalfEdge>
	void CBaseMesh<CVertex, CEdge, CFace, CHalfEdge>::write_vtk(const char* output)
	{
		std::fstream _os(output, std::fstream::out);
		if (_os.fail())
		{
			fprintf(stderr, "Error in opening file %s\n", output);
			return;
		}

		// write the prefix
		_os << "# vtk DataFile Version 3.0" << endl;
		_os << "Vtk file Generated by MeshLib" << endl;
		_os << "ASCII" << endl;
		_os << "DATASET UNSTRUCTURED_GRID" << endl;
		_os << "POINTS " << this->numVertices() << " double" << endl;
		// set the index of the vertices
		int idx = 0;
		for (typename std::list<tVertex>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter++)
		{
			tVertex v = *viter;
			v->pVoid = (void*)(new int);
			*((int*)v->pVoid)=idx++;
		}
		// compute face info
		int cellsnum = 0;
		for (typename std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter++)
		{
			CFace* f = *fiter;
			int edgenum = 0;
			CHalfEdge* he = faceHalfedge(f);
			do {
				edgenum++;
				he = halfedgeNext(he);
			} while (he != f->halfedge());
			f->pVoid = (void*)(new int);
			*((int*)f->pVoid) = edgenum;
			cellsnum += edgenum;
		}
		// write vertices
		for (typename std::list<CVertex*>::iterator viter = m_verts.begin(); viter != m_verts.end(); viter++)
		{
			CVertex* v = *viter;
			_os << "   ";
			for (int i = 0; i < 3; i++)
			{
				_os << "   " << v->point()[i];
			}
			_os << std::endl;
		}

		_os << "CELLS " << this->numFaces() << " " << cellsnum << endl;


		for (typename std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter++)
		{
			CFace* f = *fiter;

			_os << *((int*)f->pVoid);

			CHalfEdge* he = faceHalfedge(f);
			do {
				_os << " " << *((int*)(he->target()->pVoid));
				he = halfedgeNext(he);
			} while (he != f->halfedge());

			_os << std::endl;

		}

		_os << "CELL_TYPES " << this->numFaces() << std::endl;

		for (typename std::list<CFace*>::iterator fiter = m_faces.begin(); fiter != m_faces.end(); fiter++)
		{
			CFace* f = *fiter;

			if(*((int*)f->pVoid)==3)
				_os << "5" << std::endl;
			else if(*((int*)f->pVoid)==4)
				_os << "9" << std::endl;
			else
				_os << "7" << std::endl;
		}
	}



}//name space MeshLib

#endif //_MESHLIB_BASE_MESH_H_ defined
