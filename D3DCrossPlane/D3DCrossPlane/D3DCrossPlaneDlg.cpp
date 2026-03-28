#pragma once
#include "pch.h"
#include "framework.h"
#include "D3DCrossPlane.h"
#include "D3DCrossPlaneDlg.h"
#include "afxdialogex.h"
#include "Straight3DLine.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CD3DCrossPlaneDlg::CD3DCrossPlaneDlg(CWnd* pParent)
	: CDialogEx(IDD_D3DCROSSPLANE_DIALOG, pParent) , CubeSize(0), NimberOfPoints(0)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	D3D = NULL;
	D3dDevice = NULL;
}

void CD3DCrossPlaneDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_CUBE_SIZE, CubeSize);
	DDX_Text(pDX, IDC_NUM_POINTS_IN_CUBE, NimberOfPoints);
}

BEGIN_MESSAGE_MAP(CD3DCrossPlaneDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_CALCULATE_CROSS_LINE, &CD3DCrossPlaneDlg::OnBnClickedCalculateCrossLine)
	ON_WM_CLOSE()
END_MESSAGE_MAP()

BOOL CD3DCrossPlaneDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);

	InitDevice(m_hWnd);
	return TRUE;
}

void CD3DCrossPlaneDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	CDialogEx::OnSysCommand(nID, lParam);
}

void CD3DCrossPlaneDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);
		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
		CRect rect;
		GetClientRect(&rect);
		RenderDXScene(rect.Width(), rect.Height());
	}
}

HCURSOR CD3DCrossPlaneDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

//Създаване на триъгълниците от точките в куба.
void CD3DCrossPlaneDlg::CreateTriangles(CCube* cube, CPtrArray* planes)
{
	int numPoints = cube->GetNumberPoints();
	for (int q = 0; q < numPoints - 2; q++)
	{
		for (int k = q + 1; k < numPoints - 1; k++)
		{
			for (int i = k + 1; i < numPoints; i++)
			{
				CPlane* plane = new CPlane;
				plane->PlanePoint1 = *cube->GetPointByIndex(q);
				plane->PlanePoint2 = *cube->GetPointByIndex(k);
				plane->PlanePoint3 = *cube->GetPointByIndex(i);
				planes->Add(plane);
			}
		}
	}
}

void CD3DCrossPlaneDlg::CheckAndCreateCrossStraightLines(CPtrArray* planes)
{
	CTrianglesBooleanCalculator TrianglesCalc;
	int numPlanes = planes->GetCount();
	CSurfacePoint* crossPoint1 = NULL;
	CSurfacePoint* crossPoint2 = NULL;
	for (int q = 0; q < numPlanes - 1; q++)
	{
		CPlane* basicTriangle = (CPlane*)planes->GetAt(q);
		for (int k = q + 1; k < numPlanes; k++)
		{
			/* Изчисляване на пресечната права между двата триъгълника чрез crossPoint1 и crossPoint2 */
			CPlane* crossTriangle = (CPlane*)planes->GetAt(k);
			long statrtTime = GetTickCount64();
			if (TrianglesCalc.CheckCrossTrianglesPositions((CPlane*)planes->GetAt(q), (CPlane*)planes->GetAt(k), CubeSize))
			{
				basicTriangle->CalculatePlaneToPlaneIntersaction(crossPoint1, crossPoint2, crossTriangle);
			}
			//Всяка двойка crossPoint1, crossPoint2 може да се запази в масив като обект права с цел визуализация.
			long procedureTime = GetTickCount64() - statrtTime;
			if (crossPoint1 != NULL && crossPoint2 != NULL)
			{
				CStraight3DLine* straightLine = new CStraight3DLine;
				straightLine->P1.XCoord = crossPoint1->XCoord;
				straightLine->P1.YCoord = crossPoint1->YCoord;
				straightLine->P1.ZCoord = crossPoint1->ZCoord;

				straightLine->P2.XCoord = crossPoint2->XCoord;
				straightLine->P2.YCoord = crossPoint2->YCoord;
				straightLine->P2.ZCoord = crossPoint2->ZCoord;
				straightLines.Add(straightLine);
			}
			TrianglesCalc.ResleaseCrossPoints(crossPoint1, crossPoint2);
		}
	}
}

void CD3DCrossPlaneDlg::OnBnClickedCalculateCrossLine()
{
	long startFullTime = GetTickCount64();
	ResetStraightLines();
	UpdateData();
	CCube cube;
	cube.CalculatePoints(CubeSize, NimberOfPoints);
	Invalidate();

	/* Извличане на индексите на точките последователно.*/
	/* (Np - 2).((Np - 1) + (Np - 2) + ... 1) */
	CPtrArray planes;
	//Създаване на триъгълниците
	CreateTriangles(&cube, &planes);
	//
	/* Проверка за пресичане и изчисляване на пресечна права на всеки със всеки триъгълник 
	и записване на създадените обекти в масив.*/
	CheckAndCreateCrossStraightLines(&planes);

	int numPlanes = planes.GetCount();
	//Изчисляване на средното време за всяка двойка триъгълници.
	long fullTime = GetTickCount64() - startFullTime;
	long averageTime = fullTime / cube.GetNumberPoints();

	for (int q = 0; q < numPlanes; q++)
	{
		CPlane* plane = (CPlane*)planes.GetAt(q);
		delete plane;
		plane = NULL;
	}
	planes.RemoveAll();
}

void CD3DCrossPlaneDlg::ResetStraightLines()
{
	int numLines = straightLines.GetCount();
	for (int q = 0; q < straightLines.GetCount(); q++)
	{
		CStraight3DLine* straight3DLine = (CStraight3DLine*)straightLines.GetAt(q);
		delete straight3DLine;
		straight3DLine = NULL;
	}
	straightLines.RemoveAll();
}

bool CD3DCrossPlaneDlg::InitDevice(HWND hWnd)
{
	D3D = Direct3DCreate9(D3D_SDK_VERSION);
	if (D3D == NULL)
	{
		return false;
	}
	D3DDISPLAYMODE d3ddm;
	if (FAILED(D3D->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &d3ddm)))
	{
		return false;
	}
	D3DPRESENT_PARAMETERS d3dpp;
	ZeroMemory(&d3dpp, sizeof(d3dpp));

	d3dpp.Windowed = TRUE;
	d3dpp.SwapEffect = D3DSWAPEFFECT_COPY;
	d3dpp.BackBufferFormat = d3ddm.Format;
	d3dpp.EnableAutoDepthStencil = TRUE;
	d3dpp.AutoDepthStencilFormat = D3DFMT_D16;

	HRESULT result = 0;

	result = D3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd,
		D3DCREATE_SOFTWARE_VERTEXPROCESSING, &d3dpp, &D3dDevice);

	if (FAILED(result))
	{
		return false;
	}
	D3dDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	D3dDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	D3dDevice->SetRenderState(D3DRS_ZENABLE, TRUE);

	return true;
}

void CD3DCrossPlaneDlg::SetupLights()
{
	D3DMATERIAL9 mtrl;
	ZeroMemory(&mtrl, sizeof(mtrl));

	// if a material is used, SetRenderState must be used
	// vertex color = light diffuse color * material diffuse color

	//1. - for control
	mtrl.Diffuse.r = 100;
	mtrl.Diffuse.g = 55;
	mtrl.Diffuse.b = 79;
	mtrl.Diffuse.a = 0.5;

	D3dDevice->SetMaterial(&mtrl);
	D3dDevice->SetRenderState(D3DRS_AMBIENT, D3DMCS_MATERIAL);

	D3DLIGHT9 light;
	ZeroMemory(&light, sizeof(light));
	light.Type = D3DLIGHT_DIRECTIONAL;

	//2. for control
	// set directional light diffuse color
	light.Diffuse.r = 200;
	light.Diffuse.g = 14;
	light.Diffuse.b = 55;

	D3DXVECTOR3 vecDir;
	//vecDir = D3DXVECTOR3(cosf(GetTickCount()/360.0f), 0.0f, sinf(GetTickCount()/360.0f));

	//3. for control
	vecDir = D3DXVECTOR3(10.5f, 0.0f, 0.0f);
	D3DXVec3Normalize((D3DXVECTOR3*)&light.Direction, &vecDir);

	//4. for control
	light.Range = 10000.0f;

	D3dDevice->SetLight(0, &light);
	D3dDevice->LightEnable(0, TRUE);

	D3dDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	//5. for control
	D3dDevice->SetRenderState(D3DRS_AMBIENT, 0x00202020);
}

void CD3DCrossPlaneDlg::RenderDXScene(double fWndW, double fWndH)
{
	D3dDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xffffff, 1.0f, 0);
	D3dDevice->BeginScene();

	SetupLights();

	//Render crossPoint1, crossPoint2 if both are not NULL
	D3dDevice->DrawPrimitive(D3DPT_LINESTRIP, 0, 3);

	D3dDevice->EndScene();
	D3dDevice->Present(NULL, NULL, NULL, NULL);
}

void CD3DCrossPlaneDlg::OnClose()
{
	ResetStraightLines();
	CDialogEx::OnClose();
}
