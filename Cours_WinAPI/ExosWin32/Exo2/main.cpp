#include "Wind.h"
#include <windowsx.h>

class CWinNoBorder: public CWind
{
protected:
  virtual LRESULT WmLButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  { return ::SendMessage(hWnd,WM_NCLBUTTONDOWN,HTCAPTION,0); }
  virtual LRESULT WmRButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  { return ::SendMessage(hWnd,WM_CLOSE,0,0);}
public:
  CWinNoBorder(COLORREF Color, const RECT* pR=0, bool _ismain=false):
      CWind(Color,_T(""),pR,WS_VISIBLE | WS_POPUP) {}
};

class CCloseWind: public CWind
{
public:
  CCloseWind(COLORREF Color, LPCTSTR WndName=_T(""), LPRECT pRect=0): CWind(Color, WndName, pRect) {}
  virtual LRESULT WmClose(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    return ::MessageBox(m_hWnd,_T("Voulez-vous fermer la fenêtre ?"),_T("Fermeture"),MB_YESNO | MB_ICONQUESTION)==IDYES ? -1 : 0;
  }
};

class CTimerWind: public CWind
{
protected:
  int nbsec;
public:
  CTimerWind(COLORREF Color, LPCTSTR WndName=_T(""), LPRECT pRect=0): CWind(Color, WndName, pRect), nbsec(0)
  {
    ::SetTimer(m_hWnd,0,1000,0);
  }
  virtual LRESULT WmTimer(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    TCHAR buf[128];
    wsprintf(buf,_T("Age : %d s"),++nbsec);
    ::SetWindowText(hWnd,buf);
    return 0;
  }
};

class CGlueWind: public CWind
{
public:
  CGlueWind(COLORREF Color, LPCTSTR WndName=_T(""), LPRECT pRect=0): CWind(Color, WndName, pRect) {}
  virtual LRESULT WmMouseMove(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    if(wP!=0) return -1;
    RECT r; ::GetWindowRect(hWnd,&r);
    POINT p={GET_X_LPARAM(lP),GET_Y_LPARAM(lP)};
    ::ClientToScreen(hWnd,&p);
    ::MoveWindow(hWnd,p.x-(r.right-r.left)/2,p.y-(r.bottom-r.top)/2,r.right-r.left,r.bottom-r.top,TRUE);
    return 0;
  }
};


/******************************** tests unitaires ***************************/
int test2A() // exo2, point A.
{
  const int DX=0; //1920;
  RECT r1={DX+100,200,200,200}, r2={DX+350,200,200,200}, r3={DX+600,200,200,200};
  CWind w1(0xFF0000,_T("1ère fenêtre"),&r1), w2(_T("2ème fenêtre"),&r2), w3(0x0000FF,_T("3ème fenêtre"),&r3);
  w2.SetMain(false); w3.SetMain(false);
  return CWind::MsgLoop();
}

int test2B() // exo2, point B
{
  const int DX=0;//1920;
  RECT r1={DX+100,100,200,200}, r2={DX+350,100,200,200}, r3={DX+600,100,200,200},
    r4={DX+100,500,200,200}, r5={DX+350,500,200,200} ;
  CWind w1(0xFF0000,_T("1ère fenêtre"),&r1), w2(_T("2ème fenêtre"),&r2), w3(0x0000FF,_T("3ème fenêtre"),&r3);
  w2.SetMain(false); w3.SetMain(false);
  //CWind w4(0xFF00FF,_T(""),&r4,WS_VISIBLE | WS_POPUP), w5(0x00FFFF,_T(""),&r5,WS_VISIBLE | WS_POPUP);
  //w4.SetMain(false); w5.SetMain(false);
  CWinNoBorder w4(0xFF00FF,&r4), w5(0x00FFFF,&r5);
  return CWind::MsgLoop();
}

int test2C() // exo2, point C
{
  const int DX=0;//1920;
  RECT r1={DX+100,100,200,200}, r2={DX+350,100,200,200}, r3={DX+600,100,200,200},
    r4={DX+100,500,200,200}, r5={DX+350,500,200,200} ;
  CCloseWind w1(0xFF0000,_T("1ère fenêtre"),&r1);
  CWind w2(_T("2ème fenêtre"),&r2), w3(0x0000FF,_T("3ème fenêtre"),&r3);
  w2.SetMain(false); w3.SetMain(false);
  CWinNoBorder w4(0xFF00FF,&r4), w5(0x00FFFF,&r5);
  return CWind::MsgLoop();
}

int test2D() // exo2, point D.
{
  const int DX=0; //1600;
  RECT r1={DX+100,200,200,200};
  CTimerWind w1(0xFFFFFF);
  return CWind::MsgLoop();
}

int test2E() // exo2, point E.
{
  RECT r1={0,0,200,200};
  CGlueWind w1(0xFFFFFF,_T("La fenêtre qui colle"),&r1);
  return CWind::MsgLoop();
}

int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow)
{
  //return test2A();
  //return test2B();
  //return test2C();
  //return test2D();
  return test2E();
}
