#ifndef DEF_DIMEN_H
    #define DEF_DIMEN_H
    #include "Manejadores.h"

    #define ALTO_VNT  620
    #define LARGO_VNT 820
    #define REDONDEADO 30

    Bool_t ESCALAR_CON_DPI = Si;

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
    #define POS_Y_MINIMIZAR_TXT 6
    #define POS_X_CERRAR_TXT (BOTON_CERRAR_X+18)
    #define POS_Y_CERRAR_TXT 14
    #define ALTURA_TEXTO -18
    #define ALTURA_SIMB -24

    #define ListaEstilo_PincelNull      0
    #define ListaEstilo_LapizNull       1
    #define ListaEstilo_PincelFondo     2
    #define ListaEstilo_PincelBarra     3
    #define ListaEstilo_LapizDelim      4
    #define ListaEstilo_LapizBorde      5
    #define ListaEstilo_FuenteTexto     6
    #define ListaEstilo_FuenteSimb      7

    LISTA_OBJ *ListaEstilo = NULL;

    #define TextoDelimV  ColorRVA(0, 230, 50)

#endif
