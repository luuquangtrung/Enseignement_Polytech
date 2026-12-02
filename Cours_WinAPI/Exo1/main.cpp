#include "Wind.h"
//#include "resource.h"

/******************************** tests unitaires ***************************/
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
  RECT r={-1280,0,400,200};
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
  CWind w1(_T("1ère fenêtre"),&r,WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_VSCROLL, WS_EX_TOPMOST, cls);
  return CWind::MsgLoop();
}

//int test1BC_v6()
//{
//  RECT r={0,0,400,200};
//  CClsWind cls(CWind::WndProc,CClsWind::DEF_STYLE,0xFF00FF);
//  CWind w1(_T("1ere fenêtre"),&r,WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_VSCROLL, WS_EX_TOPMOST, cls, IDR_MENU1);
//  return CWind::MsgLoop();
//}

int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow)
{
  //return test1BC_v0();
  //return test1BC_v1();
  return test1BC_v2();
  //return test1BC_v3();
  //return test1BC_v4();
  //return test1BC_v5();
  //return test1BC_v6();
  //return test1BC_v7();
}
