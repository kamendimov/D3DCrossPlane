
#include "Cube.h"
#include "DirectXInclude\d3d9.h"
#include "DirectXInclude\d3dx9.h"
#include "TrianglesBooleanCalculator.h"

class CD3DCrossPlaneDlg : public CDialogEx
{
public:
	CD3DCrossPlaneDlg(CWnd* pParent = nullptr);

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_D3DCROSSPLANE_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
private:
	bool InitDevice(HWND hWnd);
	void SetupLights();
	void RenderDXScene(double fWndW, double fWndH);
	void ResetStraightLines();
	void CreateTriangles(CCube* cube, CPtrArray* planes);
	void CheckAndCreateCrossStraightLines(CPtrArray* planes);
protected:
	HICON m_hIcon;
private:
	double CubeSize;
	int NimberOfPoints;
	LPDIRECT3D9 D3D;
	LPDIRECT3DDEVICE9 D3dDevice;
	CPtrArray straightLines;

	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCalculateCrossLine();
	afx_msg void OnClose();
};
