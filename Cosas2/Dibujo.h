#ifndef DIBUJO_H
    #define DIBUJO_H
    #include "../Win/DefGeneral.h"
    #include "Escalar.h"
    #include "Manejadores.h"

    #define CirculoExt_NO_UNION     0
    #define CirculoExt_UNION_CENTRO 0x01
    #define CirculoExt_UNION_PUNTOS 0x02

    typedef enum {
        DibujarLinea_Error__MoveToEx__Origen = 1,
        DibujarLinea_Error__LineTo__Destino,


        DibujarRect_Error__RoundRect = 1,


        DibujarCirculo_Error__Ellipse = 1,


        DibujarCirculoExt_Error__Arc = 1,
        DibujarCirculoExr_Error__Pie,
        DibujarCirculoExt_Error__Chord,
        DibujarCirculoExt_Error__BANDERA_OP__Argumento_Invalido,


        TextoVNT_Error__TEXTO__NULL = 1,
        TextoVNT_Error__SetBkMode,
        TextoVNT_Error__Color__NULL,
        TextoVNT_Error__SetTextColor,
        TextoVNT_Error__TextOut
    } DibujoAPIError;

    U8 DibujarLinea(
        MANEJADOR CONTEXTO,
        COORD_INT Origen,
        COORD_INT Destino,
        Bool_t ESCALAR
    );

    U8 DibujarRect(
        MANEJADOR CONTEXTO,
        COORD_INT Punto1,
        COORD_INT Punto2,
        U16 RedondeoX,
        U16 RedondeoY,
        Bool_t ESCALAR
    );

    U8 DibujarCirculo(
        MANEJADOR CONTEXTO,
        COORD_INT Punto1,
        COORD_INT Punto2,
        Bool_t ESCALAR
    );

    U8 DibujarCirculoExt(
        MANEJADOR CONTEXTO,
        COORD_INT Punto1,
        COORD_INT Punto2,
        COORD_INT Inicio,
        COORD_INT Fin,
        Bool_t ESCALAR,
        U8 BANDERA_OP
    );

    U8 TextoVNT(
        MANEJADOR CONTEXTO,
        char* TEXTO,
        COORD_INT POSICION,
        Bool_t ESCALAR,
        U8 *COLOR_RVA,
        Bool_t TRANSPARENCIA
    );

#endif
