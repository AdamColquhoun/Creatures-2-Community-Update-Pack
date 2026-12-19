// Creatures2.exe "name this place" dialog (CPlaceDlg).
//
// A small dialog asking the player for a name of up to 20 characters for a favourite place: the current camera
// position is stored under that name (SFCDoc::OnStoreCamera / AddFavourite in src/sfc_doc.cpp). Built on
// CBitmapDialog (template 0x8e, the wallpaper.bmp of directory 6) with one edit box (0x3f4). Members are in
// src/place_dlg.cpp.
#pragma once
#include "bitmap_dialog.h"
#include "layout_check.h"

// Asks for a favourite place name; the result is in m_name after DoModal returns IDOK.
class CPlaceDlg : public CBitmapDialog {  // vtable 0x0046560c, RTTI .?AVCPlaceDlg@@, 0x98 bytes
public:
    CString m_name;  // +0x94 the edit box's text (DDX 0x3f4)

    CPlaceDlg(CWnd* pParentWnd);                       // 0x00444920
    virtual ~CPlaceDlg();                              // 0x00444a00 (scalar deleting destructor 0x004449e0)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // 0x00444aa0, vtable +0x30
    virtual void DoDataExchange(CDataExchange* pDX);   // 0x00444a70, vtable +0x8c
    virtual BOOL OnInitDialog();                       // 0x00444ac0, vtable +0xc4
    void OnChangeName();                               // 0x00444ab0 (EN_CHANGE of 0x3f4, AfxSig_vv)

    static const AFX_MSGMAP messageMap;                // 0x004655d0
};
VALIDATE_SIZE(CPlaceDlg, 0x98);
VALIDATE_OFFSET(CPlaceDlg, m_name, 0x94);
