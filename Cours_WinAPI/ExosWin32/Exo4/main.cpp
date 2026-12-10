#include "Wind.h"
#include <windowsx.h>
#include "Resource.h"

/****************************** classes synchronisation *******************************/ 
class CWorkWind: public CWind
{
  static const RECT rpos;
  static const int SEM_PLACES=3;
  static const WPARAM ID_USER=ID_FICHIER_WORKSYNCSEMA+100;
  HANDLE hMtx,hSem,hEvt;
  CRITICAL_SECTION sect; // allocation dans la pile
  LONG idxTh;

  static DWORD WINAPI WorkAsyncTh(LPVOID arg)
  {
    ((CWorkWind*)arg)->SlowWork(0);
    ::PostMessage(((CWorkWind*)arg)->m_hWnd,WM_COMMAND,ID_USER,0);
    return 0;
  }
  static DWORD WINAPI WorkSyncMutexTh(LPVOID arg) { return ((CWorkWind*)arg)->WorkSyncMutex(); }
  DWORD WorkSyncMutex()
  {
    if(::WaitForSingleObject(hMtx,10000)==WAIT_OBJECT_0)
    {
      SlowWork(1);
      ::ReleaseMutex(hMtx);
    }
    return 0;
  }
  static DWORD WINAPI WorkSyncSectCTh(LPVOID arg) { return ((CWorkWind*)arg)->WorkSyncSectC(); }
  DWORD WorkSyncSectC()
  {
#if 1
    ::EnterCriticalSection(&sect); // entrée obligatoire et attente possible, voire infinie
#else  
    if(TryEnterCriticalSection(&sect)) // test préalable à l'entrée, sans attente
#endif
    { /* section en accès unique */
      SlowWork(2);
      ::LeaveCriticalSection(&sect);
    }
    return 0;
  }
  static DWORD WINAPI WorkSyncSemaTh(LPVOID arg) { return ((CWorkWind*)arg)->WorkSyncSema(); }
  DWORD WorkSyncSema()
  {
    if(::WaitForSingleObject(hSem,10000)==WAIT_OBJECT_0)
    {
      SlowWork(3);
      ::ReleaseSemaphore(hSem,1,0);
    }
    return 0;
  }
  static DWORD WINAPI WorkSyncEvtTh(LPVOID arg) { return ((CWorkWind*)arg)->WorkSyncEvt(); }
  DWORD WorkSyncEvt()
  {
    LONG idx=::InterlockedIncrement(&idxTh)-1;
    if(::WaitForSingleObject(hEvt,INFINITE)==WAIT_OBJECT_0) SlowWork(idx);
    return 0;
  }
protected:
  virtual LRESULT WmClose(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    return ::MessageBox(hWnd,_T("Voulez-vous fermer l'application ?"),_T("Clôture"),MB_YESNO)==IDYES ? -1 : 0;
  }
  virtual LRESULT WmCommand(HWND hWnd, WPARAM wP, LPARAM lP)
  {
    switch(LOWORD(wP))
    {
    case ID_FICHIER_QUITTER: ::DestroyWindow(hWnd); break;
    case ID_FICHIER_WORKSYNC: SlowWork(0); break;
    case ID_FICHIER_WORKASYNC:
      CloseHandle(CreateThread(0,0,WorkAsyncTh,this,0,0)); break;
    case ID_FICHIER_WORKSYNCMUTEX:
      CloseHandle(CreateThread(0,0,WorkSyncMutexTh,this,0,0)); break;
    case ID_FICHIER_WORKSYNCSECTIONC:
      CloseHandle(CreateThread(0,0,WorkSyncSectCTh,this,0,0)); break;
    case ID_FICHIER_WORKSYNCSEMA:
      CloseHandle(CreateThread(0,0,WorkSyncSemaTh,this,0,0)); break;
    case ID_FICHIER_WORKSYNCEVENEMENT:
      idxTh=0;
      for(int i=0; i<4; i++) ::CloseHandle(::CreateThread(0,0,WorkSyncEvtTh,this,0,0)); break; 
    case ID_FICHIER_STARTEVENT: ::PulseEvent(hEvt); break;
    case ID_USER: ::MessageBox(m_hWnd,_T("C'est la fin !"),_T("Message"),MB_OK); break;
    default: return -1;
    }
    return 0;
  }
  COLORREF RandColor()
  {
    static COLORREF last_clr=0x0000FF;
    LARGE_INTEGER t; ::QueryPerformanceCounter(&t);
    return last_clr=(~last_clr^(t.LowPart*t.LowPart*t.LowPart))&0xFFFFFF;
  }
  void SlowWork(int idx)
  {
    RECT r; ::GetClientRect(m_hWnd,&r);
    HDC dc=::GetDC(m_hWnd);
    HGDIOBJ hpen=::CreatePen(PS_SOLID,1,RandColor());
    HGDIOBJ holdpen=::SelectObject(dc,hpen);
    for(int y=0; y<r.bottom; y++) {MoveToEx(dc,idx*r.right/4,y,0);LineTo(dc,(idx+1)*r.right/4,y); Sleep(30);}
    ::SelectObject(dc,holdpen);
    ::DeletePen(hpen);
    ::ReleaseDC(m_hWnd,dc);
  }
public:
  CWorkWind(): CWind(_T("Working Window"),&rpos,WS_POPUPWINDOW | WS_VISIBLE | WS_CAPTION,0,0, IDR_MENU1)
  {
    hMtx=::CreateMutex(0,FALSE,0);
    ::InitializeCriticalSection(&sect); // initialisation
    hSem=::CreateSemaphore(0,SEM_PLACES,SEM_PLACES,0);
    hEvt=::CreateEvent(0,TRUE,FALSE,0);
  }
  ~CWorkWind()
  {
    ::DeleteCriticalSection(&sect); // libération
    ::CloseHandle(hMtx);
    ::CloseHandle(hSem);
    ::CloseHandle(hEvt);
  }
};

const RECT CWorkWind::rpos={0,0,360,300};

/******************************** tests unitaires ***************************/

int test4A() // exo4, point A.
{
  CWorkWind w1;
  return CWind::MsgLoop();
}

int unique() // une seule instance
{
  HANDLE hMtxApp=::CreateMutex(0,TRUE,_T("Exo4-Mutex-Unique"));
  if(hMtxApp==0)
  {
    //::MessageBox(0,_T("Erreur handle NULL"),_T("Exo4"),MB_OK);
    return 0;
  }
  if(::GetLastError()==ERROR_ALREADY_EXISTS)
  {
    //::MessageBox(0,_T("Je ne suis pas seul"),_T("Exo4"),MB_OK);
  }
  else
  {
    //::MessageBox(0,_T("Je suis seul actuellement"),_T("Exo4"),MB_OK);
    test4A();
  }
  ::ReleaseMutex(hMtxApp);
  ::CloseHandle(hMtxApp);
  return 0;
}

int test4xx(LPTSTR lpCmdLine)
{
  //if(_tcslen(lpCmdLine)==0) return test0();
  //switch(lpCmdLine[0])
  //{
  //case _T('1'): return test1();
  //case _T('2'): return test2();
  //}
  return test4A();
}

int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow)
{
  return test4A();
}
