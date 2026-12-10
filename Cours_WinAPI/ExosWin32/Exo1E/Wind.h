#ifndef _WIND_H
#define _WIND_H
#include <windows.h>
#include <tchar.h>

//#define USE_CONSOLE
#ifdef USE_CONSOLE
#include <stdio.h>
// this class allow you to use printf in any Windows GUI application
class CConsole
{ 
public: 
#pragma warning( push )
#pragma warning( disable : 4996)
  // attach to the parent console if any (as command line launching) or create a new one
  CConsole() { if(!::AttachConsole(ATTACH_PARENT_PROCESS)) ::AllocConsole(); freopen("CONOUT$","wb",stdout); } 
  ~CConsole() { fclose(stdout); ::FreeConsole(); }
#pragma warning( pop )
};
// this global object can be erased by linker optimizations in Release version so better use this class
// as an acestor of any unique object of your application like CWinApp object in a MFC application
__declspec(selectany) CConsole globConsole;
#endif //USE_CONSOLE

class CClsWind
{
public:
  static const UINT DEF_STYLE=CS_HREDRAW | CS_VREDRAW;
protected:
  ATOM ClsAtom;
public:
  CClsWind(): ClsAtom(0) {}
  CClsWind(LPCTSTR name, WNDPROC WProc=::DefWindowProc, UINT ClsStyle=DEF_STYLE,
    COLORREF ClrBack=0xFFFFFF, LPCTSTR CurName=IDC_ARROW): ClsAtom(0)
  { 
    WNDCLASS wcls={ClsStyle,WProc,0,0,::GetModuleHandle(0),0,::LoadCursor(0,CurName),
      ::CreateSolidBrush(ClrBack),0,name};
    ClsAtom=::RegisterClass(&wcls);
  }
  CClsWind(WNDPROC WProc, UINT ClsStyle=DEF_STYLE,
    COLORREF ClrBack=0xFFFFFF, LPCTSTR CurName=IDC_ARROW): ClsAtom(0)
  { 
    TCHAR name[32];
    LARGE_INTEGER t; ::QueryPerformanceCounter(&t);
    wsprintf(name,_T("Cls#%08lX"),t.LowPart);
    WNDCLASS wcls={ClsStyle,WProc,0,0,::GetModuleHandle(0),0,::LoadCursor(0,CurName),
      ::CreateSolidBrush(ClrBack),0,name};
    ClsAtom=::RegisterClass(&wcls);
  }
  ~CClsWind() { if(ClsAtom) ::UnregisterClass((LPCTSTR)ClsAtom,::GetModuleHandle(0)); }
  bool IsValid() const { return ClsAtom!=0; }
  operator LPCTSTR() const {return (LPCTSTR)ClsAtom; }
};

class CWind
{
public:
  static const DWORD DEF_STYLE = WS_VISIBLE | WS_OVERLAPPEDWINDOW;
protected:
  static RECT DefRect;
  static CClsWind DefClsWind;
  static CWind* copy_this;

  HWND m_hWnd;
  CClsWind LocCls;
  WNDPROC defproc; // procédure par défaut

  LRESULT WndMeth(HWND hWnd, UINT msgID, WPARAM wP, LPARAM lP)
  {
#ifdef USE_CONSOLE
    printf("WndMeth: msg=%04lX\n",msgID);
#endif
    LRESULT res=-1;
    switch(msgID)
    {
    case WM_DESTROY: m_hWnd=0; ::PostQuitMessage(0); break;
    }
    return res==0 ? res : defproc(hWnd,msgID,wP,lP);
  }
public:
  // getters/setters
  HWND GetHandle() const { return m_hWnd; }
  operator HWND() const { return m_hWnd; }
  LONG GetStyle() const { return (LONG)::GetWindowLongPtr(m_hWnd,GWL_STYLE); }
  LONG GetExStyle() const { return (LONG)::GetWindowLongPtr(m_hWnd,GWL_EXSTYLE); }
  void SetStyle(LONG s)
  {
    ::SetWindowLongPtr(m_hWnd,GWL_STYLE,(LONG_PTR)s);
    ::SetWindowPos(m_hWnd,0,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
  }
  void SetExStyle(LONG s)
  {
    ::SetWindowLongPtr(m_hWnd,GWL_EXSTYLE,(LONG_PTR)s);
    ::SetWindowPos(m_hWnd,0,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
  }
  // CTOR #1: pour des fenêtres principales "normales"
  CWind(LPCTSTR name=_T(""),const RECT* pR=0, DWORD WndStyle=DEF_STYLE, DWORD WndExStyle=0,
    LPCTSTR ClsName=0, WORD MenuID=0):m_hWnd(0), defproc(::DefWindowProc)
  {
    copy_this=this;
    if(!ClsName) ClsName=DefClsWind;
    if(!pR) pR=&DefRect;
    m_hWnd=::CreateWindowEx(WndExStyle,ClsName,name,WndStyle,pR->left,pR->top,pR->right,pR->bottom,0,
      (MenuID ? ::LoadMenu(::GetModuleHandle(0),MAKEINTRESOURCE(MenuID)):0),::GetModuleHandle(0), 0);
    ::SetWindowLongPtr(m_hWnd,GWLP_USERDATA,(LONG_PTR)this);
    if(ClsName!=DefClsWind) // classe utilisateur/OS arrivée en paramètre, dernière chance de l'hacker
    {
      WNDPROC proc=(WNDPROC)::GetWindowLongPtr(m_hWnd,GWLP_WNDPROC);
      if(proc!=WndProc)
      {
        defproc=proc;
        ::SetWindowLongPtr(m_hWnd,GWLP_WNDPROC,(LONG_PTR)WndProc);
      }
    }
  }
  // CTOR #2: pour des fenêtres enfant (ChildID est l'ID de l'enfant, Parent est la fenêtre mere)
  CWind(CWind* Parent, WORD ChildID, LPCTSTR name=_T(""),const RECT* pR=0,DWORD WndStyle=DEF_STYLE,
    DWORD WndExStyle=0, LPCTSTR ClsName=0):m_hWnd(0), defproc(::DefWindowProc)
  {
    copy_this=this;
    if(!ClsName) ClsName=DefClsWind;
    if(!pR) pR=&DefRect;
    m_hWnd=::CreateWindowEx(WndExStyle,ClsName,name,WndStyle,pR->left,pR->top,pR->right,
      pR->bottom,(Parent ? Parent->m_hWnd : 0), (HMENU)ChildID, ::GetModuleHandle(0), 0);
    ::SetWindowLongPtr(m_hWnd,GWLP_USERDATA,(LONG_PTR)this);
    if(ClsName!=DefClsWind) // classe utilisateur/OS arrivée en paramètre, dernière chance de l'hacker
    {
      WNDPROC proc=(WNDPROC)::GetWindowLongPtr(m_hWnd,GWLP_WNDPROC);
      if(proc!=WndProc)
      {
        defproc=proc;
        ::SetWindowLongPtr(m_hWnd,GWLP_WNDPROC,(LONG_PTR)WndProc);
      }
    }
  }
  // CTOR #3: pour des fenêtres principales "spéciales", on donne la couleur et le style de la classe
  CWind(COLORREF Color, LPCTSTR name=_T(""), const RECT* pR=0, DWORD WndStyle=DEF_STYLE,
    DWORD WndExStyle=0, UINT ClsStyle=CClsWind::DEF_STYLE, WORD MenuID=0) : m_hWnd(0), LocCls(WndProc,ClsStyle,Color),
    defproc(::DefWindowProc)
  {
    copy_this=this;
    if(!pR) pR=&DefRect;
    m_hWnd=::CreateWindowEx(WndExStyle,LocCls,name,WndStyle,pR->left,pR->top,pR->right,pR->bottom,0,
      (MenuID ? ::LoadMenu(::GetModuleHandle(0),MAKEINTRESOURCE(MenuID)):0),::GetModuleHandle(0), 0);
    ::SetWindowLongPtr(m_hWnd,GWLP_USERDATA,(LONG_PTR)this);
  }
  virtual ~CWind() { if(m_hWnd && ::IsWindow(m_hWnd)) ::DestroyWindow(m_hWnd); }
  // en public pour pouvoir y accéder de l’extérieur
  static LRESULT CALLBACK WndProc(HWND hWnd, UINT msgID, WPARAM wP, LPARAM lP)
  {
#ifdef USE_CONSOLE
    printf("WndProc: msg=%04lX, hWnd=%p, wP=%p, lP=%p\n",msgID,hWnd,wP,lP);
#endif
    // première chance de hacker la fenêtre
    CWind* my_this=(CWind*)::GetWindowLongPtr(hWnd,GWLP_USERDATA);
    if(my_this==0 && copy_this!=0)
      ::SetWindowLongPtr(hWnd,GWLP_USERDATA,(LONG_PTR)(my_this=copy_this));
    copy_this=0;
    return my_this?my_this->WndMeth(hWnd,msgID,wP,lP): ::DefWindowProc(hWnd,msgID,wP,lP);
  }
  static int MsgLoop() // boucle de messages pour toutes les fenêtres
  {
    MSG msg;
    while(::GetMessage(&msg, 0, 0, 0))
    {
#ifdef USE_CONSOLE
      printf("MsgLoop: msg=%04lX, hWnd=%p, wP=%p, lP=%p\n",msg.message,msg.hwnd,msg.wParam,msg.lParam);
#endif
      ::TranslateMessage(&msg);
      ::DispatchMessage(&msg);
    }
    return (int) msg.wParam;
  }
};

__declspec(selectany) RECT CWind::DefRect={0,0,CW_USEDEFAULT,CW_USEDEFAULT};
__declspec(selectany) CClsWind CWind::DefClsWind(_T("DefClsWind"),CWind::WndProc);
__declspec(selectany) CWind* CWind::copy_this=0;

#endif // _WIND_H
