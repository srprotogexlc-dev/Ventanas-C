#include "Dibujo.h"
#include <windows.h>

U8 DibujarLinea(
    MANEJADOR CONTEXTO,
    COORD_INT Origen,
    COORD_INT Destino,
    Bool_t ESCALAR
) {
    
    if (ESCALAR == Si) {
        Origen.X = Escala(Origen.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;
        Origen.Y = Escala(Origen.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;
        Destino.X = Escala(Destino.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;
        Destino.Y = Escala(Destino.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;
    }

    if (MoveToEx((HDC)CONTEXTO, Origen.X, Origen.Y, NULL) == FALSE) {
        return DibujarLinea_Error__MoveToEx__Origen;
    }
    if (LineTo((HDC)CONTEXTO, Destino.X, Destino.Y) == FALSE) {
        return DibujarLinea_Error__LineTo__Destino;
    }

    
    return 0;
}

U8 DibujarRect(
    MANEJADOR CONTEXTO,
    COORD_INT Punto1,
    COORD_INT Punto2,
    U16 RedondeoX,
    U16 RedondeoY,
    Bool_t ESCALAR
) {
    if (ESCALAR == Si) {
        Punto1.X = Escala(Punto1.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;  
        Punto1.Y = Escala(Punto1.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;  
        Punto2.X = Escala(Punto2.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;
        Punto2.Y = Escala(Punto2.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;
        RedondeoX = (U16)Escala(RedondeoX, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;
        RedondeoY = (U16)Escala(RedondeoY, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;
    }

    if (
        RoundRect(
            (HDC)CONTEXTO,
            Punto1.X,
            Punto1.Y,
            Punto2.X,
            Punto2.Y,
            (int)RedondeoX,
            (int)RedondeoY
        ) == FALSE
    ) {
        return DibujarRect_Error__RoundRect;
    }

    return 0;
}

U8 DibujarCirculo(
    MANEJADOR CONTEXTO,
    COORD_INT Punto1,
    COORD_INT Punto2,
    Bool_t ESCALAR
) {
    if (ESCALAR == Si) {
        Punto1.X = Escala(Punto1.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;  
        Punto1.Y = Escala(Punto1.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;  
        Punto2.X = Escala(Punto2.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;
        Punto2.Y = Escala(Punto2.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;
    }

    if (
        Ellipse(
            (HDC)CONTEXTO,
            Punto1.X,
            Punto1.Y,
            Punto2.X,
            Punto2.Y
        ) == FALSE
    ) {
        return DibujarCirculo_Error__Ellipse;
    }

    return 0;
}

U8 DibujarCirculoExt(
    MANEJADOR CONTEXTO,
    COORD_INT Punto1,
    COORD_INT Punto2,
    COORD_INT Inicio,
    COORD_INT Fin,
    Bool_t ESCALAR,
    U8 BANDERA_OP
) {
    if (ESCALAR == Si) {
        Punto1.X = Escala(Punto1.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;  
        Punto1.Y = Escala(Punto1.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;  
        Punto2.X = Escala(Punto2.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;
        Punto2.Y = Escala(Punto2.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;
        Inicio.X = Escala(Inicio.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;  
        Inicio.Y = Escala(Inicio.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;  
        Fin.X = Escala(Fin.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;
        Fin.Y = Escala(Fin.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;
    }

    if (BANDERA_OP == CirculoExt_NO_UNION) {
        if (
            Arc(
                (HDC)CONTEXTO,
                Punto1.X,
                Punto1.Y,
                Punto2.X,
                Punto2.Y,
                Inicio.X,
                Inicio.Y,
                Fin.X,
                Fin.Y
            ) == FALSE
        ) {
            return DibujarCirculoExt_Error__Arc;
        }
    } else if (BANDERA_OP == CirculoExt_UNION_CENTRO) {
        if (    
            Pie(
                (HDC)CONTEXTO,
                Punto1.X,
                Punto1.Y,
                Punto2.X,
                Punto2.Y,
                Inicio.X,
                Inicio.Y,
                Fin.X,
                Fin.Y
            ) == FALSE
        ) {
            return DibujarCirculoExr_Error__Pie;
        }
    } else if (BANDERA_OP == CirculoExt_UNION_PUNTOS) {
        if (
            Chord(
                (HDC)CONTEXTO,
                Punto1.X,
                Punto1.Y,
                Punto2.X,
                Punto2.Y,
                Inicio.X,
                Inicio.Y,
                Fin.X,
                Fin.Y
            ) == FALSE
        ) {
            return DibujarCirculoExt_Error__Chord;
        }
    } else {
        return DibujarCirculoExt_Error__BANDERA_OP__Argumento_Invalido;
    }

    return 0;
}

U8 TextoVNT(
    MANEJADOR CONTEXTO,
    char* TEXTO,
    COORD_INT POSICION,
    Bool_t ESCALAR,
    U8 *COLOR_RVA,
    Bool_t TRANSPARENCIA
) {
    if (TEXTO == NULL) {
        return TextoVNT_Error__TEXTO__NULL;
    }
    if (COLOR_RVA == NULL) {
        return TextoVNT_Error__Color__NULL;
    }

    COLORREF ColorWin;
    COLORREF ColorAnterior;
    int ModoAnterior = 0;
    
    
    ColorWin = RGB(
        COLOR_RVA[0],
        COLOR_RVA[1],
        COLOR_RVA[2]
    );
    ColorAnterior = SetTextColor((HDC)CONTEXTO, ColorWin);
    if (ColorAnterior == CLR_INVALID) {
        return TextoVNT_Error__SetTextColor;
    }
    
    if (TRANSPARENCIA == Si) {
        ModoAnterior = SetBkMode((HDC)CONTEXTO, TRANSPARENT);
    } else {
        ModoAnterior = SetBkMode((HDC)CONTEXTO, OPAQUE);
    }
    if (ModoAnterior == 0) {
        SetTextColor((HDC)CONTEXTO, ColorAnterior);
        return TextoVNT_Error__SetBkMode;
    }

    if (ESCALAR == Si) {
        POSICION.X = Escala(POSICION.X, OP_ESCALAR | OP_DPIX | OP_RINT).RINT;
        POSICION.Y = Escala(POSICION.Y, OP_ESCALAR | OP_DPIY | OP_RINT).RINT;
    }

    size_t i = 0;
    while (TEXTO[i] != '\0') {
        ++i;
    }

    if (
        TextOutA(
            (HDC)CONTEXTO,
            POSICION.X,
            POSICION.Y,
            TEXTO,
            i
        )==FALSE
    ) {
        SetBkMode((HDC)CONTEXTO, ModoAnterior);
        SetTextColor((HDC)CONTEXTO, ColorAnterior);
        return TextoVNT_Error__TextOut;
    }

    SetBkMode((HDC)CONTEXTO, ModoAnterior);
    SetTextColor((HDC)CONTEXTO, ColorAnterior);

    return 0;
}
