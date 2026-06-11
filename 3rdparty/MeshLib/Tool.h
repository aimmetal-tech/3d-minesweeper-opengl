#ifndef _TOOL_H_
#define _TOOL_H_

#include<vector>
#include<math.h>

#include "ToolMesh.h"

#ifndef PI
#define PI 3.1415926535
#endif

namespace MeshLib
{
	using namespace std;

	template<typename M>
	class CTool
	{
	public:
		CTool(M* pMesh);
		~CTool(){};

		void test();
		void _change_color();
	protected:
		typename M* m_pMesh;
	};

	template<typename M>
	CTool<M>::CTool(M* pMesh)
	{
		m_pMesh = pMesh;
	}

	template<typename M>
	void CTool<M>::test()
	{
		for (M::MeshVertexIterator viter(m_pMesh); !viter.end(); ++viter)
		{
			M::CVertex* v = *viter;
			CPoint n(0, 0, 0);

			for (M::VertexFaceIterator vfiter(v); !vfiter.end(); vfiter++)
			{

				cout << "test in tool.h --- 新建网格的面片遍历测试" << endl;
				/*CMyFace* pF = *vfiter;

				CPoint p[3];
				CHalfEdge* he = pF->halfedge();
				for (int k = 0; k < 3; k++)
				{
					p[k] = he->target()->point();
					he = he->he_next();
				}

				CPoint fn = (p[1] - p[0]) ^ (p[2] - p[0]);
				pF->normal() = fn / fn.norm();
				n += fn;*/
			}

			//n = n / n.norm();
			//v->normal() = n;
		}
	}

	template<typename M>
	void CTool<M>::_change_color()
	{
		for (M::MeshVertexIterator mv(m_pMesh); !mv.end(); mv++)
		{
			M::CVertex* pVertex = mv.value();
			pVertex->rgb()[0] = 1;
			pVertex->rgb()[1] = 0;
			pVertex->rgb()[2] = 0;
		}
	}
	
}
#endif