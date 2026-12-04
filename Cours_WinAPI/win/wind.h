#ifndef _WIND_H
#define _WIND_H
#include <windows.h>
#include <tchar.h>


#define USE_CONSOLE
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


class CClsWind{ // classe qui encapsule la ressource ATOM
public:
static const UINT DEF_STYLE = CS_HREDRAW | CS_VREDRAW;
protected:
ATOM ClsAtom;
public:
CClsWind(): ClsAtom() {}

CClsWind(LPCTSTR name, WNDPROC WProc=::DefWindowProc, UINT ClsStyle=DEF_STYLE, // style du modele de fenetre
COLORREF ClrBack=0xFFFFFF, LPCTSTR CurName=IDC_ARROW) : ClsAtom() { //:: = resolution de portee gloable, pour les fonction globales // DefWindowProc : pour tous les truc qui se repetent comme fermer et deplacer une fenetre //couleurs : GGBBRR
WNDCLASS wcls={ClsStyle, WProc, 0, 0, ::GetModuleHandle(0), 0, ::LoadCursor(0, CurName),
::CreateSolidBrush(ClrBack), 0, name}; // GetModuleHandle : renvoie le handle du module principal, si on a plusieurs dll on met le nom du module au lieu de 0 // name : nom du modele
ClsAtom=::RegisterClass(&wcls);
}

CClsWind(WNDPROC WProc, UINT ClsStyle=DEF_STYLE,
COLORREF ClrBack=0xFFFFFF, LPCTSTR CurName=IDC_ARROW) : ClsAtom() { //:: = resolution de portee gloable, pour les fonction globales // DefWindowProc : pour tous les truc qui se repetent comme fermer et deplacer une fenetre //couleurs : GGBBRR
TCHAR name[32]; // ce name : tableau de TCHAR ; l'autre name : pointeur vers une chaine de caracteres
LARGE_INTEGER t; ::QueryPerformanceCounter(&t); // QueryPerformanceCounter : renvoie la valeur de l'horloge du processeur sur 64 bits => on enleve les bits de poids fort car ils changent tous les plusieurs jours/semaines => ca fait du pseudo aleatoire
wsprintf(name,_T("Cls#%08lX"),t.LowPart);
WNDCLASS wcls={ClsStyle, WProc, 0, 0, ::GetModuleHandle(0), 0, ::LoadCursor(0, CurName),
::CreateSolidBrush(ClrBack), 0, name}; // GetModuleHandle : renvoie le handle du module principal, si on a plusieurs dll on met le nom du module au lieu de 0 // name : nom du modele/de la classe de fenetre
ClsAtom=::RegisterClass(&wcls);
}

~CClsWind(){
if(ClsAtom){ // si la ressource n'est pas nulle
::UnregisterClass((LPCTSTR)ClsAtom, ::GetModuleHandle(0));
}
}

bool IsValid() const {return ClsAtom != 0;}

operator LPCTSTR() const {return (LPCTSTR)ClsAtom;}
};



class CWind
{
  CWind(const CWind&){}
  CWind& operator=(const CWind&){return *this;}
public:
	static const DWORD DEF_STYLE = WS_VISIBLE | WS_OVERLAPPEDWINDOW; // style de la fenetre // visible n'est pas dans overlapped windows donc on doit le rajouter (pcq y'a plein de fenetres cachees)

protected:
	static RECT DefRect;
	static CClsWind DefClsWind;
	HWND m_hWnd;
	CClsWind LocCls; // on l'utilise si l'utilisateur ne nous fournit pas de l'exterieur un modele de fenetre
	static CWind* copy_this;//attribut static qui garde une copie de l objet que je viens de créer
	WNDPROC defproc; //procédure par défaut ou procédure venant de l'extérieur, incontrollée
	bool is_main; //suis-je une fenetre principale 
  virtual LRESULT WmPaint(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmTimer(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmClose(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmCommand(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmCreate(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmKeyUp(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmKeyDown(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmLButtonDown(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmMButtonDown(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmRButtonDown(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmLButtonUp(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmMButtonUp(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmRButtonUp(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmMouseMove(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
  virtual LRESULT WmDropFiles(HWND hWnd, WPARAM wP, LPARAM lP) { return -1;}
public:
  void SetMain(bool _is_main){is_main=_is_main;}
  bool IsMain()const {return is_main;}
	HWND GetHandle() const{ return m_hWnd; }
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


// CTOR #1: pour les fenetres principales
CWind(LPCTSTR name=_T("") /* titre vide */,  const RECT* pR=0, DWORD WndStyle=DEF_STYLE, DWORD WndExStyle=0, LPCTSTR ClsName=0, WORD MenuID=0 ) : m_hWnd(0), defproc(::DefWindowProc), is_main(true)
{
	copy_this= this;
	if(!ClsName) ClsName=DefClsWind;
	if(!pR) pR=&DefRect;
	m_hWnd=::CreateWindowEx(WndExStyle, ClsName, name, WndStyle, pR->left, pR->top, pR->right, pR->bottom, 0,
	(MenuID ? ::LoadMenu(::GetModuleHandle(0), MAKEINTRESOURCE(MenuID)) : 0), ::GetModuleHandle(0), 0);
	::SetWindowLongPtr(m_hWnd, GWLP_USERDATA, (LONG_PTR)this);
	if(ClsName != DefClsWind)
	{
		WNDPROC proc = (WNDPROC)::GetWindowLongPtr(m_hWnd, GWLP_WNDPROC);
		if(proc != WndProc)//meth static
		{
			defproc = proc ;
			::SetWindowLongPtr(m_hWnd, GWLP_WNDPROC, (LONG_PTR)WndProc);
		}
	}
		//mise en place de la procédure, chgt d adrresse
		//hacking, on remplace l adresse d arrivee par notre addresse à nous
}

// A FAIRE : 2 CONSTRUCTEUR :
// CTOR #2: pour les fenetres enfants (ChildID de l'enfant, Parent est la fenetre mere)
CWind(CWind* Parent, WORD ChildID, LPCTSTR name=_T("") /* titre vide */, const RECT* pR=0,DWORD WndStyle=DEF_STYLE, DWORD WndExStyle=0, LPCTSTR ClsName=0): m_hWnd(0), defproc(::DefWindowProc), is_main(false)
{
	copy_this= this;
	if(!ClsName)ClsName=DefClsWind;
	if(!pR) pR=&DefRect;
	m_hWnd=::CreateWindowEx(WndExStyle, ClsName, name, WndStyle, pR->left, pR->top, pR->right, pR->bottom,(Parent ? Parent->m_hWnd:0),(HMENU)ChildID,::GetModuleHandle(0),0);
	::SetWindowLongPtr(m_hWnd, GWLP_USERDATA, (LONG_PTR)this);
	if(ClsName != DefClsWind)
	{
		WNDPROC proc = (WNDPROC)::GetWindowLongPtr(m_hWnd, GWLP_WNDPROC);
		if(proc != WndProc)//meth static
		{
			defproc = proc ;
			::SetWindowLongPtr(m_hWnd, GWLP_WNDPROC, (LONG_PTR)WndProc);
		}
	}

}

// CTOR #3: pour les fenetres principales "speciales", on donne la couleur et le style de la classe
CWind(COLORREF color, LPCTSTR name=_T("") /* titre vide */, const RECT* pR=0, DWORD WndStyle=DEF_STYLE, DWORD WndExStyle=0, UINT ClsStyle=CClsWind::DEF_STYLE, WORD MenuID=0)
: m_hWnd(0), LocCls(WndProc, ClsStyle, color),defproc(::DefWindowProc), is_main(true)//pas besoin de se hacker soit meme car LocCls fait appel à WndProc
{
	copy_this= this;
	if(!pR) pR=&DefRect;
	m_hWnd=::CreateWindowEx(WndExStyle, LocCls, name, WndStyle, pR->left, pR->top, pR->right, pR->bottom, 0,
	(MenuID ? ::LoadMenu(::GetModuleHandle(0), MAKEINTRESOURCE(MenuID)) : 0), ::GetModuleHandle(0), 0);
	::SetWindowLongPtr(m_hWnd, GWLP_USERDATA, (LONG_PTR)this);
}

virtual ~CWind(){ /* 1 des 2 parametres est une ressource : le handle*/if(m_hWnd /* si la fenetre a deja ete creee */ && ::IsWindow(m_hWnd)) /* au cas ou on a un handle mais pas de fenetre (la fenetre peut avoir ete detruite) */
{::DestroyWindow(m_hWnd);}
				}

// HWND->this avc typecast
//this->w_hwnd

 

	LRESULT  WndMeth (HWND hWnd, UINT msgID, WPARAM wP, LPARAM lP)
	{
#ifdef USE_CONSOLE
	printf("WndMeth: msg=%041X, hWnd=%p, wP=%p, lP=%p\n", msgID, hWnd, wP, lP);
#endif
    LRESULT res=-1;
    switch(msgID)
    {
		case WM_PAINT:       res=WmPaint(hWnd,wP,lP); break;
		case WM_TIMER:       res=WmTimer(hWnd,wP,lP); break;
		case WM_CLOSE:       res=WmClose(hWnd,wP,lP); break;
		case WM_COMMAND:     res=WmCommand(hWnd,wP,lP); break;
		case WM_CREATE:      res=WmCreate(hWnd,wP,lP); break;
		case WM_KEYUP:       res=WmKeyUp(hWnd,wP,lP); break;
		case WM_KEYDOWN:     res=WmKeyDown(hWnd,wP,lP); break;
		case WM_LBUTTONDOWN: res=WmLButtonDown(hWnd,wP,lP); break;
		case WM_MBUTTONDOWN: res=WmMButtonDown(hWnd,wP,lP); break;
		case WM_RBUTTONDOWN: res=WmRButtonDown(hWnd,wP,lP); break;
		case WM_LBUTTONUP:   res=WmLButtonUp(hWnd,wP,lP); break;
		case WM_MBUTTONUP:   res=WmMButtonUp(hWnd,wP,lP); break;
		case WM_RBUTTONUP:   res=WmRButtonUp(hWnd,wP,lP); break;
		case WM_MOUSEMOVE:   res=WmMouseMove(hWnd,wP,lP); break;
		case WM_DROPFILES:   res=WmDropFiles(hWnd,wP,lP); break; 
		case WM_DESTROY: if(is_main){m_hWnd = 0; ::PostQuitMessage(0);} break; //bien pr fenetre princippale mais chiant pr un boutton de tt fermer, donc ajout d un attribut bool
		
     
    }
	return res== 0 ? res : defproc(hWnd,msgID,wP,lP);

}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT msgID, WPARAM wP, LPARAM lP) //une création de fenetre dure longtemps comme malloc(). Pour controller le plus tot possible la reception des messages (mes de naissance de wnd)
    {
#ifdef USE_CONSOLE
	printf("WndProc: msg=%041X, hWnd=%p, wP=%p, lP=%p\n", msgID, hWnd, wP, lP);
#endif
	
	CWind* my_this = (CWind*)::GetWindowLongPtr(hWnd, GWLP_USERDATA);
	if(my_this == 0 && copy_this != 0)
		::SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)(my_this=copy_this)); //meth static donc this n existe pas -> copy_this
	copy_this =0;
	return my_this ? my_this->WndMeth( hWnd,  msgID,  wP, lP) : ::DefWindowProc(hWnd,  msgID,  wP, lP); //protection de protection

    //LRESULT res=0;
    //switch(msgID)
    //{

    //  case WM_DESTROY: ::PostQuitMessage(0); break;
    //  default: res=::DefWindowProc(hWnd,msgID,wP,lP);
    //}
    //return res;
    }
    static int MsgLoop() // boucle de messages pour toutes les fenêtres
    {
    MSG msg;
      while(::GetMessage(&msg, 0, 0, 0))
      {
#ifdef USE_CONSOLE
printf("MsgLoop: msg=%041X, hWnd=%p, wP=%p, lP=%p\n", msg.message, msg.hwnd, msg.wParam, msg.lParam);
#endif
        ::TranslateMessage(&msg);
::DispatchMessage(&msg); // envoie chaque message aux concernés
      }
      return (int) msg.wParam;
    }
};

__declspec(selectany) RECT CWind::DefRect={0, 0, CW_USEDEFAULT, CW_USEDEFAULT};
__declspec(selectany) CClsWind CWind::DefClsWind(CWind::WndProc); // ne pas mettre ::DefWindowProc pcq sinon la classe elle fait que copier ce que windows definit
__declspec(selectany) CWind* CWind::copy_this=0;
#endif