
// FrameAnimEditorDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "FrameAnimEditor.h"
#include "FrameAnimEditorDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CFrameAnimEditorDlg 대화 상자



CFrameAnimEditorDlg::CFrameAnimEditorDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_FRAMEANIMEDITOR_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

CFrameAnimEditorDlg::~CFrameAnimEditorDlg()
{
	for (size_t i = 0; i < m_TGAImagesLength; ++i)
	{
		if (m_ppTGAImages)
		{
			delete m_ppTGAImages[i];
			m_ppTGAImages[i] = nullptr;
		}

		delete m_ppTGAImages;
		m_ppTGAImages = nullptr;
	}
}

void CFrameAnimEditorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_FRAME_RATE, m_frameRate);
	DDX_Control(pDX, IDC_FRAME_RATE_CTRL, m_frameRateCtrl);
	DDX_Control(pDX, IDC_FRAME_SLIDER, m_frameSlider);
	DDX_Control(pDX, IDC_FRAME, m_frame);
	DDX_Control(pDX, IDC_IMG_CLIP, m_imgClip);
	DDX_Control(pDX, IDC_LIST_TGA, m_TGAList);
}

BEGIN_MESSAGE_MAP(CFrameAnimEditorDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_NOTIFY(UDN_DELTAPOS, IDC_FRAME_RATE_CTRL, &CFrameAnimEditorDlg::OnDeltaposFrameRateCtrl)
	ON_BN_CLICKED(IDC_IMG_RESIZE, &CFrameAnimEditorDlg::OnBnClickedImgResize)
	ON_BN_CLICKED(IDC_IMG_CANCEL, &CFrameAnimEditorDlg::OnBnClickedImgCancel)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_LIST_ADD, &CFrameAnimEditorDlg::OnBnClickedListAdd)
	ON_BN_CLICKED(IDC_LIST_REMOVE, &CFrameAnimEditorDlg::OnBnClickedListRemove)
	ON_BN_CLICKED(IDC_BUTTON6, &CFrameAnimEditorDlg::OnBnClickedButton6)
	ON_BN_CLICKED(IDC_BUTTON5, &CFrameAnimEditorDlg::OnBnClickedButton5)
	ON_BN_CLICKED(IDC_BUTTON4, &CFrameAnimEditorDlg::OnBnClickedButton4)
	ON_BN_CLICKED(IDC_ADD_TGA_TO_CLIP, &CFrameAnimEditorDlg::OnBnClickedAddTgaToClip)
END_MESSAGE_MAP()


// CFrameAnimEditorDlg 메시지 처리기

BOOL CFrameAnimEditorDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	SetDlgItemInt(IDC_FRAME_RATE, DAFULT_FRAME_RATE);
	SetDlgItemInt(IDC_IMG_WIDTH, 0);
	SetDlgItemInt(IDC_IMG_HEIGHT, 0);

	m_frameSlider.SetRange(0, 100);
	m_frameSlider.SetPos(0);
	m_frameSlider.SetLineSize(1);
	m_frameSlider.SetPageSize(15);

	int pos = m_frameSlider.GetPos();
	SetDlgItemInt(IDC_FRAME, pos);

	CWnd* spinCtrl = GetDlgItem(IDC_FRAME_RATE_CTRL);

	m_ppTGAImages = new TGAImage*[m_TGAImagesLength];
	memset(m_ppTGAImages, (int)nullptr, sizeof(TGAImage*) * m_TGAImagesLength);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CFrameAnimEditorDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CFrameAnimEditorDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CFrameAnimEditorDlg::OnDeltaposFrameRateCtrl(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

	if (pNMUpDown->iDelta < 0)
	{
		m_frameRateNumber++;
		if (m_frameRateNumber > 120)
		{
			m_frameRateNumber = 120;
		}
	}
	else
	{
		m_frameRateNumber--;
		if (m_frameRateNumber < 0)
		{
			m_frameRateNumber = 0;
		}
	}

	SetDlgItemInt(IDC_FRAME_RATE, m_frameRateNumber);

	*pResult = 0;
}


void CFrameAnimEditorDlg::OnBnClickedImgResize()
{
	int width = GetDlgItemInt(IDC_IMG_WIDTH);
	int height = GetDlgItemInt(IDC_IMG_HEIGHT);

	width = max(width, 64);
	height = max(height, 64);
	width = min(width, 400);
	height = min(height, 256);

	m_imgWidth = width;
	m_imgHeight = height;

	SetDlgItemInt(IDC_IMG_WIDTH, width);
	SetDlgItemInt(IDC_IMG_HEIGHT, height);

	RECT rect;

	m_imgClip.GetWindowRect(&rect);
	::ScreenToClient(m_hWnd, (POINT*)(&rect.left));
	::ScreenToClient(m_hWnd, (POINT*)(&rect.right));

	m_imgClip.SetWindowPos(nullptr, rect.left, rect.top, m_imgWidth, m_imgHeight, 0);
}


void CFrameAnimEditorDlg::OnBnClickedImgCancel()
{
	SetDlgItemInt(IDC_IMG_WIDTH, 0);
	SetDlgItemInt(IDC_IMG_HEIGHT, 0);
}


void CFrameAnimEditorDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (IDC_FRAME_SLIDER == pScrollBar->GetDlgCtrlID())
	{
		int pos = m_frameSlider.GetPos();
		SetDlgItemInt(IDC_FRAME, pos);
	}

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CFrameAnimEditorDlg::OnBnClickedListAdd()
{
	static TCHAR BASED_CODE szFilter[] = _T("TGA 파일|*.tga|모든파일(*.*)|*.*||");

	CFileDialog dlg(TRUE, _T("*.tga"), _T("TGA Image"), OFN_HIDEREADONLY, szFilter);

	if (IDOK != dlg.DoModal())
	{
		return;
	}
	
	CString pathName = dlg.GetPathName();
	wchar_t* filePath = pathName.GetBuffer();

	m_TGAList.AddString(filePath);
	m_ppTGAImages[m_TGAImagesCount] = new TGAImage();
	m_ppTGAImages[m_TGAImagesCount]->Load24BitsTGAImage(filePath);
}


void CFrameAnimEditorDlg::OnBnClickedListRemove()
{
	int index = m_TGAList.GetCurSel();
	m_TGAList.DeleteString(index);
}


void CFrameAnimEditorDlg::OnBnClickedButton6()
{
	m_frameSlider.SetPos(m_frameSlider.GetPos() + 1);
	SetDlgItemInt(IDC_FRAME, m_frameSlider.GetPos());
}


void CFrameAnimEditorDlg::OnBnClickedButton5()
{
	m_frameSlider.SetPos(m_frameSlider.GetPos() - 1);
	SetDlgItemInt(IDC_FRAME, m_frameSlider.GetPos());
}


void CFrameAnimEditorDlg::OnBnClickedButton4()
{
	m_frameSlider.SetPos(0);
	SetDlgItemInt(IDC_FRAME, 0);
}


void CFrameAnimEditorDlg::OnBnClickedAddTgaToClip()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
