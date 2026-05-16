#pragma once
#ifndef __AFXWIN_H__
#error include 'pch.h' before including this file for PCH
#endif

#include "resource.h"       // основные символы

class CMFCApplicApp : public CWinApp
{
public:
    CMFCApplicApp();
    virtual BOOL InitInstance();
    DECLARE_MESSAGE_MAP()
};