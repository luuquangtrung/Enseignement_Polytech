#include "Wind.h"
#include <windowsx.h>

class CPaintCercles: public CWind
{
  static const int R=40, PAS=100, OFS=50;
public:
  CPaintCercles(COLORREF Color, LPCTSTR WndName=0, const LPRECT pRect=0, UINT WndStyle=DEF_STYLE):
      CWind(Color, WndName, pRect, WndStyle, 0, 0) {}
  virtual LRESULT WmPaint(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    RECT r; ::GetClientRect(hWnd,&r);
    PAINTSTRUCT ps;
    HDC hDC=::BeginPaint(hWnd,&ps);
    HBRUSH hb=::CreateSolidBrush(0x0000FF);
    HGDIOBJ hbOld=::SelectObject(hDC,hb);
    for(int j=0; j<r.bottom/PAS+1; j++)
      for(int i=0; i<r.right/PAS+1; i++)
        ::Ellipse(hDC,OFS+i*PAS-R,OFS+j*PAS-R,OFS+i*PAS+R,OFS+j*PAS+R);
    ::SelectObject(hDC,hbOld);
    ::DeleteObject(hb);
    ::EndPaint(hWnd,&ps);
    return 0;
  }
  virtual LRESULT WmLButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    POINT p={GET_X_LPARAM(lP),GET_Y_LPARAM(lP)}; 
    TCHAR buf[32];
    wsprintf(buf,_T("(%d,%d)"),p.x,p.y);
    HDC hDC=::GetDC(hWnd);
    ::SetTextColor(hDC,0x00FF00);
    ::SetBkMode(hDC,TRANSPARENT);
    ::TextOut(hDC,p.x,p.y,buf,(int)_tcslen(buf));
    ::ReleaseDC(hWnd,hDC);
    return 0;
  }
  virtual LRESULT WmRButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    POINT p={GET_X_LPARAM(lP),GET_Y_LPARAM(lP)}; 
    TCHAR buf[32];
    wsprintf(buf,_T("(%d,%d)"),p.x,p.y);
    HDC hDC=::GetDC(hWnd);
    ::SetTextColor(hDC,0xFF0000);
    ::SetBkMode(hDC,TRANSPARENT);
    ::TextOut(hDC,p.x,p.y,buf,(int)_tcslen(buf));
    ::ReleaseDC(hWnd,hDC);
    return 0;
  }
};

class CPaintCerclesV2: public CWind
{
  static const int R=40, PAS=100, OFS=PAS/2;
  static const size_t MAX_PTS=10;
  struct InfoClick
  {
    POINT pos;
    bool isLeft;
  } info[MAX_PTS];
  size_t nbClick;
  HBRUSH hb;
  virtual LRESULT WmPaint(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    RECT r; ::GetClientRect(hWnd,&r);
    PAINTSTRUCT ps;
    HDC hDC=::BeginPaint(hWnd,&ps);
    HGDIOBJ hbOld=::SelectObject(hDC,(HGDIOBJ)hb);
    for(int j=0; j<r.bottom/PAS+1; j++)
      for(int i=0; i<r.right/PAS+1; i++)
        ::Ellipse(hDC,OFS+i*PAS-R,OFS+j*PAS-R,OFS+i*PAS+R,OFS+j*PAS+R);
    ::SelectObject(hDC,hbOld);
    ::SetBkMode(hDC,TRANSPARENT);
    for(size_t i=0; i<nbClick; i++)
    {
      TCHAR buf[32];
      wsprintf(buf,_T("(%hd,%hd)"),info[i].pos.x,info[i].pos.y);
      ::SetTextColor(hDC,info[i].isLeft ? 0x00FF00 : 0xFF0000);
      ::TextOut(hDC,info[i].pos.x,info[i].pos.y,buf,_tcslen(buf));
    }
    ::EndPaint(hWnd,&ps);
    return 0;
  }
  bool NewClick(POINT& p, bool isLeft)
  {
#if 1 // saturation
    if(nbClick>=MAX_PTS) return false;
    info[nbClick].pos=p; info[nbClick++].isLeft=isLeft;
#else // buf circulaire
    info[nbClick%MAX_PTS].p=p; info[nbClick%MAX_PTS].isLeft=isLeft; nbClick++;
#endif
    return true;
  }
  virtual LRESULT WmLButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    POINT p={GET_X_LPARAM(lP),GET_Y_LPARAM(lP)}; 
    if(NewClick(p,true)) ::InvalidateRect(hWnd,0,TRUE);
    return 0;
  }
  virtual LRESULT WmRButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    POINT p={GET_X_LPARAM(lP),GET_Y_LPARAM(lP)}; 
    if(NewClick(p,false)) ::InvalidateRect(hWnd,0,TRUE);
    return 0;
  }
public:
  CPaintCerclesV2(COLORREF Color, LPCTSTR WndName=0, const LPRECT pRect=0, UINT WndStyle=DEF_STYLE):
      CWind(Color, WndName, pRect, WndStyle, 0, 0), hb(CreateSolidBrush(0x0000FF)), nbClick(0) {}
  ~CPaintCerclesV2() { ::DeleteObject((HGDIOBJ)hb); }
};

class CFormWind: public CWind
{
public:
  CFormWind(COLORREF Color, const LPRECT pRect=0): CWind(Color,0, pRect, WS_POPUP|WS_VISIBLE) {}
  virtual LRESULT WmMButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    if(::MessageBox(hWnd,_T("Voulez-vous fermer ?"),_T("Clôture"),MB_YESNO)==IDYES)
      ::DestroyWindow(hWnd);
    return 0;
  }
  virtual LRESULT WmLButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    return ::SendMessage(hWnd,WM_NCLBUTTONDOWN,HTCAPTION,0);
  }
  void SetRound()
  {
    RECT r; ::GetWindowRect(m_hWnd,&r);
    ::SetWindowRgn(m_hWnd,::CreateEllipticRgn(0,0,r.right-r.left,r.bottom-r.top),TRUE);
  }
  void SetTriangle()
  {
    RECT r; ::GetWindowRect(m_hWnd,&r);
    POINT t[3]={{(r.right-r.left)/2,0},{0,r.bottom-r.top},{r.right-r.left,r.bottom-r.top}};
    ::SetWindowRgn(m_hWnd,::CreatePolygonRgn(t,3,ALTERNATE),TRUE);
  }
  void SetRoundRect()
  {
    RECT r; ::GetWindowRect(m_hWnd,&r);
    ::SetWindowRgn(m_hWnd,::CreateRoundRectRgn(0,0,r.right-r.left,r.bottom-r.top,20,20),TRUE);
  }
  void SetRect()
  {
    ::SetWindowRgn(m_hWnd,0,TRUE);
  }
};

class CMousePaint: public CWind
{
  POINTS last_pnt;
  COLORREF pen_color;
  int pen_sz;
public:
  CMousePaint(): CWind(0x000000, 0, 0, WS_VISIBLE|WS_MAXIMIZE|WS_POPUP, WS_EX_TOPMOST, 0), pen_color(0xFFFFFF), pen_sz(3) {}
  virtual LRESULT WmLButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    last_pnt=MAKEPOINTS(lP);
    return true;
  }
  virtual LRESULT WmMouseMove(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    if((wP & MK_LBUTTON) != 0)
    {
    POINTS pnt=MAKEPOINTS(lP);
    HDC hDC=::GetDC(m_hWnd);
    HPEN hPen=::CreatePen(PS_SOLID,pen_sz,pen_color);
    HGDIOBJ hPenOld=::SelectObject(hDC,(HGDIOBJ)hPen);
    ::MoveToEx(hDC,last_pnt.x,last_pnt.y,0);
    ::LineTo(hDC,pnt.x,pnt.y);
    ::SelectObject(hDC,hPenOld);
    ::DeleteObject(hPen);
    ::ReleaseDC(m_hWnd,hDC);
    last_pnt=pnt;
    }
    return 0;
  }
  virtual LRESULT WmKeyUp(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    switch(wP)
    {
    case VK_ESCAPE: 
      if(::MessageBox(hWnd,_T("Voulez-vous fermer ?"),_T("Clôture"),MB_YESNO)==IDYES) ::DestroyWindow(hWnd);
      break;
    case VK_DELETE: 
      ::InvalidateRect(hWnd,0,TRUE);
      break;
    default: return -1;
    }
    return 0;
  }
};

#include "resource.h"
class CMenuWind: public CWind
{
protected:
  virtual LRESULT WmCommand(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    switch(LOWORD(wP))
    {
    case ID_QUIT : ::DestroyWindow(m_hWnd); return 0; //::PostQuitMessage();
    }
    return -1;
  }
public:
  CMenuWind(WORD menuid, LPCTSTR WndName=_T(""), LPRECT pRect=0): CWind(WndName, pRect, DEF_STYLE, 0, 0, menuid)
  {}
};

class CTranspWind: public CWind
{
  BYTE tran;
  static const RECT rpos;
public:
  CTranspWind(LPCTSTR WndName=0): CWind(WndName, &rpos), tran(128)
  {
    SetExStyle(WS_EX_LAYERED);
    SetLayeredWindowAttributes(m_hWnd,0,tran,LWA_ALPHA);
  }
  virtual LRESULT WmLButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    if(tran>20) tran-=20;
    SetLayeredWindowAttributes(hWnd,0,tran,LWA_ALPHA);
    return 0;
  }
  virtual LRESULT WmRButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    if(tran<235) tran+=20;
    SetLayeredWindowAttributes(hWnd,0,tran,LWA_ALPHA);
    return 0;
  }
};
const RECT CTranspWind::rpos={0,0,200,200};

class CHoleWind: public CWind
{
  static const COLORREF clrkey=0xFF00FF;
  void DrawHole(HDC hDC)
  {
    RECT r; ::GetClientRect(m_hWnd,&r);
    HBRUSH hBr=::CreateSolidBrush(clrkey);
    HGDIOBJ hBrOld=::SelectObject(hDC,hBr);
    ::Ellipse(hDC,(r.right)/10,(r.bottom)/10,(r.right*9)/10,(r.bottom*9)/10);
    ::SelectObject(hDC,hBrOld);
    ::DeleteObject(hBr);
  }
public:
  CHoleWind(LPCTSTR WndName=0, const RECT* pRect=0): CWind(WndName, pRect)
  {
    SetExStyle(WS_EX_LAYERED);
    SetLayeredWindowAttributes(m_hWnd,clrkey,0,LWA_COLORKEY);
    HDC hDC=::GetDC(m_hWnd);
    DrawHole(hDC);
    ::ReleaseDC(m_hWnd,hDC);
  }
  virtual LRESULT WmPaint(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    PAINTSTRUCT ps;
    HDC hDC=::BeginPaint(hWnd,&ps);
    DrawHole(hDC);
    ::EndPaint(hWnd,&ps);
    return 0;
  }
};
/*
class MenuWind: public CWind
{
  static const int R=40, PAS=100, OFS=50;
protected:
  bool do_draw;
  virtual LRESULT WmClose(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    return ::MessageBox(hWnd,_T("Voulez-vous fermer l'application ?"),_T("Cloture"),MB_YESNO)==IDYES ? -1 : 0;
  }
  virtual LRESULT WmCommand(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    switch(LOWORD(wP))
    {
    case ID_FICHIER_QUITTER: ::DestroyWindow(hWnd); break;
    case ID_FICHIER_COMMANDE1:
      {
      HDC dc=::GetDC(hWnd);
      ::SetTextColor(dc,0xFF0000);
      ::TextOut(dc,0,0,_T("Commande 1"),(int)_tcslen(_T("Commande 1")));
      ::ReleaseDC(hWnd,dc);
      //::MessageBox(hWnd,_T("Commande 1"),_T("Menu"),MB_OK);
      break;
      }
    case ID_FICHIER_COMMANDE2:
      do_draw=!do_draw;
      ::InvalidateRect(hWnd,0,TRUE);
      //::MessageBox(hWnd,_T("Commande 2"),_T("Menu"),MB_OK);
      break;
    default: return -1;
    }
    return 0;
  }
  virtual LRESULT WmPaint(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    RECT r; ::GetClientRect(hWnd,&r);
    PAINTSTRUCT ps;
    HDC dc=::BeginPaint(hWnd,&ps);
    if(do_draw)
    {
      HBRUSH hb=::CreateSolidBrush(0x0000FF);
      HGDIOBJ hb_old=::SelectObject(dc,hb);
      for(int j=0; j<r.bottom/PAS+1; j++)
        for(int i=0; i<r.right/PAS+1; i++)
          ::Ellipse(dc,OFS+i*PAS-R,OFS+j*PAS-R,OFS+i*PAS+R,OFS+j*PAS+R);
      ::SelectObject(dc,hb_old);
      ::DeleteObject(hb);
    }
    ::EndPaint(hWnd,&ps);
    return 0;
  }
public:
  MenuWind(LPCTSTR name=_T(""),const RECT* pR=0, UINT WndStyle=DEF_STYLE):
      CWind(name,pR,WndStyle,0,0, IDR_MENU1), do_draw(false) {}
};
*/
class CEditCopy: public CWind
{
  CWind *pb1, *pb2, *pe1, *pe2, *ps;
  static const int MAX_SZ=1024;
  static const RECT rpos;
public:
  CEditCopy(LPCTSTR name=_T(""),WORD menuID=IDR_MENU2):pb1(0),pb2(0),pe1(0),pe2(0),ps(0),
    CWind(0x808080,name,&rpos,WS_POPUPWINDOW|WS_CAPTION|WS_VISIBLE,0,0,menuID)
  {
    RECT r={10,10,100,20};
    pb1=new CWind(this,1,_T("Copy down"),&r,WS_CHILD | WS_VISIBLE, 0, _T("Button"));
    r.top+=30;
    pb2=new CWind(this,2,_T("Copy up"),&r,WS_CHILD | WS_VISIBLE, 0, _T("Button"));
    r.left+=180;
    pe2=new CWind(this,4,_T("text down"),&r,WS_CHILD | WS_VISIBLE | WS_BORDER, 0, _T("Edit"));
    r.top-=30;
    pe1=new CWind(this,3,_T("text up"),&r,WS_CHILD | WS_VISIBLE | WS_BORDER, 0, _T("Edit"));
    ps=new CWind(this,5,_T("Status"),0,WS_CHILD | WS_VISIBLE,0,_T("msctls_statusbar32"));
  }
  ~CEditCopy()
  {
    if(pb1) delete pb1;
    if(pb2) delete pb2;
    if(pe1) delete pe1;
    if(pe2) delete pe2;
    if(ps) delete ps;
  }
  virtual LRESULT WmCommand(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    switch(LOWORD(wP))
    {
    case ID_QUIT:
      if(::MessageBox(hWnd,_T("Voulez-vous fermer ?"),_T("Clôture"),MB_YESNO)==IDYES) ::DestroyWindow(hWnd);
      break;
    case ID_EDIT_DOWN:
    case 1:
      {
        //::MessageBox(hWnd,_T("Copie du haut en bas"),_T("Message"),MB_OK); break;
        TCHAR buf[MAX_SZ];
        ::SendMessage(*pe1,WM_GETTEXT,MAX_SZ,(LPARAM)buf);
        ::SendMessage(*pe2,WM_SETTEXT,0,(LPARAM)buf);
        ::SendMessage(*ps,WM_SETTEXT,0,(LPARAM)_T("J'ai copié du haut en bas"));
      }
      break;
    case ID_EDIT_UP:
    case 2:
      {
        //::MessageBox(hWnd,_T("Copie du bas en haut"),_T("Message"),MB_OK); break;
        TCHAR buf[MAX_SZ];
        ::SendMessage(*pe2,WM_GETTEXT,MAX_SZ,(LPARAM)buf);
        ::SendMessage(*pe1,WM_SETTEXT,0,(LPARAM)buf);
        ::SendMessage(*ps,WM_SETTEXT,0,(LPARAM)_T("J'ai copié du bas en haut"));
      }
      break;
    default: return -1;
    }
    return 0;
  }
};
const RECT CEditCopy::rpos={0,0,360,300};

/******************************** classes GDI+ ******************************/
#include <gdiplus.h>
#ifdef _GDIPLUS_H
#pragma comment(lib,"gdiplus.lib")
using namespace Gdiplus;
class CGDIPlus
{
  ULONG_PTR token;
public:
  CGDIPlus() {GdiplusStartupInput inp; GdiplusStartup(&token,&inp,0);}
  ~CGDIPlus() {GdiplusShutdown(token);}
} glob_gdi;
#endif

class CWinGDIPlus: public CWind
{
public:
  CWinGDIPlus(COLORREF Color=0xFFFFFF,LPCTSTR name=_T(""),const RECT* pR=0,UINT WndStyle=DEF_STYLE,
    UINT WndExStyle=0,UINT ClsStyle=CClsWind::DEF_STYLE,WORD MenuID=0): CWind(Color,name,pR,WndStyle,WndExStyle,ClsStyle,MenuID) {}
protected:
  virtual LRESULT WmPaint(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    PAINTSTRUCT ps;
    HDC hdc=::BeginPaint(hWnd,&ps);
    PaintGDIPlus(Graphics(hdc));
    ::EndPaint(hWnd,&ps);
    return 0;
  }
  virtual void PaintGDIPlus(Graphics& graph)
  {
    Pen p(Color(255,0,255),6);
    graph.DrawLine(&p, 0, 0, 50, 50);
    RECT r; ::GetClientRect(m_hWnd,&r);
    graph.DrawEllipse(&p, RectF(5,5,REAL(r.right-10),REAL(r.bottom-10)));
  }
};

class CWinJO: public CWinGDIPlus
{
public:
  CWinJO(LPCTSTR WndName=0, LPRECT pRect=0): CWinGDIPlus(0xFFFFFF, WndName, pRect) {}
  virtual void PaintGDIPlus(Graphics& graphics)
  {
    // préparer les stylos
    Pen p[5]={Color(0,0,255),Color(0,0,0),Color(255,0,0),Color(255,255,0),Color(0,255,0)};
    // obtenir la taille de fenêtre et calculer R
    RECT rct; ::GetClientRect(m_hWnd,&rct);
    REAL R=REAL(min(rct.right/8,rct.bottom/4)), cx(0.5f*rct.right), cy(0.5f*rct.bottom);
    // dessiner les cercles
    REAL x0[]={-3.5f,-1.0f,1.5f,-2.25f,0.25f}, y0[]={-1.5f,-1.5f,-1.5f,-0.5f,-0.5f};
    for(int i=0; i<5; i++)
    {
      p[i].SetWidth(0.125f*R);
      graphics.DrawEllipse(p+i,x0[i]*R+cx,y0[i]*R+cy,2*R,2*R);
    }
    // gérer les chevauchements des cercles
    graphics.DrawArc(p+0,x0[0]*R+cx,y0[0]*R+cy,2*R,2*R,-10,35);
    graphics.DrawArc(p+1,x0[1]*R+cx,y0[1]*R+cy,2*R,2*R,-10,35);
    graphics.DrawArc(p+1,x0[1]*R+cx,y0[1]*R+cy,2*R,2*R,90,35);
    graphics.DrawArc(p+2,x0[2]*R+cx,y0[2]*R+cy,2*R,2*R,90,35);
  }
};

class CWinImg: public CWinGDIPlus
{
  bool adjust;
  Image* img;
  Image* LoadImg(LPCTSTR ImgName)
  {
    if(!ImgName) return 0;
#ifdef _UNICODE
    const WCHAR* wfname=ImgName;
#else
    WCHAR wfname[MAX_PATH];
    wsprintfW(wfname,L"%S",ImgName);
#endif
    //::MessageBox(0,wfname,L"File",MB_OK);
    Image* _img=new Image(wfname);
    if(_img->GetLastStatus()!=Ok)
    {
      delete _img; _img=0;
    }
    return _img;
  }
public:
  CWinImg(LPCTSTR ImgName=0, bool _adjust=false, LPCTSTR WndName=0, LPRECT pRect=0):
      CWinGDIPlus(0xFFFFFF, (WndName?WndName:(ImgName?ImgName:_T("Pas d'image"))), pRect), adjust(_adjust), img(0)
  {
    if(ImgName)
    {
      img=LoadImg(ImgName);
      ::InvalidateRect(m_hWnd,0,TRUE);
    }
    DragAcceptFiles(m_hWnd,TRUE);
  }
  ~CWinImg() { if(img) delete img; }
  virtual LRESULT WmLButtonDown(HWND hWnd, WPARAM wP, LPARAM lP)
  { 
    adjust=!adjust;
    ::InvalidateRect(m_hWnd,0,TRUE);
    return 0;
  }
  virtual LRESULT WmDropFiles(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    TCHAR fname[MAX_PATH];
    DragQueryFile((HDROP)wP,0,fname,MAX_PATH);
    DragFinish((HDROP)wP);
    Image* _img=LoadImg(fname);
    if(_img)
    {
      if(img) delete img;
      img=_img;
      ::SetWindowText(hWnd,fname);
      ::InvalidateRect(m_hWnd,0,TRUE);
    }
    return 0;
  }
  virtual void PaintGDIPlus(Graphics& graphics)
  {
    if(img)
    {
      if(adjust)
      {
        RECT r; ::GetWindowRect(m_hWnd,&r);
        graphics.DrawImage(img,RectF(0,0,(REAL)r.right,(REAL)r.bottom),0,0,(REAL)img->GetWidth(),(REAL)img->GetHeight(),UnitPixel);
      }
      else
      {
        graphics.DrawImage(img,0,0);
      }
    }
    else
    {
      WCHAR* msg=L"Glisser SVP une image ...";
      graphics.DrawString(msg,wcslen(msg),&Font(L"Arial",28),PointF(0,0),&SolidBrush(Color(255,0,0,0)));
    }
  }
};

/******************************** tests unitaires ***************************/
int test3AB() // exo3, point A. et B.
{
  RECT r={0,0,500,500};
  CPaintCercles w1(0xA040A0,_T("Cercles + texte non-persistant"),&r);
  CPaintCerclesV2 w2(0xA040A0,_T("Cercles + texte persistant"),&r);
  //CPaintCerclesV2 w2(0xA040A0,0,0,WS_VISIBLE|WS_MAXIMIZE|WS_POPUP);
  return CWind::MsgLoop();
}

int test3C() // exo3, point C.
{
  RECT r={0,0,300,300};
  CFormWind w1(0x0000FF,&r); w1.SetRound();
  r.left+=300;
  CFormWind w2(0x00FF00,&r); w2.SetTriangle();
  r.left+=300;
  CFormWind w3(0xFF0000,&r); w3.SetRoundRect();
  return CWind::MsgLoop();
}

int test3D() // exo3, point D.
{
  CMousePaint w1;
  return CWind::MsgLoop();
}

int test3E() // exo3, point E.
{
  RECT r={0,0,200,200};
  CMenuWind w1(IDR_MENU1,_T("Menu window"),&r);
  return CWind::MsgLoop();
}

int test3F() // exo3, point F.
{
  CTranspWind w1;
  return CWind::MsgLoop();
}

int test3G() // exo3, point G.
{
  RECT r={0,0,500,500};
  CHoleWind w1(_T("Hole Window"),&r);
  return CWind::MsgLoop();
}

int test3H() // exo3, point H.
{
  const int DX=0; //1920;
  RECT r1={DX+100,100,200,200}, r2={DX+350,100,200,200}, r3={DX+600,100,200,200};
  RECT r4={DX+100,300,200,200}, r5={DX+350,300,200,200};
  CWind w1(0xFF0000,_T("1ère fenêtre"),&r1), w2(_T("2ème fenêtre"),&r2), w3(0x0000FF,_T("3ème fenêtre"),&r3);
  CWind w4(_T("4ème fenêtre"),&r4,CWind::DEF_STYLE,0,_T("Edit")),
        w5(_T("5ème fenêtre"),&r5,CWind::DEF_STYLE,0,_T("Button"));
  w2.SetMain(false); w3.SetMain(false); w4.SetMain(false); w5.SetMain(false);
  return CWind::MsgLoop();
}

int test3I() // exo3, point I.
{
  CEditCopy w1;
  return CWind::MsgLoop();
}

int test3J() // exo3, point J
{
  CWinGDIPlus w1(0x00FF00,_T("Tests en GDI+"));
  return CWind::MsgLoop();
}

int test3K() // exo3, point K
{
  CWinJO w1(_T("Drapeau des JO"));
  return CWind::MsgLoop();
}

int test3L() // exo3, point L
{
  CWinImg w1;
  return CWind::MsgLoop();
}

int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow)
{
  //return test3AB();
  //return test3C();
  //return test3D();
  //return test3E();
  //return test3F();
  //return test3G();
  //return test3H();
  return test3I();
  //return test3J();
  //return test3K();
  //return test3L();
}
