#ifndef _MESH_POINT_H_
#define _MESH_POINT_H_

#include<assert.h>
#include"../Geometry/Point.h"

using namespace std;
using namespace MeshLib;

namespace MeshLib
{
	/*
	Mesh Point can represent arbitrary position of the background mesh
	have to associate with a background triangle mesh
	hence we use template here
	*/
	template<typename M>
	class CMeshPoint
	{
	public:
		CMeshPoint();
		~CMeshPoint() {};

	public:
		void set(typename M::CVertex* _pV);
		void set(typename M::CHalfEdge* _pHE, double _w0, double _w2);
		void set(typename M::CHalfEdge* _pHE, double _w0, double _w1, double _w2);
		void set(CMeshPoint<M>* _pMP);
		CPoint normal();

	public:
		/* basic operator */
		CMeshPoint<M> operator*(double _s);
		CMeshPoint<M> operator+(CMeshPoint<M>& _mp);
		void postCompute();
		/* dual */
		bool _dual();
		/* assign face tag true, and make pHE point to the vertex with the smallest id */
		void _to_facemode();
		/* fake face tag to vertex or edge mode */
		void _to_truemode();

	protected:
		/* m_coord[i] == 0 or greater than the thresh */
		void _coord_bound(double _thresh=1e-3);
		/* make the sum of the coordinates equal to 1 */
		void _coord_normalize();
		/* compute point based on the triangle coord */
		CPoint _compute_point();

	public:
		typename M::CHalfEdge*& pHE() { return m_pHE; };
		typename M::CEdge*& pE() { return m_pE; };
		/* sum of the coordinates equal to 1 */
		CPoint & coord() { return m_coord; };
		CPoint & point() { return m_point; };
		bool& vertex() { return m_vertex; };
		bool& edge() { return m_edge; };
		bool& face() { return m_face; };

	protected:
		typename M::CHalfEdge* m_pHE;
		typename M::CEdge* m_pE;
		/* halfedge target */
		bool m_vertex;
		/* halfedge target as the begin and the choose halfedge(0) as the pHE */
		bool m_edge;
		/* halfedge target id should be the smallest one */
		bool m_face;
		/* sum of the coordinates equal to 1 */
		CPoint m_coord;
		CPoint m_point;
	};

	template<typename M>
	CMeshPoint<M>::CMeshPoint()
	{
		m_vertex = false;
		m_edge = false;
		m_face = false;
		m_pHE = NULL;
	}

	template<typename M>
	inline CPoint CMeshPoint<M>::_compute_point()
	{
		assert(m_pHE != NULL);
		m_point = m_pHE->target()->point() * m_coord[0] +
			m_pHE->he_next()->target()->point() * m_coord[1] +
			m_pHE->source()->point() * m_coord[2];
		return m_point;
	}

	template<typename M>
	inline CPoint CMeshPoint<M>::normal()
	{
		assert(m_pHE != NULL);
		CPoint n = m_pHE->target()->normal() * m_coord[0] +
			m_pHE->he_next()->target()->normal() * m_coord[1] +
			m_pHE->source()->normal() * m_coord[2];
		return n;
	}

	template<typename M>
	inline void CMeshPoint<M>::_coord_normalize()
	{
		double t = m_coord[0] + m_coord[1] + m_coord[2];
		m_coord[0] /= t;
		m_coord[1] /= t;
		m_coord[2] /= t;
	}

	template<typename M>
	void CMeshPoint<M>::_to_facemode()
	{
		if (m_pHE == NULL)
			return;
		/* smallest id postion */
		int index = 0;
		int minID = m_pHE->target()->id();
		if (m_pHE->he_next()->target()->id() < minID)
		{
			index = 1;
			minID = m_pHE->he_next()->target()->id();
		}
		if (m_pHE->source()->id() < minID)
		{
			index = 2;
		}
		/* reset the m_pHE, m_coord, and tags */
		for (int i = 0; i < index; i++)
		{
			m_pHE = static_cast<M::CHalfEdge*>(m_pHE->he_next());
		}
		CPoint temp_coord = m_coord;
		for (int i = 0; i < 3; i++)
		{
			m_coord[i] = temp_coord[(i + index) % 3];
		}
		m_vertex = false;
		m_edge = false;
		m_face = true;
	}

	template<typename M>
	void CMeshPoint<M>::_to_truemode()
	{
		if (m_pHE == NULL||
			(m_coord[0]!=0&&m_coord[1]!=0&&m_coord[2]!=0))
			return;
		int index = 0;
		for (int i = 0; i < 3; i++)
		{
			if (m_coord[i] != 0 && m_coord[(i + 1) % 3] == 0)
				index = i;
		}
		/* reset the m_pHE, m_coord, and tags */
		for (int i = 0; i < index; i++)
		{
			m_pHE = static_cast<M::CHalfEdge*>(m_pHE->he_next());
		}
		CPoint temp_coord = m_coord;
		for (int i = 0; i < 3; i++)
		{
			m_coord[i] = temp_coord[(i + index) % 3];
		}
		if (m_coord[2] == 0)
		{
			m_vertex = true;
			m_edge = false;
			m_face = false;
		}
		else
		{
			m_vertex = false;
			m_edge = true;
			m_face = false;
		}
	}

	/* careful when the he_sym is NULL */
	template<typename M>
	bool CMeshPoint<M>::_dual()
	{
		if (m_edge == false)
		{
			cout << " not a edge point, dual failed " << endl;
			return false;
		}
		if (m_pHE->he_sym() == NULL)
		{
			cout << "boundary edge point, dual failed " << endl;
			return false;
		}
		m_pHE = static_cast<M::CHalfEdge*>(m_pHE->he_sym());
		double a;
		a = m_coord[0];
		m_coord[0] = m_coord[2];
		m_coord[2] = a;
		return true;
	}

	/* only for the face point */ 
	template<typename M>
	void CMeshPoint<M>::_coord_bound(double _thresh)
	{
		for (int i = 0; i < 3; i++)
		{
			if (m_edge&&i==1)
			{
				m_coord[i] = 0;
				continue;
			}
			if (m_vertex && i != 0)
			{
				m_coord[i] = 0;
				continue;
			}
			if (m_coord[i] > 0 && m_coord[i] < _thresh)
			{
				m_coord[i] += 1.1 * _thresh;/* multiply 1.1 to make sure m_coord[i] greater than _thresh after nomalize */
			}
		}
		_coord_normalize();		
	}

	template<typename M>
	void CMeshPoint<M>::set(typename M::CVertex* _pV)
	{
		m_vertex = true;
		m_edge = false;
		m_face = false;
		m_pHE = static_cast<M::CHalfEdge*>(_pV->halfedge());
		m_coord[0] = 1;
		m_coord[1] = 0;
		m_coord[2] = 0;
		m_point = _pV->point();
	}

	template<typename M>
	void CMeshPoint<M>::set(typename M::CHalfEdge* _pHE, double _w0, double _w2)
	{		
		m_vertex = false;
		m_edge = true;
		m_face = false;
		
		m_pHE = _pHE;
		m_pE = static_cast<M::CEdge*>(m_pHE->edge());
		m_coord[0] = _w0;
		m_coord[1] = 0;
		m_coord[2] = _w2;
		_coord_normalize();
		_coord_bound();
		_compute_point();
		/* pHE have to be the pointer pEdge->halfedge(0) */
		/*if (_pHE != _pHE->edge()->halfedge(0))
		{
			m_pHE = static_cast<M::CHalfEdge*>(_pHE->edge()->halfedge(0));
			m_coord[0] = _w2;
			m_coord[1] = 0;
			m_coord[2] = _w0;
		}*/
	}

	template<typename M>
	void CMeshPoint<M>::set(typename M::CHalfEdge* _pHE, double _w0, double _w1, double _w2)
	{
		
		m_vertex = false;
		m_edge = false;
		m_face = true;
	
		m_pHE = _pHE;
		m_coord[0] = _w0 ;
		m_coord[1] = _w1 ;
		m_coord[2] = _w2 ;
		_coord_normalize();
		_coord_bound();
		_compute_point();
		/* to make sure the pHE point to the vertex with the samllest id */
		//_to_facemode();
	}

	template<typename M>
	void CMeshPoint<M>::set(CMeshPoint<M>* _pMP)
	{
		m_vertex = _pMP->vertex();
		m_edge = _pMP->edge();
		m_face = _pMP->face();
		m_pHE = _pMP->pHE();
		m_coord = _pMP->coord();
		m_point = _pMP->point();
	}

	template<typename M>
	CMeshPoint<M> CMeshPoint<M>::operator+(CMeshPoint<M>& _mp)
	{
		CMeshPoint<M> re_mp;
		CMeshPoint<M>* pmp[2];
		CMeshPoint<M>* temp;
		pmp[0] = this;
		pmp[1] = &_mp;
		if (pmp[0]->face() || pmp[1]->vertex())
		{
			temp = pmp[0];
			pmp[0] = pmp[1];
			pmp[1] = temp;
		}
		/* two vertex point addition */
		if (pmp[1]->vertex())
		{
			M::CEdge* pEdge = static_cast<M::CEdge*>(pmp[0]->pHE()->target()->vertexEdge(pmp[1]->pHE()->target()));
			assert(pEdge != NULL);
			re_mp.vertex() = false;
			re_mp.edge() = true;
			re_mp.face() = false;
			re_mp.pHE() = static_cast<M::CHalfEdge*>(pEdge->halfedge(0));
			re_mp.coord() = CPoint(0.5, 0, 0.5);
			re_mp._compute_point();
		}
		/* two edge point addition */
		if (pmp[0]->edge() && pmp[1]->edge())
		{
			/* four */
			CMeshPoint<M> mp[2];
			CMeshPoint<M> mpp[2];
			mp[0].set(pmp[0]);
			mp[1].set(pmp[0]);
			mpp[0].set(pmp[1]);
			mpp[1].set(pmp[1]);
			mp[1]._dual();
			mpp[1]._dual();
			/* to facemode */
			mp[0]._to_facemode();
			mp[1]._to_facemode();
			mpp[0]._to_facemode();
			mpp[1]._to_facemode();
			/*  */
			for (int i = 0; i < 2; i++)
			{
				for (int j = 0; j < 2; j++)
				{
					if (mp[i].pHE() != mpp[j].pHE())
						continue;
					re_mp.set(&(mp[i]));
					re_mp.coord() += mpp[j].coord();
				}
			}
		}
		/* two face point addition */
		if (pmp[0]->face())
		{
			re_mp.set(pmp[0]);
			re_mp.coord() += pmp[1]->coord();
		}
		/* vertex edge addition */
		if (pmp[0]->vertex() && pmp[1]->edge())
		{
			re_mp.set(pmp[1]);
			/* four cases */
			if (re_mp.pHE()->target() == pmp[0]->pHE()->target())
			{
				re_mp.coord()[0] += pmp[0]->coord()[0];
			}
			else if (re_mp.pHE()->source() == pmp[0]->pHE()->target())
			{
				re_mp.coord()[2] += pmp[0]->coord()[0];
			}
			else if (re_mp.pHE()->he_next()->target()== pmp[0]->pHE()->target())
			{
				re_mp.coord()[1] += pmp[0]->coord()[0];
				re_mp._to_facemode();
			}
			else if (re_mp.pHE()->he_sym()!=NULL&& re_mp.pHE()->he_sym()->he_next()->target() == pmp[0]->pHE()->target())
			{
				re_mp._dual();
				re_mp.coord()[1] = pmp[0]->coord()[0];
				re_mp._to_facemode();
			}
			else
			{
				cout << "can not add vertex and edge vertex" << endl;
			}
		}
		/* vertex face addition */
		if (pmp[0]->vertex() && pmp[1]->face())
		{
			re_mp.set(pmp[1]);
			int index = -1;
			if (re_mp.pHE()->target() == pmp[0]->pHE()->target())
				index = 0;
			if (re_mp.pHE()->he_next()->target() == pmp[0]->pHE()->target())
				index = 1;
			if (re_mp.pHE()->source() == pmp[0]->pHE()->target())
				index = 2;
			if (index == -1)
			{
				cout << "vertex and face can not add" << endl;
			}
			re_mp.coord()[index] += pmp[0]->coord()[0];
		}
		/* edge face addition */
		if (pmp[0]->edge() && pmp[1]->face())
		{
			re_mp.set(pmp[1]);
			/* two */
			CMeshPoint<M> mp[2];
			mp[0].set(pmp[0]);
			mp[1].set(pmp[0]);
			mp[1]._dual();
			/* to facemode */
			mp[0]._to_facemode();
			mp[1]._to_facemode();
			/*  */
			for (int i = 0; i < 2; i++)
			{
				if (re_mp.pHE()!=mp[i].pHE())
					continue;
				re_mp.coord() += mpp[j].coord();
			}
		}

		return re_mp;
	}

	template<typename M>
	CMeshPoint<M> CMeshPoint<M>::operator*(double _s)
	{
		CMeshPoint<M> mp;
		mp.vertex() = m_vertex;
		mp.edge() = m_edge;
		mp.face() = m_face;
		mp.point() = m_point;
		mp.pHE() = m_pHE;
		mp.coord() = m_coord*_s;
		return mp;
	}

	template<typename M>
	void CMeshPoint<M>::postCompute()
	{
		_coord_normalize();
		_coord_bound();
		_compute_point();
	}

}








#endif
