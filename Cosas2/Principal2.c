#include <windows.h>
#include <windowsx.h>
#include "../Win/DefGeneral.h"
#include "Escalar.h"
#include "VNT.h"
#include "ObjetosGDI.h"
#include "Dibujo.h"
#include "DefPrincipal.h"
#include "ParaEstiloConsola.c"
#include <stdio.h>
#include <inttypes.h>


LRESULT CALLBACK Procedimientos(
    HWND HandleVentana,
    UINT Mensaje,
    WPARAM wParam,
    LPARAM lParam
);

typedef enum {
    ESTADO_MENU,
    ESTADO_OTROS,
    ESTADO_JUEGO,
    ESTADO_ANIMACIONES
} ESTADO_GLOBAL;
typedef enum {
    SUBESTADO_PRINCIPAL,
    SUBESTADO_NUEVO_JUEGO,
    SUBESTADO_GUARDADOS,
    SUBESTADO_AUTOR,
    
    SUBESTADO_EASTEREGG,
    SUBESTADO_LOGROS,
    SUBESTADO_AJUSTES,

    // apartir de aquí no sé como continuar.
} SUBESTADO_GLOBAL;

ESTADO_GLOBAL ESTADO = ESTADO_MENU;
SUBESTADO_GLOBAL SUBESTADO = SUBESTADO_PRINCIPAL;






int WinMain(
    HINSTANCE hInstance, 
    HINSTANCE hPrevInstance, 
    LPSTR lpCmdLine, 
    int nShowCmd
) {
    SetProcessDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
    );

    WNDCLASSEXA Clase = {0};

    Clase.cbSize = sizeof(WNDCLASSEXA);
    Clase.lpszClassName = "VNT1";
    Clase.lpfnWndProc = Procedimientos;
    Clase.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    Clase.hInstance = hInstance;

    ATOM Registro = RegisterClassExA(&Clase);

    if (Registro == 0) {
        return 1001;
    }

    HWND Ventana = CreateWindowExA(
        0,
        "VNT1",
        "ArchNovel Facilities",
        WS_POPUP,
        0,
        0,
        0,
        0,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (Ventana == NULL) {
        UnregisterClassA("VNT1", hInstance);
        return 1002;
    }

    {
        ESCALAR_VNT_PARAMS params = {0};
        params.POS_X = 130;
        params.POS_Y = 80;
        params.TAM_X = LARGO_VNT;
        params.TAM_Y = ALTO_VNT;
        params.REDONDEAR_ESQUINAS = ESCALAR_CON_DPI;
        params.INICIALIZAR_DPI = ESCALAR_CON_DPI;
        params.EN_PROCEDIMIENTOS_DE_VNT__WM_DPICHANGED = No;
        params.MANEJADOR_DE_VNT = Ventana;
        params.Campo_redondeo.ALTO_DE_LA_ELIPSE = REDONDEADO;
        params.Campo_redondeo.ANCHO_DE_LA_ELIPSE = REDONDEADO;
    
        RET Salida = EscalarVentana(&params);
        
        if (Salida.RET_FUNCION != 0) {
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return 1003;
        }
    }
    
    {
        U32 Error32 = CrearLosObjetosDinamicos();
        if (Error32 != 0) {
            char Texto[100] = {0};
                    
            sprintf(Texto, "Error: %" PRIu32, Error32);
            
            MessageBoxA(
                NULL,
                Texto,
                "DibujarBarraSuperior",
                MB_OK | MB_ICONERROR
            );

            if (ListaEstilo != NULL) {
                BorrarLista(&ListaEstilo);
            }
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return 1004;
        }
    }

    ShowWindow(Ventana, nShowCmd);

    MSG Mensaje;

    while (1) {
        WINBOOL Salida = GetMessageA(&Mensaje, NULL, 0, 0);

        if (Salida == 0) {
            break;
        } else if (Salida < 0) {
            DestroyWindow(Ventana);

            UnregisterClassA("VNT1", hInstance);
            BorrarLista(&ListaEstilo);
            return 1005;
        }
        
        TranslateMessage(&Mensaje);
        DispatchMessageA(&Mensaje);
    }
    
    UnregisterClassA("VNT1", hInstance);
    BorrarLista(&ListaEstilo);
    return 0;
}















LRESULT CALLBACK Procedimientos(
    HWND HandleVentana,
    UINT Mensaje,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (Mensaje)
    {
        case WM_DPICHANGED: {
            ESCALAR_VNT_PARAMS params = {
                .MANEJADOR_DE_VNT = (MANEJADOR)HandleVentana,
                .INICIALIZAR_DPI = ESCALAR_CON_DPI,
                .REDONDEAR_ESQUINAS = ESCALAR_CON_DPI,
                .Campo_redondeo.ALTO_DE_LA_ELIPSE = REDONDEADO,
                .Campo_redondeo.ANCHO_DE_LA_ELIPSE = REDONDEADO,
                .EN_PROCEDIMIENTOS_DE_VNT__WM_DPICHANGED = Si,
                .Campo_Procedimientos.Ptr_LPARAM = &lParam,
                .Campo_Procedimientos.Ptr_WPARAM = &wParam,
                .Campo_Procedimientos.UTILIZAR_LPARAM = Si
            };
            RET Error = EscalarVentana(&params);

            if (Error.RET_FUNCION != 0) {
                DestroyWindow(HandleVentana);
                return 1;
            }

            // RESTAURAR OBJETOS DPI:
            U32 Error32 = ActualizarObjetosConDPI();
            if (Error32 != 0) {
                char Texto[100] = {0};
                    
                sprintf(Texto, "Error: %" PRIu32, Error32);
                
                MessageBoxA(
                    NULL,
                    Texto,
                    "DibujarBarraSuperior",
                    MB_OK | MB_ICONERROR
                );
                
                DestroyWindow(HandleVentana);
                return 1;
            }

            RepintarAreaCliente(HandleVentana);
        } return 0;
        
        case WM_PAINT: {
            PAINTSTRUCT pintura = {0};
            #define Limpiar do{EndPaint(HandleVentana, &pintura);DestroyWindow(HandleVentana);return 1;}while(0);

            HDC contexto =
            BeginPaint(HandleVentana, &pintura);
                /* NIVEL DE PRIORIDAD DE PINTADO */
                MANEJADOR PincelNull = NULL;
                MANEJADOR LapizNull = NULL;
                { // Obtener los objetos nulos
                    RETLeerLista Nodo = {0};
                    Nodo = LeerNodo(ListaEstilo, ListaEstilo_PincelNull);
                    if (
                        Nodo.RET_FUNCION != 0
                    ) {
                        Limpiar
                    } else {PincelNull = Nodo.Lista.OBJETO;}
                    Nodo = LeerNodo(ListaEstilo, ListaEstilo_LapizNull);
                    if (
                        Nodo.RET_FUNCION != 0
                    ) {
                        Limpiar
                    } else {LapizNull = Nodo.Lista.OBJETO;}
                }
                { // NIVEL: Bajo
                    OBJETOS_CTX ObjetosContexto = {0};
                    RETSelecRest Selec = {0};
                    mOBJETOS mObjetos = {0};
                    RETLeerLista Nodo = {0};
                    U8 ErrDib = 0;
                    Nodo = LeerNodo(ListaEstilo, ListaEstilo_PincelFondo);
                    if (
                        Nodo.RET_FUNCION != 0
                    ) {
                        Limpiar
                    }
                    mObjetos.PINCEL = Nodo.Lista.OBJETO;
                    mObjetos.LAPIZ = LapizNull;
                    Selec = Seleccionar(contexto, mObjetos, &ObjetosContexto);
                    if (Selec.RET_FUNCION != 0) {
                        Limpiar
                    }
                    ErrDib = DibujarRect(
                        contexto,
                        (COORD_INT){0,0},
                        (COORD_INT){LARGO_VNT,ALTO_VNT},
                        0, 0, ESCALAR_CON_DPI
                    );
                    if (ErrDib != 0) {
                        Limpiar
                    }
                    Selec = Restaurar(contexto, &ObjetosContexto);
                    if (Selec.RET_FUNCION != 0) {
                        Limpiar
                    }
                }

                /*  NIVEL: Intermedio en donde se separará en distintos
                    estados (declarados globalmente) en donde se indicará los
                    escenarios en donde se encuentra el juego para mostrar. (Apenas una idea)

                    Cómo creo que sería:

                    if (ESTADO_GLOBAL == ESCN_MENU_PRINCIPAL) {
                        // dentro abría sub estado en el contexto del estado global:
                        ...

                        if (SUBESTADO_GLOBAL == AJUSTES) {
                            ...
                        } else if (SUBESTADO_GLOBAL == EASTEREGG) {
                            ...
                        } else if (SUBESTADO_GLOBAL == MENU) {
                            ...
                        } else if (SUBESTADO_GLOBAL == PREMIOS) {
                            ...
                        }

                        ...
                    } else if (ESTADO_GLOBAL == ESCN_JUEGO) {
                        ...
                    } else if (ESTADO_GLOBAL == ESCN_ANIMACIONES) {
                        // pero para esto debería reemplazar el ciclo de vida
                        // de la aplicación en WinMain
                    }
                */

                U32 Error32 = DibujarBarraSuperior(
                    contexto,
                    PincelNull,
                    LapizNull
                );
                if (Error32 != 0) {
                    char Texto[100] = {0};
                    
                    sprintf(Texto, "Error: %" PRIu32, Error32);
                    
                    MessageBoxA(
                        NULL,
                        Texto,
                        "DibujarBarraSuperior",
                        MB_OK | MB_ICONERROR
                    );
                    
                    EndPaint(HandleVentana, &pintura);
                    DestroyWindow(HandleVentana);
                    return 0;
                }
                    

                // NIVEL: ExtraSuperior si algún día haga un cursor personalizado.

            EndPaint(HandleVentana, &pintura);
        } return 0;

        case WM_SETCURSOR: {

            RETCursor retorno = {0};
            U8 Bandera = OPCursor_OBTENER_INFO_POS;

            if (ESCALAR_CON_DPI) {
                Bandera |= OPCursor_POS_LOGICA_VNT;
            }

            retorno = Cursor(
                Bandera, 
                (MANEJADOR)HandleVentana, 
                0
            );

            if (retorno.RETORNO_FUNCION.RET_FUNCION != 0) {
                return FALSE;
            }
            CURSOR_POS posicion = retorno.Campo_info.Ventana;

            if (posicion.POS_Y < ALTO_AREA_PANEL_SUP) {
                // Mejorar la posicion del mouse.
                if (posicion.POS_X > BOTON_MINIMIZAR_X && posicion.POS_X <= LARGO_AREA_PANEL_SUP-5) {
                    retorno = Cursor(OPCursor_CAMBIAR_CURSOR, NULL, Cursor_MANO);
                } else if (posicion.POS_X <= BOTON_MINIMIZAR_X) {
                    retorno = Cursor(OPCursor_CAMBIAR_CURSOR, NULL, Cursor_MOVER);
                } else {
                    retorno = Cursor(OPCursor_CAMBIAR_CURSOR, NULL, Cursor_NORMAL);
                }

                if (retorno.RETORNO_FUNCION.RET_FUNCION != 0) {
                    return FALSE;
                }
            } else {
                retorno = Cursor(OPCursor_CAMBIAR_CURSOR, NULL, Cursor_NORMAL);
                if (retorno.RETORNO_FUNCION.RET_FUNCION != 0) {
                    return FALSE;
                }
            }
        } return TRUE;

        case WM_LBUTTONDOWN: {
        } return 0;

        case WM_DESTROY: {
            PostQuitMessage(0);
        } return 0;
    
        default:
            return DefWindowProcA(
                HandleVentana,
                Mensaje,
                wParam,
                lParam
            );
    }
}
