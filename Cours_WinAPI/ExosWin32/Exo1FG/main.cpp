#define USE_CONSOLE
#include "Wind.h"
#include "ConsoleCP.h"
#include "resource.h"

/******************************** tests unitaires ***************************/
// tests du 1er ctor
int test1BC_v0()
{
  CWind w1;
  return CWind::MsgLoop();
}

int test1BC_v1()
{
  CWind w1(_T("1ere fenêtre"));
  return CWind::MsgLoop();
}

int test1BC_v2()
{
  RECT r={0,0,400,200};
  CWind w1(_T("1ere fenêtre"),&r);
  return CWind::MsgLoop();
}

int test1BC_v3()
{
  RECT r={0,0,400,200};
  CWind w1(_T("1ere fenêtre"),&r,WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_VSCROLL);
  return CWind::MsgLoop();
}

int test1BC_v4()
{
  RECT r={0,0,400,200};
  CWind w1(_T("1ere fenêtre"),&r,WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_VSCROLL, WS_EX_TOPMOST);
  return CWind::MsgLoop();
}

int test1BC_v5()
{
  RECT r={0,0,400,200};
  CClsWind cls(CWind::WndProc,CClsWind::DEF_STYLE,0xFF00FF);
  CWind w1(_T("1ere fenêtre"),&r,WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_VSCROLL, WS_EX_TOPMOST, cls);
  return CWind::MsgLoop();
}

int test1BC_v6()
{
  RECT r={0,0,400,200};
  CClsWind cls(CWind::WndProc,CClsWind::DEF_STYLE,0xFF00FF);
  CWind w1(_T("1ere fenêtre"),&r,WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_VSCROLL, WS_EX_TOPMOST, cls, IDR_MENU1);
  return CWind::MsgLoop();
}

// test du 3ème ctor
int test1BC_v7()
{
  RECT r={0,0,480,360};
  CWind w1(0x00FFFF, _T("1ere fenêtre"),&r,WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_VSCROLL, WS_EX_TOPMOST);
  return CWind::MsgLoop();
}

int test1D_v1()
{
  RECT r={0,0,400,200};
  CClsWind cls(::DefWindowProc,CClsWind::DEF_STYLE,0xFF00FF);
  CWind w1(_T("1ere fenêtre"),&r,WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_VSCROLL, WS_EX_TOPMOST, cls, IDR_MENU1);
  return CWind::MsgLoop();
}

int test1D_v2()
{
  RECT r={0,0,400,200};
  CWind w1(_T("Mon boutton"),&r,WS_POPUP/*WS_OVERLAPPED*/ | WS_VISIBLE, 0, _T("Button"));
  return CWind::MsgLoop();
}

int test1F_v1()
{
  RECT r1={0,0,200,200}, r2={0,250,200,200}, r3={0,500,200,200};
  CWind w1(_T("1ere fenêtre"),&r1),w2(_T("2eme fenêtre"),&r2),w3(_T("3eme fenêtre"),&r3);
  return CWind::MsgLoop();
}

int test1F_v2()
{
  printf("Test 1F_v2 avec 3 fenêtres\n");
  RECT r1={0,0,200,200}, r2={0,250,200,200}, r3={0,500,200,200};
  CWind w1(_T("1ere fenêtre"),&r1),w2(_T("2eme fenêtre"),&r2),w3(_T("3eme fenêtre"),&r3);
  w2.SetMain(false); w3.SetMain(false); 
  return CWind::MsgLoop();
}

int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow)
{
  ConsoleCodePage consoleCP;
  //return test1BC_v0();
  //return test1BC_v1();
  //return test1BC_v2();
  //return test1BC_v3();
  //return test1BC_v4();
  //return test1BC_v5();
  return test1BC_v6();
  //return test1D_v1();
  //return test1D_v2();
  //return test1F_v1();
  //return test1F_v2();
}
// to use this main function switch system (in link options) from Windows to Console
void _tmain() { _tWinMain(::GetModuleHandle(0),0,_T(""),SW_SHOW); }
