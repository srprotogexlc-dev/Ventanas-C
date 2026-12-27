#include <windows.h>
#include <windowsx.h>
#include "../Win/DefGeneral.h"
#include "Escalar.h"
#include "VNT.h"
#include "ObjetosGDI.h"
#include "Dibujo.h"
#include "DefPrincipal.h"

typedef enum {
    // FxxxxEEOO
    // F = Función Globalizador del fallo.
    // E = Función Especifica o Especifico del fallo.
    // O = Operación del fallo.
    // FUNCION: CrearLosObjetosDinamicos(...):
        F1_CrearExt_1 = 100000001,
        F1_CrearExt_2,
        F1_CrearExt_3,
        F1_CrearExt_4,
        F1_CrearExt_5,
        F1_CrearExt_6,
        F1_CrearExt_7,
        F1_CrearExt_8,
    // FUNCION: ActualizarObjetosConDPI(...):
        F2_Crear_1 = 200000001,
        F2_SobreescribirNodo_1,
        F2_DeleteObject_1,
        F2_Crear_2,
        F2_SobreescribirNodo_2,
        F2_DeleteObject_2,
        F2_Crear_3,
        F2_SobreescribirNodo_3,
        F2_DeleteObject_3,
        F2_Crear_4,
        F2_SobreescribirNodo_4,
        F2_DeleteObject_4,
    // FUNCION: DibujarBarraSuperior(...):
        // Fondo de la barra superior
        F3_LeerNodo_1 = 300000001,
        F3_Seleccionar_1,
        F3_DibujarRect_1,
        F3_Restaurar_1,
        // Líneas divisorias
        F3_LeerNodo_2,
        F3_Seleccionar_2,
        F3_DibujarLinea_2_1,
        F3_DibujarLinea_2_2,
        F3_DibujarLinea_2_3,
        F3_Restaurar_2,
        // Texto y símbolos
        F3_LeerNodo_3_1,
        F3_Seleccionar_3_1,
        F3_TextoVNT_3_1,
        F3_LeerNodo_3_2,
        F3_Seleccionar_3_2,
        F3_TextoVNT_3_2,
        F3_TextoVNT_3_3,
        F3_Restaurar_3,
        // Bordes
        F3_LeerNodo_4,
        F3_Seleccionar_4,
        F3_DibujarRect_4,
        F3_Restaurar_4
    //

} ErrorEstiloConsola;

U32 CrearLosObjetosDinamicos() {
    CREAR_PARAMS parametros = {0};

    ///////////////////////////////////////////////////////////////////7
    ///////////////////////////////////////////////////////////////////7
    // PINCEL Y LAPIZ NULL:
    parametros.OBJETO_A_CREAR = OBJETO_PINCEL;
    parametros.Campo_Objetos.Pincel.COLOR_RVA = NULL;
    parametros.Campo_Objetos.Pincel.TIPO = TIPO_PINCEL_TRAMO_NULL;
    RETCrearExt Ret = CrearExt(&parametros, &ListaEstilo);
    if (Ret.RET_FUNCION_EXT != 0) {
        // no debemos borrarlo, es del sistema operativo.
        return F1_CrearExt_1+((Ret.RET_Crear.RET_FUNCION)*100);
    }
    
    ZeroMemory(&parametros, sizeof(CREAR_PARAMS));
    
    parametros.OBJETO_A_CREAR = OBJETO_LAPIZ;
    parametros.Campo_Objetos.Lapiz.COLOR_RVA = NULL;
    parametros.Campo_Objetos.Lapiz.ESCALAR = No;
    parametros.Campo_Objetos.Lapiz.GROSOR = 0;
    parametros.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_NULL;
    Ret = CrearExt(&parametros, &ListaEstilo);
    if (Ret.RET_FUNCION_EXT != 0) {
        // no debemos borrarlo, es del sistema operativo.
        return F1_CrearExt_2+((Ret.RET_Crear.RET_FUNCION)*100);
    }
    ///////////////////////////////////////////////////////////////////7
    ///////////////////////////////////////////////////////////////////7

    ZeroMemory(&parametros, sizeof(CREAR_PARAMS));

    // COLOR BARRA SUPERIOR Y FONDO:
    // Fondo:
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
        return F1_CrearExt_3+((Ret.RET_Crear.RET_FUNCION)*100);
    }
    
    // Barra superior:
    parametros.Campo_Objetos.Pincel.COLOR_RVA = ColorRVA(0, 5, 2);
    Ret = CrearExt(&parametros, &ListaEstilo);
    if (Ret.RET_FUNCION_EXT != 0) {
        if (
            Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
            Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
        ) {
            DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
        }
        return F1_CrearExt_4+((Ret.RET_Crear.RET_FUNCION)*100);
    }

    ///////////////////////////////////////////////////////////////////7
    ///////////////////////////////////////////////////////////////////7
    
    ZeroMemory(&parametros, sizeof(CREAR_PARAMS));

    // DELIMITADORES Y FUENTES:
    // Lineas delimitadora:
    parametros.OBJETO_A_CREAR = OBJETO_LAPIZ;
    parametros.Campo_Objetos.Lapiz.COLOR_RVA = TextoDelimV;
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
        return F1_CrearExt_5+((Ret.RET_Crear.RET_FUNCION)*100);
    }

    ZeroMemory(&parametros, sizeof(CREAR_PARAMS));

    // Borde de ventana:
    parametros.OBJETO_A_CREAR = OBJETO_LAPIZ;
    parametros.Campo_Objetos.Lapiz.COLOR_RVA = ColorRVA(5, 5, 5);
    parametros.Campo_Objetos.Lapiz.ESCALAR = ESCALAR_CON_DPI;
    parametros.Campo_Objetos.Lapiz.GROSOR = 8;
    parametros.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_SOLIDO;
    Ret = CrearExt(&parametros, &ListaEstilo);
    if (Ret.RET_FUNCION_EXT != 0) {
        if (
            Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
            Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
        ) {
            DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
        }
        return F1_CrearExt_6+((Ret.RET_Crear.RET_FUNCION)*100);
    }

    ZeroMemory(&parametros, sizeof(CREAR_PARAMS));

    // Fuentes:
    parametros.OBJETO_A_CREAR = OBJETO_FUENTE;
    parametros.Campo_Objetos.Fuente.ESCALAR = ESCALAR_CON_DPI;
    parametros.Campo_Objetos.Fuente.ALTURA = ALTURA_TEXTO;
    parametros.Campo_Objetos.Fuente.TIPO = Monospace__Lucida_Console;
    parametros.Campo_Objetos.Fuente.GROSOR_TIPOGRAFICO = GROSOR_FUENTE_MEDIA;
    Ret = CrearExt(&parametros, &ListaEstilo);
    if (Ret.RET_FUNCION_EXT != 0) {
        if (
            Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
            Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
        ) {
            DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
        }
        return F1_CrearExt_7+((Ret.RET_Crear.RET_FUNCION)*100);
    }
    
    parametros.Campo_Objetos.Fuente.GROSOR_TIPOGRAFICO = GROSOR_FUENTE_GRUESA;
    parametros.Campo_Objetos.Fuente.TIPO = Monospace__Consolas;
    parametros.Campo_Objetos.Fuente.ALTURA = ALTURA_SIMB;
    Ret = CrearExt(&parametros, &ListaEstilo);
    if (Ret.RET_FUNCION_EXT != 0) {
        if (
            Ret.RET_FUNCION_EXT == CrearExt_Error__Heap__NULL ||
            Ret.RET_FUNCION_EXT == CrearExt_Error__Heap_Invalido
        ) {
            DeleteObject((HGDIOBJ)Ret.RET_Crear.OBJETO);
        }
        return F1_CrearExt_8+((Ret.RET_Crear.RET_FUNCION)*100);
    }

    return 0;
}

U32 ActualizarObjetosConDPI() { // ListaEstilo: 
    RETCrear RetCrear;
    RETSobreesc RetSob;
    
    CREAR_PARAMS parametros = {0};
        parametros.OBJETO_A_CREAR = OBJETO_LAPIZ;
        parametros.Campo_Objetos.Lapiz.COLOR_RVA = TextoDelimV;
        parametros.Campo_Objetos.Lapiz.ESCALAR = ESCALAR_CON_DPI;
        parametros.Campo_Objetos.Lapiz.GROSOR = 1;
        parametros.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_SOLIDO;
        
        RetCrear = Crear(&parametros);
        if (RetCrear.RET_FUNCION != 0) {
            return F2_Crear_1+((RetCrear.RET_FUNCION)*100);
        }

        RetSob = SobreescribirNodo(
            &ListaEstilo,
            (LISTA_OBJ){
                .OBJETO = RetCrear.OBJETO,
                .TIPO_OBJETO = OBJETO_LAPIZ,
                .TIPO = TIPO_LAPIZ_SOLIDO
            },
            ListaEstilo_LapizDelim
        );
        if (RetSob.RET_FUNCION != 0) {
            return F2_SobreescribirNodo_1+((RetSob.RET_FUNCION)*100);
        } else {
            if (DeleteObject(RetSob.NODO_ANTERIOR.OBJETO) == FALSE) {
                return F2_DeleteObject_1;
            }
        }

    ZeroMemory(&parametros, sizeof(CREAR_PARAMS));
        parametros.OBJETO_A_CREAR = OBJETO_LAPIZ;
        parametros.Campo_Objetos.Lapiz.COLOR_RVA = ColorRVA(5, 5, 5);
        parametros.Campo_Objetos.Lapiz.ESCALAR = ESCALAR_CON_DPI;
        parametros.Campo_Objetos.Lapiz.GROSOR = 8;
        parametros.Campo_Objetos.Lapiz.TIPO = TIPO_LAPIZ_SOLIDO;

        RetCrear = Crear(&parametros);
        if (RetCrear.RET_FUNCION != 0) {
            return F2_Crear_2+((RetCrear.RET_FUNCION)*100);
        }

        RetSob = SobreescribirNodo(
            &ListaEstilo,
            (LISTA_OBJ){
                .OBJETO = RetCrear.OBJETO,
                .TIPO_OBJETO = OBJETO_LAPIZ,
                .TIPO = TIPO_LAPIZ_SOLIDO
            },
            ListaEstilo_LapizBorde
        );
        if (RetSob.RET_FUNCION != 0) {
            return F2_SobreescribirNodo_2+((RetSob.RET_FUNCION)*100);
        } else {
            if (DeleteObject(RetSob.NODO_ANTERIOR.OBJETO) == FALSE) {
                return F2_DeleteObject_2;
            }
        }
    ZeroMemory(&parametros, sizeof(CREAR_PARAMS));
        parametros.OBJETO_A_CREAR = OBJETO_FUENTE;
        parametros.Campo_Objetos.Fuente.ESCALAR = ESCALAR_CON_DPI;
        parametros.Campo_Objetos.Fuente.ALTURA = ALTURA_TEXTO;
        parametros.Campo_Objetos.Fuente.TIPO = Monospace__Lucida_Console;
        parametros.Campo_Objetos.Fuente.GROSOR_TIPOGRAFICO = GROSOR_FUENTE_MEDIA;
        
        RetCrear = Crear(&parametros);
        if (RetCrear.RET_FUNCION != 0) {
            return F2_Crear_3+((RetCrear.RET_FUNCION)*100);
        }
        
        RetSob = SobreescribirNodo(
            &ListaEstilo,
            (LISTA_OBJ){
                .OBJETO = RetCrear.OBJETO,
                .TIPO_OBJETO = OBJETO_FUENTE,
                .TIPO = Monospace__Lucida_Console
            },
            ListaEstilo_FuenteTexto
        );
        if (RetSob.RET_FUNCION != 0) {
            return F2_SobreescribirNodo_3+((RetSob.RET_FUNCION)*100);
        } else {
            if (DeleteObject(RetSob.NODO_ANTERIOR.OBJETO) == FALSE) {
                return F2_DeleteObject_3;
            }
        }
        
    ZeroMemory(&parametros, sizeof(CREAR_PARAMS)); 
        parametros.OBJETO_A_CREAR = OBJETO_FUENTE;
        parametros.Campo_Objetos.Fuente.ESCALAR = ESCALAR_CON_DPI;
        parametros.Campo_Objetos.Fuente.GROSOR_TIPOGRAFICO = GROSOR_FUENTE_GRUESA;
        parametros.Campo_Objetos.Fuente.TIPO = Monospace__Consolas;
        parametros.Campo_Objetos.Fuente.ALTURA = ALTURA_SIMB;

        RetCrear = Crear(&parametros);
        if (RetCrear.RET_FUNCION != 0) {
            return F2_Crear_4+((RetCrear.RET_FUNCION)*100);
        }

        RetSob = SobreescribirNodo(
            &ListaEstilo,
            (LISTA_OBJ){
                .OBJETO = RetCrear.OBJETO,
                .TIPO_OBJETO = OBJETO_FUENTE,
                .TIPO = Monospace__Consolas
            },
            ListaEstilo_FuenteSimb
        );
        if (RetSob.RET_FUNCION != 0) {
            return F2_SobreescribirNodo_4+((RetSob.RET_FUNCION)*100);
        } else {
            if (DeleteObject(RetSob.NODO_ANTERIOR.OBJETO) == FALSE) {
                return F2_DeleteObject_4;
            }
        }
    
    return 0;
}


U32 DibujarBarraSuperior(
    MANEJADOR contexto,
    MANEJADOR PincelNulo,
    MANEJADOR LapizNulo
) {
    OBJETOS_CTX ObjetosContexto = {0};
    RETSelecRest Selec = {0};
    { // Fondo de la barra superior
        mOBJETOS mObjetos = {0};
        RETLeerLista Nodo = {0};
        Nodo = LeerNodo(ListaEstilo, ListaEstilo_PincelBarra);
        if (Nodo.RET_FUNCION != 0) {
            return F3_LeerNodo_1+((Nodo.RET_FUNCION)*100);
        }
        mObjetos.LAPIZ = LapizNulo;
        mObjetos.PINCEL = Nodo.Lista.OBJETO;
        Selec = Seleccionar(contexto, mObjetos, &ObjetosContexto);
        if (Selec.RET_FUNCION != 0) {
            return F3_Seleccionar_1+((Selec.RET_FUNCION)*100);
        }
        U8 ErrDib = DibujarRect(
            contexto,
            (COORD_INT){0,0},
            (COORD_INT){LARGO_AREA_PANEL_SUP,ALTO_AREA_PANEL_SUP},
            0, 0, ESCALAR_CON_DPI
        );
        if (ErrDib != 0) {
            return F3_DibujarRect_1+(ErrDib*100);
        }
        Selec = Restaurar(contexto, &ObjetosContexto);
        if (Selec.RET_FUNCION != 0) {
            return F3_Restaurar_1+((Selec.RET_FUNCION)*100);
        }
    }
    { // Lineas divisorias:
        mOBJETOS mObjetos = {0};
        RETLeerLista Nodo = {0};
        Nodo = LeerNodo(ListaEstilo, ListaEstilo_LapizDelim);
        if (Nodo.RET_FUNCION != 0) {
            return F3_LeerNodo_2+((Nodo.RET_FUNCION)*100);
        }
        mObjetos.LAPIZ = Nodo.Lista.OBJETO;
        Selec = Seleccionar(contexto, mObjetos, &ObjetosContexto);
        if (Selec.RET_FUNCION != 0) {
            return F3_Seleccionar_2+((Selec.RET_FUNCION)*100);
        }
        U8 ErrDib = DibujarLinea(
            contexto,
            (COORD_INT){0,ALTO_AREA_PANEL_SUP},
            (COORD_INT){LARGO_AREA_PANEL_SUP,ALTO_AREA_PANEL_SUP},
            ESCALAR_CON_DPI
        ); if (ErrDib != 0) {return F3_DibujarLinea_2_1+(ErrDib*100);}
        ErrDib = DibujarLinea(
            contexto,
            (COORD_INT){BOTON_MINIMIZAR_X,0},
            (COORD_INT){BOTON_MINIMIZAR_X,BOTON_MINIMIZAR_Y},
            ESCALAR_CON_DPI
        ); if (ErrDib != 0) {return F3_DibujarLinea_2_2+(ErrDib*100);}
        ErrDib = DibujarLinea(
            contexto,
            (COORD_INT){BOTON_CERRAR_X,0},
            (COORD_INT){BOTON_CERRAR_X,BOTON_CERRAR_Y},
            ESCALAR_CON_DPI
        ); if (ErrDib != 0) {return F3_DibujarLinea_2_3+(ErrDib*100);}
        Selec = Restaurar(contexto, &ObjetosContexto);
        if (Selec.RET_FUNCION != 0) {
            return F3_Restaurar_2+((Selec.RET_FUNCION)*100);
        }
    }
    { // Texto y simbolos:
        mOBJETOS mObjetos = {0};
        RETLeerLista Nodo = {0};
        Nodo = LeerNodo(ListaEstilo, ListaEstilo_FuenteTexto);
        if (Nodo.RET_FUNCION != 0) {
            return F3_LeerNodo_3_1+((Nodo.RET_FUNCION)*100);
        }
        mObjetos.FUENTE = Nodo.Lista.OBJETO;
        Selec = Seleccionar(contexto, mObjetos, &ObjetosContexto);
        if (Selec.RET_FUNCION != 0) {
            return F3_Seleccionar_3_1+((Selec.RET_FUNCION)*100);
        }
        U8 ErrDib = TextoVNT(
            contexto,
            "ArchNovel Facilities",
            (COORD_INT){POS_X_TITULO, POS_Y_TITULO},
            ESCALAR_CON_DPI, TextoDelimV, Si
        ); if (ErrDib != 0) {return F3_TextoVNT_3_1+(ErrDib*100);}

        Nodo = LeerNodo(ListaEstilo, ListaEstilo_FuenteSimb);
        if (Nodo.RET_FUNCION != 0) {
            return F3_LeerNodo_3_2+((Nodo.RET_FUNCION)*100);
        }
        mObjetos.FUENTE = Nodo.Lista.OBJETO;
        Selec = Seleccionar(contexto, mObjetos, &ObjetosContexto);
        if (Selec.RET_FUNCION != 0) {
            return F3_Seleccionar_3_2+((Selec.RET_FUNCION)*100);
        }
        ErrDib = TextoVNT(
            contexto,
            "_",
            (COORD_INT){POS_X_MINIMIZAR_TXT, POS_Y_MINIMIZAR_TXT},
            ESCALAR_CON_DPI, TextoDelimV, Si
        ); if (ErrDib != 0) {return F3_TextoVNT_3_2+(ErrDib*100);}
        ErrDib = TextoVNT(
            contexto,
            "X",
            (COORD_INT){POS_X_CERRAR_TXT, POS_Y_CERRAR_TXT},
            ESCALAR_CON_DPI, TextoDelimV, Si
        ); if (ErrDib != 0) {return F3_TextoVNT_3_3+(ErrDib*100);}

        Selec = Restaurar(contexto, &ObjetosContexto);
        if (Selec.RET_FUNCION != 0) {
            return F3_Restaurar_3+((Selec.RET_FUNCION)*100);
        }
    }
    { // Bordes:
        mOBJETOS mObjetos = {0};
        RETLeerLista Nodo = {0};
        Nodo = LeerNodo(ListaEstilo, ListaEstilo_LapizBorde);
        if (Nodo.RET_FUNCION != 0) {
            return F3_LeerNodo_4+((Nodo.RET_FUNCION)*100);
        }
        mObjetos.LAPIZ = Nodo.Lista.OBJETO;
        mObjetos.PINCEL = PincelNulo;
        Selec = Seleccionar(contexto, mObjetos, &ObjetosContexto);
        if (Selec.RET_FUNCION != 0) {
            return F3_Seleccionar_4+((Selec.RET_FUNCION)*100);
        }
        U8 ErrDib = DibujarRect(
            contexto,
            (COORD_INT){Punto1VNT.X, Punto1VNT.Y},
            (COORD_INT){Punto2VNT.X, Punto2VNT.Y},
            REDONDEADO, REDONDEADO, ESCALAR_CON_DPI
        ); if (ErrDib != 0) {return F3_DibujarRect_4+(ErrDib*100);}

        Selec = Restaurar(contexto, &ObjetosContexto);
        if (Selec.RET_FUNCION != 0) {
            return F3_Restaurar_4+((Selec.RET_FUNCION)*100);
        }
    }

    return 0;
}
