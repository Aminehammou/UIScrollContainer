#include "BarreDeDefilement.h"

BarreDeDefilement::BarreDeDefilement(const UIRect& zoneConteneur, const StyleBarreDeDefilement& style)
    : _zoneConteneur(zoneConteneur), _style(style) {
    // Initialisation
}

UIRect BarreDeDefilement::calculerRectCurseur(int contenuLargeur, int contenuHauteur, int scrollX, int scrollY, bool estHorizontal) const {
    if (estHorizontal) {
        int scrollBarY = _zoneConteneur.y + _zoneConteneur.h - _style.largeur;
        int scrollBarX = _zoneConteneur.x;
        int scrollBarW = _zoneConteneur.w;

        float thumbWidthRatio = (float)_zoneConteneur.w / contenuLargeur;
        int thumbWidth = (int)(scrollBarW * thumbWidthRatio);
        if (thumbWidth < _style.largeur) thumbWidth = _style.largeur; // Taille minimale du curseur

        float thumbXRatio = (float)scrollX / (contenuLargeur - _zoneConteneur.w);
        int thumbX = scrollBarX + (int)((scrollBarW - thumbWidth) * thumbXRatio);
        return UIRect(thumbX, scrollBarY, thumbWidth, _style.largeur);
    } else { // Vertical
        int scrollBarX = _zoneConteneur.x + _zoneConteneur.w - _style.largeur;
        int scrollBarY = _zoneConteneur.y;
        int scrollBarH = _zoneConteneur.h;

        float thumbHeightRatio = (float)_zoneConteneur.h / contenuHauteur;
        int thumbHeight = (int)(scrollBarH * thumbHeightRatio);
        if (thumbHeight < _style.largeur) thumbHeight = _style.largeur; // Taille minimale du curseur

        float thumbYRatio = (float)scrollY / (contenuHauteur - _zoneConteneur.h);
        int thumbY = scrollBarY + (int)((scrollBarH - thumbHeight) * thumbYRatio);
        return UIRect(scrollBarX, thumbY, _style.largeur, thumbHeight);
    }
}

void BarreDeDefilement::dessiner(TFT_eSPI& tft, int contenuLargeur, int contenuHauteur, int scrollX, int scrollY, bool estHorizontal, bool estVisible) {
    if (!estVisible) {
        return;
    }

    if (estHorizontal) {
        int scrollBarY = _zoneConteneur.y + _zoneConteneur.h - _style.largeur;
        int scrollBarX = _zoneConteneur.x;
        int scrollBarW = _zoneConteneur.w;

        // Dessine l'arrière-plan de la barre de défilement
        tft.fillRect(scrollBarX, scrollBarY, scrollBarW, _style.largeur, _style.couleurFond);

        // Dessine le curseur
        UIRect rectCurseur = calculerRectCurseur(contenuLargeur, contenuHauteur, scrollX, scrollY, estHorizontal);
        tft.fillRect(rectCurseur.x, rectCurseur.y, rectCurseur.w, rectCurseur.h, _style.couleurCurseur);
    } else { // Vertical
        int scrollBarX = _zoneConteneur.x + _zoneConteneur.w - _style.largeur;
        int scrollBarY = _zoneConteneur.y;
        int scrollBarH = _zoneConteneur.h;

        // Dessine l'arrière-plan de la barre de défilement
        tft.fillRect(scrollBarX, scrollBarY, _style.largeur, scrollBarH, _style.couleurFond);

        // Dessine le curseur
        UIRect rectCurseur = calculerRectCurseur(contenuLargeur, contenuHauteur, scrollX, scrollY, estHorizontal);
        tft.fillRect(rectCurseur.x, rectCurseur.y, rectCurseur.w, rectCurseur.h, _style.couleurCurseur);
    }
}

bool BarreDeDefilement::contientPoint(int x, int y, int contenuLargeur, int contenuHauteur, int scrollX, int scrollY, bool estHorizontal, bool estVisible) const {
    if (!estVisible) {
        return false;
    }

    UIRect rectCurseur = calculerRectCurseur(contenuLargeur, contenuHauteur, scrollX, scrollY, estHorizontal);
    return rectCurseur.contains(x, y);
}

bool BarreDeDefilement::gererPression(int tx, int ty, int contenuLargeur, int contenuHauteur, int scrollX, int scrollY, bool estHorizontal) {
    UIRect rectCurseur = calculerRectCurseur(contenuLargeur, contenuHauteur, scrollX, scrollY, estHorizontal);
    if (rectCurseur.contains(tx, ty)) {
        _estEnGlissementCurseur = true;
        _dragStartX = tx;
        _dragStartY = ty;
        _dragStartScrollX = scrollX;
        _dragStartScrollY = scrollY;
        _dragStartThumbX = rectCurseur.x;
        _dragStartThumbY = rectCurseur.y;
        return true;
    }
    return false;
}

int BarreDeDefilement::gererGlissement(int tx, int ty, int contenuLargeur, int contenuHauteur, int scrollX, int scrollY, bool estHorizontal, int dragStartX, int dragStartY, int dragStartScrollX, int dragStartScrollY) {
    if (!_estEnGlissementCurseur) {
        return estHorizontal ? scrollX : scrollY;
    }

    if (estHorizontal) {
        int currentThumbX = _dragStartThumbX + (tx - _dragStartX);

        float scrollableWidth = contenuLargeur - _zoneConteneur.w;
        float thumbTrackWidth = _zoneConteneur.w - calculerRectCurseur(contenuLargeur, contenuHauteur, scrollX, scrollY, estHorizontal).w;
        if (thumbTrackWidth < 0) thumbTrackWidth = 0;

        if (scrollableWidth > 0 && thumbTrackWidth > 0) {
            return (int)(((float)(currentThumbX - _zoneConteneur.x) / thumbTrackWidth) * scrollableWidth);
        }
    } else { // Vertical
        int currentThumbY = _dragStartThumbY + (ty - _dragStartY);

        float scrollableHeight = contenuHauteur - _zoneConteneur.h;
        float thumbTrackHeight = _zoneConteneur.h - calculerRectCurseur(contenuLargeur, contenuHauteur, scrollX, scrollY, estHorizontal).h;
        if (thumbTrackHeight < 0) thumbTrackHeight = 0;

        if (scrollableHeight > 0 && thumbTrackHeight > 0) {
            return (int)(((float)(currentThumbY - _zoneConteneur.y) / thumbTrackHeight) * scrollableHeight);
        }
    }
    return 0; // Ajouté pour gérer les cas où scrollableWidth/Height ou thumbTrackWidth/Height sont <= 0
}

void BarreDeDefilement::reinitialiserGlissement() {
    _estEnGlissementCurseur = false;
}
