#ifndef _TOOL_MESH_H_
#define _TOOL_MESH_H_

#include<map>
#include<vector>

#include"MeshLibHeader.h"

using namespace std;

namespace MeshLib
{
	class CToolVertex : public CVertex
	{
	public:
		CToolVertex(){

			//m_fixed = false;
			m_constrain = false;
			m_Us = NULL;
			m_outputid = -1;
		};
		~CToolVertex(){};
		void _to_string();
		void _from_string();
		double& curvature() { return m_curvature; };
		bool& constrain() { return m_constrain; };
		double*& Us() { return m_Us; };
		//bool & fixed() { return m_fixed; };
		//CPoint & rgb() { return m_rgb; };
		double& tew() { return m_tew; };
		int& nid() { return m_nid; };
		int& idx() { return m_nid; };
		int& outputid() { return m_outputid; };
		double& weight() { return m_weight; };
		double& form() { return m_weight; };
	protected:
		bool m_fixed;
		//CPoint m_rgb;
		double m_curvature;
		bool m_constrain;
		double* m_Us;
		int m_nid;
		int m_outputid;
		double m_weight;
		double m_form;
		double m_tew;
	};

	inline void CToolVertex::_from_string()
	{
		CParser parser(m_string);

		for (std::list<CToken*>::iterator iter = parser.tokens().begin(); iter != parser.tokens().end(); ++iter)
		{
			CToken * token = *iter;
			/*if (token->m_key == "uv")
			{
				double u, v;
				sscanf(token->m_value.c_str(), "(%lf %lf)", &u, &v);
				m_huv[0] = u;
				m_huv[1] = v;
			}*/
			if (token->m_key == "rgb")
			{
				double r,g,b;
				sscanf_s(token->m_value.c_str(), "(%lf %lf %lf)", &r, &g,&b);
				m_rgb[0] = r;
				m_rgb[1] = g;
				m_rgb[2] = b;
			}

			if (token->m_key == "sharp")
			{
				m_sharp = true;
			}
		}
	}

	inline void CToolVertex::_to_string()
	{
		std::string a;
		m_string = a;

		if (1)
		{
			CParser parser(m_string);
			parser._removeToken("sharp");
			parser._toString(m_string);
			stringstream iss;
			iss << "sharp";
			if (m_string.length() > 0)
			{
				m_string += " ";
			}
			if (m_sharp == true)
			{
				m_string += iss.str();
			}
		}
		if (0)
		{
			CParser parser3(m_string);
			parser3._removeToken("rgb");
			parser3._toString(m_string);
			std::stringstream iss3;
			iss3 << "rgb=(" << m_rgb[0] << " " << m_rgb[1] << " " << m_rgb[2] << ")";
			if (m_string.length() > 0)
			{
				m_string += " ";
			}
			m_string += iss3.str();
		}
		if (1)
		{
			CParser parser3(m_string);
			parser3._removeToken("uv");
			parser3._toString(m_string);
			std::stringstream iss3;
			iss3 << "uv=(" << m_uv[0] << " " << m_uv[1] <<")";
			if (m_string.length() > 0)
			{
				m_string += " ";
			}
			m_string += iss3.str();
		}
	}

	class CToolEdge:public CEdge
	{
	public:
		CToolEdge(){
			m_traced = false;
			m_mark = false;
		};
		~CToolEdge(){};
		double& weight() { return m_weight; };
		double& length() { return m_length; };
		bool& traced() { return m_traced; };
		bool& mark() { return m_mark; };
		void _to_string();
		void _from_string();
	protected:
		double m_weight;
		double m_length;
		bool m_traced;
		bool m_mark;
	};

	inline void CToolEdge::_to_string()
	{
		std::string a;
		m_string = a;

		if (1)
		{
			CParser parser(m_string);
			parser._removeToken("sharp");
			parser._toString(m_string);
			stringstream iss;
			iss << "sharp";
			if (m_string.length() > 0)
			{
				m_string += " ";
			}
			if (m_sharp == true)
			{
				m_string += iss.str();
			}
		}
		
		if (1)
		{
			CParser parser(m_string);
			parser._removeToken("mark");
			parser._toString(m_string);
			stringstream iss;
			iss << "mark";
			if (m_string.length() > 0)
			{
				m_string += " ";
			}
			if (m_mark == true)
			{
				m_string += iss.str();
			}
		}
		
	}

	inline void CToolEdge::_from_string()
	{
		CParser parser(m_string);

		for (std::list<CToken*>::iterator iter = parser.tokens().begin(); iter != parser.tokens().end(); ++iter)
		{
			CToken * token = *iter;
			/*if (token->m_key == "uv")
			{
			double u, v;
			sscanf(token->m_value.c_str(), "(%lf %lf)", &u, &v);
			m_huv[0] = u;
			m_huv[1] = v;
			}*/
			if (token->m_key == "sharp")
			{
				m_sharp = true;
			}
			if (token->m_key == "mark")
			{
				m_mark = true;
			}
		}
	}

	class CToolFace : public CFace
	{
	public:
		CToolFace(){};
		~CToolFace(){};
		void _to_string();
		double& form() { return m_form; };
		int& idx() { return m_nid; };
		double& area() { return m_area; };
	protected:
		double m_form;
		int m_nid;
		double m_area;
	};

	inline void CToolFace::_to_string()
	{
		std::string a;
		m_string = a;
	}

	class CToolHalfEdge : public CHalfEdge
	{
	public:
		CToolHalfEdge(){
			m_integrated = false;
		};
		~CToolHalfEdge(){};
		double & angle(){ return m_angle; };
		double& curvature() { return m_curvature; };
		double& form() { return m_form; };
		double*& Ds() { return m_Ds; };
		double*& Us() { return m_Us; };
		bool& integrated() { return m_integrated; };
		void _to_string();
	protected:
		double m_angle;
		double m_curvature;
		double m_form;
		double* m_Ds;
		double* m_Us;
		bool m_integrated;
	};

	inline void CToolHalfEdge::_to_string()
	{
		//std::string a;
		//m_string = a;
	}

	template<typename V,typename E,typename F,typename H>
	class CToolMesh : public CBaseMesh<V, E, F, H>
	{
	public:
		typedef V CVertex;
		typedef E CEdge;
		typedef F CFace;
		typedef H CHalfEdge;

		typedef CBoundary<V, E, F, H> CBoundary;
		typedef CLoop<V, E, F, H> CLoop;

		typedef MeshVertexIterator<V, E, F, H> MeshVertexIterator;
		typedef MeshEdgeIterator<V, E, F, H> MeshEdgeIterator;
		typedef VertexVertexIterator<V, E, F, H> VertexVertexIterator;
		typedef VertexEdgeIterator<V, E, F, H> VertexEdgeIterator;
		typedef MeshFaceIterator<V, E, F, H> MeshFaceIterator;
		typedef FaceVertexIterator<V, E, F, H> FaceVertexIterator;
		typedef VertexFaceIterator<V, E, F, H> VertexFaceIterator;
		typedef FaceHalfedgeIterator<V, E, F, H> FaceHalfedgeIterator;
		typedef VertexOutHalfedgeIterator<V, E, F, H> VertexOutHalfedgeIterator;
		typedef VertexInHalfedgeIterator<V, E, F, H> VertexInHalfedgeIterator;
		typedef FaceEdgeIterator<V, E, F, H> FaceEdgeIterator;

		/* 临时用于云泊基本几何体六面体网格生成参数控制, 0时为自适应长度 */
		double HexEdgeLength = 0;

	};

	typedef CToolMesh<CToolVertex, CToolEdge, CToolFace, CToolHalfEdge> CTMesh;


}

#endif