#include <windows.h>
#include <windowsx.h>
#include "../Win/DefGeneral.h"
#include "Escalar.h"
#include "VNT.h"
#include "ObjetosGDI.h"
#include "Dibujo.h"
#include <stdio.h>

#define ALTO_VNT  620
#define LARGO_VNT 820
#define REDONDEADO 35

#define ESCALAR_CON_DPI Si

COORD_INT const Punto1VNT = {
    .X = 2-1,
    .Y = 2-1
};
COORD_INT const Punto2VNT = {
    .X = 818,
    .Y = 618
};


#define ALTO_AREA_PANEL_SUP  45
#define LARGO_AREA_PANEL_SUP (LARGO_VNT)

#define BOTON_MINIMIZAR_X (LARGO_VNT - 110)
#define BOTON_MINIMIZAR_Y (ALTO_AREA_PANEL_SUP)

#define BOTON_CERRAR_X  (LARGO_VNT - 55)
#define BOTON_CERRAR_Y  (ALTO_AREA_PANEL_SUP)

#define POS_X_TITULO 20
#define POS_Y_TITULO (ALTO_AREA_PANEL_SUP - 28)
#define POS_X_MINIMIZAR_TXT (BOTON_MINIMIZAR_X+20)
#define POS_Y_MINIMIZAR_TXT 15
#define POS_X_CERRAR_TXT (BOTON_CERRAR_X+18)
#define POS_Y_CERRAR_TXT 18

#define ListaEstilo_PINCEL_NULL     0
#define ListaEstilo_LAPIZ_NULL      1
#define ListaEstilo_ColorFondoV     2
#define ListaEstilo_ColorBarraV     3
#define ListaEstilo_ColorFondoA     4
#define ListaEstilo_ColorBarraA     5
#define ListaEstilo_ColorDelimV     6
#define ListaEstilo_ColorDelimA     7

#define Lista_1_Borde           0
#define Lista_1_Fuente_Txt      1
#define Lista_1_Fuente_Simb     2

LISTA_OBJ *ListaEstilo = NULL;
LISTA_OBJ *Lista_1 = NULL;

#define DelimV  ColorRVA(0, 230, 50)
#define DelimA  ColorRVA(0, 50, 230)
#define TextoV  ColorRVA(0, 230, 50)
#define TextoA  ColorRVA(0, 50, 230)

LRESULT CALLBACK Procedimientos(
    HWND HandleVentana,
    UINT Mensaje,
    WPARAM wParam,
    LPARAM lParam
);

HBRUSH ColorPnlSup = NULL;
HBRUSH ColorFnd    = NULL;
HPEN LapizDelim    = NULL;
Bool_t ESTILO_VERDE = Si;

void Estilo(
    Bool_t VERDE
) {
    if (VERDE == Si) {
        ColorPnlSup = LeerNodo(ListaEstilo, ListaEstilo_ColorBarraV).Lista.OBJETO;
        ColorFnd = LeerNodo(ListaEstilo, ListaEstilo_ColorFondoV).Lista.OBJETO;
        LapizDelim = LeerNodo(ListaEstilo, ListaEstilo_ColorDelimV).Lista.OBJETO;
        ESTILO_VERDE = Si;
    } else {
        ColorPnlSup = LeerNodo(ListaEstilo, ListaEstilo_ColorBarraA).Lista.OBJETO;
        ColorFnd = LeerNodo(ListaEstilo, ListaEstilo_ColorFondoA).Lista.OBJETO;
        LapizDelim = LeerNodo(ListaEstilo, ListaEstilo_ColorDelimA).Lista.OBJETO;
        ESTILO_VERDE = No;
    }
}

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
        NULL,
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
            char texto[100] = {0};

            sprintf(texto, "Error EscalarVentana:\nRet: %x\nErrOs: %lu", Salida.RET_FUNCION, Salida.RET_GetLastError);

            MessageBoxA(
                NULL,
                texto,
                "ERROR",
                MB_OK | MB_ICONERROR
            );

            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return 1003;
        }
    }

    {
        CREAR_PARAMS parametros = {0};

        ///////////////////////////////////////////////////////////////////7
        ///////////////////////////////////////////////////////////////////7
        // PINCEL Y LAPIZ NULL:
        parametros.OBJETO_A_CREAR = OBJETO_PINCEL;
        parametros.Campo_Objetos.Pincel.COLOR_RVA = NULL;
        parametros.Campo_Objetos.Pincel.TIPO = TIPO_PINCEL_TRAMO_NULL;
        RETCrearExt Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return Ret.RET_Crear.RET_FUNCION;
        }

        ZeroMemory(&parametros, sizeof(CREAR_PARAMS));

        parametros.OBJETO_A_CREAR = OBJETO_LAPIZ;
        parametros.Campo_Objetos.Lapiz.COLOR_RVA = NULL;
        parametros.Campo_Objetos.Lapiz.ESCALAR = No;
        parametros.Campo_Objetos.Lapiz.GROSOR = 0;
        parametros.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_NULL;
        Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            BorrarLista(&ListaEstilo);
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return Ret.RET_Crear.RET_FUNCION;
        }
        ///////////////////////////////////////////////////////////////////7
        ///////////////////////////////////////////////////////////////////7

        ZeroMemory(&parametros, sizeof(CREAR_PARAMS));

        // COLOR VERDE:
        parametros.OBJETO_A_CREAR = OBJETO_PINCEL;
        parametros.Campo_Objetos.Pincel.TIPO = TIPO_PINCEL_SOLIDO;
        parametros.Campo_Objetos.Pincel.COLOR_RVA = ColorRVA(0, 20, 5);
        Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            if (
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
            ) {
                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
            }
            BorrarLista(&ListaEstilo);
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return Ret.RET_Crear.RET_FUNCION;
        }
        
        parametros.Campo_Objetos.Pincel.COLOR_RVA = ColorRVA(0, 5, 2);
        Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            if (
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
            ) {
                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
            }
            BorrarLista(&ListaEstilo);
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return Ret.RET_Crear.RET_FUNCION;
        }
        
        parametros.Campo_Objetos.Pincel.COLOR_RVA = ColorRVA(0, 5, 20);
        Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            if (
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
            ) {
                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
            }
            BorrarLista(&ListaEstilo);
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return Ret.RET_Crear.RET_FUNCION;
        }
        
        parametros.Campo_Objetos.Pincel.COLOR_RVA = ColorRVA(0, 2, 5);
        Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            if (
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
            ) {
                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
            }
            BorrarLista(&ListaEstilo);
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return Ret.RET_Crear.RET_FUNCION;
        }

        ///////////////////////////////////////////////////////////////////7
        ///////////////////////////////////////////////////////////////////7
        
        ZeroMemory(&parametros, sizeof(CREAR_PARAMS));

        // DELIMITADORES:
        parametros.OBJETO_A_CREAR = OBJETO_LAPIZ;
        parametros.Campo_Objetos.Lapiz.COLOR_RVA = DelimV;
        parametros.Campo_Objetos.Lapiz.ESCALAR = ESCALAR_CON_DPI;
        parametros.Campo_Objetos.Lapiz.GROSOR = 1;
        parametros.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_SOLIDO;
        Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            if (
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
            ) {
                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
            }
            BorrarLista(&ListaEstilo);
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return Ret.RET_Crear.RET_FUNCION;
        }

        parametros.Campo_Objetos.Lapiz.COLOR_RVA = DelimA;
        Ret = CrearExt(&parametros, &ListaEstilo);
        if (Ret.RET_FUNCION_EXT != 0) {
            if (
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
            ) {
                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
            }
            BorrarLista(&ListaEstilo);
            DestroyWindow(Ventana);
            UnregisterClassA("VNT1", hInstance);
            return Ret.RET_Crear.RET_FUNCION;
        }
    }

    ShowWindow(Ventana, nShowCmd);

    MSG Mensaje;

    while (1) {
        WINBOOL Salida = GetMessageA(&Mensaje, NULL, 0, 0);

        if (Salida == 0) {
            break;
        } else if (Salida < 0) {
            DWORD Error = GetLastError();

            char texto[100] = {0};

            sprintf(texto, "Error GetMessageA:\nErrOs: %lu", Error);

            MessageBoxA(
                NULL,
                texto,
                "ERROR",
                MB_OK | MB_ICONERROR
            );

            DestroyWindow(Ventana);

            UnregisterClassA("VNT1", hInstance);
            BorrarLista(&ListaEstilo);
            BorrarLista(&Lista_1);
            return 1004;
        }
        
        TranslateMessage(&Mensaje);
        DispatchMessageA(&Mensaje);
    }
    
    UnregisterClassA("VNT1", hInstance);
    BorrarLista(&ListaEstilo);
    BorrarLista(&Lista_1);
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
                char texto[100] = {0};

                sprintf(texto, "Error EscalarVentana:\nRet: %x\nErrOs: %lu", Error.RET_FUNCION, Error.RET_GetLastError);

                MessageBoxA(
                    NULL,
                    texto,
                    "ERROR",
                    MB_OK | MB_ICONERROR
                );

                DestroyWindow(HandleVentana);
                return 0;
            }

            // RESTAURAR OBJETOS DPI:
            { // ListaEstilo: 
                CREAR_PARAMS parametros = {0};
                RETCrearExt Ret;
                U8 RetElim;
                parametros.OBJETO_A_CREAR = OBJETO_LAPIZ;
                parametros.Campo_Objetos.Lapiz.COLOR_RVA = DelimV;
                parametros.Campo_Objetos.Lapiz.ESCALAR = ESCALAR_CON_DPI;
                parametros.Campo_Objetos.Lapiz.GROSOR = 1;
                parametros.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_SOLIDO;
                Ret = CrearExt(&parametros, &ListaEstilo);
                if (Ret.RET_FUNCION_EXT != 0) {
                    if (
                        Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                        Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
                    ) {
                        DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
                    }
                    DestroyWindow(HandleVentana);
                    return 1;
                }

                parametros.Campo_Objetos.Lapiz.COLOR_RVA = DelimA;
                Ret = CrearExt(&parametros, &ListaEstilo);
                if (Ret.RET_FUNCION_EXT != 0) {
                    if (
                        Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                        Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
                    ) {
                        DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
                    }
                    DestroyWindow(HandleVentana);
                    return 1;
                }
                
                RetElim = EliminarNodo(
                    &ListaEstilo,
                    ListaEstilo_ColorDelimV
                );
                if (RetElim != 0) {
                    DestroyWindow(HandleVentana);
                }

                RetElim = EliminarNodo(
                    &ListaEstilo,
                    ListaEstilo_ColorDelimA
                );
                if (RetElim != 0) {
                    DestroyWindow(HandleVentana);
                }
            }
            { // Lista_1:
                U8 RetElim = 0;
                RetElim = BorrarLista(&Lista_1);
                if (RetElim != 0) {
                    DestroyWindow(HandleVentana);
                }

                CREAR_PARAMS params = {0};
                RETCrearExt Ret;

                // BORDE
                params.OBJETO_A_CREAR = OBJETO_LAPIZ;
                params.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_SOLIDO;
                params.Campo_Objetos.Lapiz.GROSOR = 8;
                params.Campo_Objetos.Lapiz.ESCALAR = ESCALAR_CON_DPI;

                params.Campo_Objetos.Lapiz.COLOR_RVA = ColorRVA(5, 5, 5);
                Ret = CrearExt(&params, &Lista_1);
                if (Ret.RET_FUNCION_EXT != 0) {
                    if (
                        Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                        Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
                    ) {
                        DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
                    }
                    DestroyWindow(HandleVentana);
                    return 1;
                }

                ZeroMemory(&params, sizeof(CREAR_PARAMS));

                // FUENTES
                params.OBJETO_A_CREAR = OBJETO_FUENTE;
                params.Campo_Objetos.Fuente.ESCALAR = ESCALAR_CON_DPI;
                params.Campo_Objetos.Fuente.ALTURA = -18;
                params.Campo_Objetos.Fuente.TIPO = Monospace__Lucida_Console;
                params.Campo_Objetos.Fuente.GROSOR_TIPOGRAFICO = GROSOR_FUENTE_MEDIA;
                Ret = CrearExt(&params, &Lista_1);
                if (Ret.RET_FUNCION_EXT != 0) {
                    DestroyWindow(HandleVentana);
                    return 1;
                }
                
                params.Campo_Objetos.Fuente.GROSOR_TIPOGRAFICO = GROSOR_FUENTE_GRUESA;
                Ret = CrearExt(&params, &Lista_1);
                if (Ret.RET_FUNCION_EXT != 0) {
                    DestroyWindow(HandleVentana);
                    return 1;
                }
            }

        } return 0;
        
        case WM_PAINT: {
            PAINTSTRUCT pintura = {0};

            Estilo(ESTILO_VERDE);

            HDC contexto =
            BeginPaint(HandleVentana, &pintura);
                /* NIVEL DE PRIORIDAD DE PINTADO */
                { // NIVEL: Bajo
                    RECT area = {
                        0, 0,
                        Escala(LARGO_VNT, OP_ESCALAR | OP_RINT | OP_DPIX).RINT,
                        Escala(ALTO_VNT, OP_ESCALAR | OP_RINT | OP_DPIY).RINT,
                    };

                    FillRect(
                        contexto, &area, ColorFnd
                    );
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

                { // seccion de la barra superior:
                    if (Lista_1 == NULL) {
                        CREAR_PARAMS params = {0};
                        RETCrearExt Ret;

                        // BORDE
                        params.OBJETO_A_CREAR = OBJETO_LAPIZ;
                        params.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_SOLIDO;
                        params.Campo_Objetos.Lapiz.GROSOR = 8;
                        params.Campo_Objetos.Lapiz.ESCALAR = ESCALAR_CON_DPI;

                        params.Campo_Objetos.Lapiz.COLOR_RVA = ColorRVA(5, 5, 5);
                        Ret = CrearExt(&params, &Lista_1);
                        if (Ret.RET_FUNCION_EXT != 0) {
                            if (
                                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
                                Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
                            ) {
                                DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
                            }
                            
                            EndPaint(HandleVentana, &pintura);
                            DestroyWindow(HandleVentana);
                            return 1;
                        }

                        ZeroMemory(&params, sizeof(CREAR_PARAMS));

                        // FUENTES
                        params.OBJETO_A_CREAR = OBJETO_FUENTE;
                        params.Campo_Objetos.Fuente.ESCALAR = ESCALAR_CON_DPI;
                        params.Campo_Objetos.Fuente.ALTURA = -18;
                        params.Campo_Objetos.Fuente.TIPO = Monospace__Lucida_Console;
                        params.Campo_Objetos.Fuente.GROSOR_TIPOGRAFICO = GROSOR_FUENTE_MEDIA;
                        Ret = CrearExt(&params, &Lista_1);
                        if (Ret.RET_FUNCION_EXT != 0) {
                            EndPaint(HandleVentana, &pintura);
                            DestroyWindow(HandleVentana);
                            return 1;
                        }
                        
                        params.Campo_Objetos.Fuente.GROSOR_TIPOGRAFICO = GROSOR_FUENTE_GRUESA;
                        Ret = CrearExt(&params, &Lista_1);
                        if (Ret.RET_FUNCION_EXT != 0) {
                            EndPaint(HandleVentana, &pintura);
                            DestroyWindow(HandleVentana);
                            return 1;
                        }


                    }

                    { // COLOR DE LA BARRA SUPERIOR Y FONDO:
                        RECT area = {
                            0, 0,
                            Escala(LARGO_AREA_PANEL_SUP, OP_ESCALAR | OP_DPIX | OP_RINT).RINT,
                            Escala(ALTO_AREA_PANEL_SUP, OP_ESCALAR | OP_DPIY | OP_RINT).RINT
                        };
                        FillRect(contexto, &area, ColorPnlSup);
                    }

                    { // TEXTO Y DECORACIÓN:
                        OBJETOS_CTX Objetos_de_contexto = {0};
                        mOBJETOS Manejadores_de_objetos = {0};
                        RETSelecRest Ret = {0};


                        { // Texto:
                            U8 *Color_rva;
                            if (ESTILO_VERDE == Si) {
                                Color_rva = TextoV;
                            } else {
                                Color_rva = TextoA;
                            }

                            Manejadores_de_objetos.FUENTE = LeerNodo(Lista_1, Lista_1_Fuente_Txt).Lista.OBJETO;
                            Ret = Seleccionar(
                                (MANEJADOR)contexto,
                                Manejadores_de_objetos,
                                &Objetos_de_contexto
                            );
                            if (Ret.RET_FUNCION != 0) {
                                EndPaint(HandleVentana, &pintura);
                                DestroyWindow(HandleVentana);
                                return 0;
                            }

                            TextoVNT(
                                contexto,
                                "ArchNovel Facilities",
                                (COORD_INT){POS_X_TITULO, POS_Y_TITULO},
                                ESCALAR_CON_DPI,
                                Color_rva,
                                Si
                            );

                            Manejadores_de_objetos.FUENTE = LeerNodo(Lista_1, Lista_1_Fuente_Simb).Lista.OBJETO;
                            Ret = Seleccionar(
                                (MANEJADOR)contexto,
                                Manejadores_de_objetos,
                                &Objetos_de_contexto
                            );
                            if (Ret.RET_FUNCION != 0) {
                                EndPaint(HandleVentana, &pintura);
                                DestroyWindow(HandleVentana);
                                return 0;
                            }

                            TextoVNT(
                                contexto,
                                "_",
                                (COORD_INT){BOTON_MINIMIZAR_X, BOTON_MINIMIZAR_Y},
                                ESCALAR_CON_DPI,
                                Color_rva,
                                Si
                            );

                            TextoVNT(
                                contexto,
                                "X",
                                (COORD_INT){BOTON_CERRAR_X, BOTON_CERRAR_Y},
                                ESCALAR_CON_DPI,
                                Color_rva,
                                Si
                            );
                        }


                        { // Lineas:
                            Manejadores_de_objetos.LAPIZ = LapizDelim;
                            Ret = Seleccionar(
                                (MANEJADOR)contexto,
                                Manejadores_de_objetos,
                                &Objetos_de_contexto
                            );
                            if (Ret.RET_FUNCION != 0) {
                                EndPaint(HandleVentana, &pintura);
                                DestroyWindow(HandleVentana);
                                return 0;
                            }

                            DibujarLinea(
                                contexto, 
                                (COORD_INT){0, ALTO_AREA_PANEL_SUP}, 
                                (COORD_INT){LARGO_AREA_PANEL_SUP, ALTO_AREA_PANEL_SUP},
                                ESCALAR_CON_DPI
                            );
                            
                            DibujarLinea(
                                contexto, 
                                (COORD_INT){BOTON_MINIMIZAR_X, 0}, 
                                (COORD_INT){BOTON_MINIMIZAR_X, BOTON_MINIMIZAR_Y},
                                ESCALAR_CON_DPI
                            );
                            
                            DibujarLinea(
                                contexto, 
                                (COORD_INT){BOTON_CERRAR_X, 0}, 
                                (COORD_INT){BOTON_CERRAR_X, BOTON_CERRAR_Y},
                                ESCALAR_CON_DPI
                            );

                        }
                        { // Borde redondeado:
                            Manejadores_de_objetos.PINCEL = LeerNodo(ListaEstilo, ListaEstilo_PINCEL_NULL).Lista.OBJETO;
                            Manejadores_de_objetos.LAPIZ  = LeerNodo(Lista_1, Lista_1_Borde).Lista.OBJETO;
                            Ret = Seleccionar(
                                (MANEJADOR)contexto,
                                Manejadores_de_objetos,
                                &Objetos_de_contexto
                            );
                            if (Ret.RET_FUNCION != 0) {
                                EndPaint(HandleVentana, &pintura);
                                DestroyWindow(HandleVentana);
                                return 0;
                            }

                            DibujarRect(
                                contexto,
                                (COORD_INT){Punto1VNT.X, Punto1VNT.Y},
                                (COORD_INT){Punto2VNT.X, Punto2VNT.Y},
                                REDONDEADO, REDONDEADO,
                                ESCALAR_CON_DPI
                            );
                        }

                        Ret = Restaurar((MANEJADOR)contexto, &Objetos_de_contexto);
                        if (Ret.RET_FUNCION != 0) {
                            EndPaint(HandleVentana, &pintura);
                            DestroyWindow(HandleVentana);
                            return 0;
                        }
                    }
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
            if (ESTILO_VERDE == Si) {
                ESTILO_VERDE = No;
            } else {
                ESTILO_VERDE = Si;
            }
            RepintarAreaCliente(HandleVentana);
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
