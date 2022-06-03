#pragma once

#include "TGAImage.h"

// CFrameAnimEditorDlg 대화 상자
class CFrameAnimEditorDlg final : public CDialogEx
{
// 생성입니다.
public:
	CFrameAnimEditorDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.
	~CFrameAnimEditorDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_FRAMEANIMEDITOR_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	enum { DAFULT_FRAME_RATE = 60 };

	HICON m_hIcon;
	CEdit m_frameRate;
	CSpinButtonCtrl m_frameRateCtrl;
	CSliderCtrl m_frameSlider;
	CEdit m_frame;
	CListBox m_TGAList;

	int m_frameRateNumber = DAFULT_FRAME_RATE;
	int m_imgWidth;
	int m_imgHeight;
	TGAImage** m_ppTGAImages = nullptr;
	size_t m_TGAImagesLength = 10;
	size_t m_TGAImagesCount = 0;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDeltaposFrameRateCtrl(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedImgResize();
	afx_msg void OnBnClickedImgCancel();
public:
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	CStatic m_imgClip;
protected:
public:
	afx_msg void OnBnClickedListAdd();
	afx_msg void OnBnClickedListRemove();
	afx_msg void OnBnClickedButton6();
	afx_msg void OnBnClickedButton5();
	afx_msg void OnBnClickedButton4();
	afx_msg void OnBnClickedAddTgaToClip();
};
