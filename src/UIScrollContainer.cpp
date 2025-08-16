#include "UIScrollContainer.h"
#include "BarreDeDefilement.h" // Inclut la nouvelle classe de barre de défilement

UIScrollContainer::UIScrollContainer(const UIRect& rect, const UIScrollContainerStyle& style)
    : UIComponent(rect),
      _style(style),
      _barreDeDefilementHorizontale(rect, style.styleBarreDefilement), // Initialise la barre de défilement horizontale
      _barreDeDefilementVerticale(rect, style.styleBarreDefilement),  // Initialise la barre de défilement verticale
      _backgroundDirty(true) { // Initialise à vrai
    // Initialisation
}

void UIScrollContainer::addChild(std::unique_ptr<UIComponent> child) {
    _children.emplace_back(std::move(child));
    updateContentSize(); // Met à jour la taille du contenu lorsqu'un enfant est ajouté
    setDirty(true);
}

void UIScrollContainer::updateContentSize() {
    _contentWidth = 0;
    _contentHeight = 0;
    for (const auto& child : _children) {
        // Supposant que rect.x et rect.y des enfants sont relatifs à la zone de contenu du conteneur
        int childRight = child->getRect().x + child->getRect().w;
        int childBottom = child->getRect().y + child->getRect().h;

        if (childRight > _contentWidth) {
            _contentWidth = childRight;
        }
        if (childBottom > _contentHeight) {
            _contentHeight = childBottom;
        }
    }

    // Détermine la visibilité des barres de défilement
    bool hScrollBarVisible = _contentWidth > rect.w;
    bool vScrollBarVisible = _contentHeight > rect.h;

    // Ajuste la largeur/hauteur effective du conteneur si les barres de défilement sont visibles
    int effectiveWidth = rect.w;
    int effectiveHeight = rect.h;

    if (vScrollBarVisible) {
        effectiveWidth -= _style.styleBarreDefilement.largeur;
    }
    if (hScrollBarVisible) {
        effectiveHeight -= _style.styleBarreDefilement.largeur;
    }

    // Réévalue la visibilité des barres de défilement après ajustement pour l'espace potentiel des barres de défilement
    hScrollBarVisible = _contentWidth > effectiveWidth;
    vScrollBarVisible = _contentHeight > effectiveHeight;

    clampScroll(hScrollBarVisible, vScrollBarVisible); // Assure que la position de défilement est valide après la mise à jour de la taille du contenu
}

void UIScrollContainer::handlePress(TFT_eSPI& tft, int tx, int ty) {
    if (!enabled || !contains(tx, ty)) {
        return;
    }

    // Détermine la visibilité des barres de défilement pour l'interaction
    bool hScrollBarVisible = _contentWidth > rect.w;
    bool vScrollBarVisible = _contentHeight > rect.h;

    int effectiveWidth = rect.w;
    int effectiveHeight = rect.h;

    if (vScrollBarVisible) {
        effectiveWidth -= _style.styleBarreDefilement.largeur;
    }
    if (hScrollBarVisible) {
        effectiveHeight -= _style.styleBarreDefilement.largeur;
    }

    hScrollBarVisible = _contentWidth > effectiveWidth;
    vScrollBarVisible = _contentHeight > effectiveHeight;

    // Vérifie si le toucher est sur la barre de défilement horizontale
    if (hScrollBarVisible && _barreDeDefilementHorizontale.contientPoint(tx, ty, _contentWidth, _contentHeight, _scrollX, _scrollY, true, hScrollBarVisible)) {
        _isDraggingHScrollBar = _barreDeDefilementHorizontale.gererPression(tx, ty, _contentWidth, _contentHeight, _scrollX, _scrollY, true);
    }
    // Vérifie si le toucher est sur la barre de défilement verticale
    else if (vScrollBarVisible && _barreDeDefilementVerticale.contientPoint(tx, ty, _contentWidth, _contentHeight, _scrollX, _scrollY, false, vScrollBarVisible)) {
        _isDraggingVScrollBar = _barreDeDefilementVerticale.gererPression(tx, ty, _contentWidth, _contentHeight, _scrollX, _scrollY, false);
    }
    // Sinon, c'est un glissement de contenu
    else {
        _isDragging = true; // Ceci est pour le glissement de contenu
        _dragStartX = tx;
        _dragStartY = ty;
        _dragStartScrollX = _scrollX;
        _dragStartScrollY = _scrollY;

        // Propage l'événement de pression aux enfants (seulement si ce n'est pas un glissement de barre de défilement)
        for (const auto& child : _children) {
            // Traduit les coordonnées tactiles en coordonnées locales de l'enfant
            int localTx = tx - (rect.x - _scrollX);
            int localTy = ty - (rect.y - _scrollY);
            child->handlePress(tft, localTx, localTy);
        }
    }
}

void UIScrollContainer::handleRelease(TFT_eSPI& tft, int tx, int ty) {
    if (!enabled) {
        return;
    }
    bool wasDraggingContent = _isDragging; // Stocke avant de réinitialiser
    _isDragging = false;
    _isDraggingHScrollBar = false;
    _isDraggingVScrollBar = false;

    _barreDeDefilementHorizontale.reinitialiserGlissement();
    _barreDeDefilementVerticale.reinitialiserGlissement();

    // Propage l'événement de relâchement aux enfants seulement si le contenu était en cours de glissement
    if (wasDraggingContent) {
        for (const auto& child : _children) {
            int localTx = tx - (rect.x - _scrollX);
            int localTy = ty - (rect.y - _scrollY);
            child->handleRelease(tft, localTx, localTy);
        }
    }
}

void UIScrollContainer::handleDrag(TFT_eSPI& tft, int tx, int ty) {
    if (!enabled || (!_isDragging && !_isDraggingHScrollBar && !_isDraggingVScrollBar)) {
        return;
    }

    // Détermine la visibilité des barres de défilement pour l'interaction
    bool hScrollBarVisible = _contentWidth > rect.w;
    bool vScrollBarVisible = _contentHeight > rect.h;

    int effectiveWidth = rect.w;
    int effectiveHeight = rect.h;

    if (vScrollBarVisible) {
        effectiveWidth -= _style.styleBarreDefilement.largeur;
    }
    if (hScrollBarVisible) {
        effectiveHeight -= _style.styleBarreDefilement.largeur;
    }

    hScrollBarVisible = _contentWidth > effectiveWidth;
    vScrollBarVisible = _contentHeight > effectiveHeight;

    if (_isDraggingHScrollBar) {
        _scrollX = _barreDeDefilementHorizontale.gererGlissement(tx, ty, _contentWidth, _contentHeight, _scrollX, _scrollY, true, _dragStartX, _dragStartY, _dragStartScrollX, _dragStartScrollY);
    } else if (_isDraggingVScrollBar) {
        _scrollY = _barreDeDefilementVerticale.gererGlissement(tx, ty, _contentWidth, _contentHeight, _scrollX, _scrollY, false, _dragStartX, _dragStartY, _dragStartScrollX, _dragStartScrollY);
    }
    else if (_isDragging) { // Glissement de contenu
        // Calcule le delta de défilement
        int dx = tx - _dragStartX;
        int dy = ty - _dragStartY;

        // Met à jour la position de défilement
        _scrollX = _dragStartScrollX - dx;
        _scrollY = _dragStartScrollY - dy;

        // Propage l'événement de glissement aux enfants
        for (const auto& child : _children) {
            int localTx = tx - (rect.x - _scrollX);
            int localTy = ty - (rect.y - _scrollY);
            child->handleDrag(tft, localTx, localTy);
        }
    }

    clampScroll(hScrollBarVisible, vScrollBarVisible);
    setDirty(true); // Marque pour redessinage
}

void UIScrollContainer::drawInternal(TFT_eSPI& tft, bool force) {
    if (_backgroundDirty || force) { // Dessine l'arrière-plan/bordure seulement si sale ou forcé
        // Dessine l'arrière-plan et la bordure du conteneur
        tft.fillRect(rect.x, rect.y, rect.w, rect.h, _style.bgColor);
        tft.drawRect(rect.x, rect.y, rect.w, rect.h, _style.borderColor);
        _backgroundDirty = false; // Réinitialise le drapeau après le dessin
    }

    // Détermine la visibilité des barres de défilement pour le dessin
    bool hScrollBarVisible = _contentWidth > rect.w;
    bool vScrollBarVisible = _contentHeight > rect.h;

    int effectiveWidth = rect.w;
    int effectiveHeight = rect.h;

    if (vScrollBarVisible) {
        effectiveWidth -= _style.styleBarreDefilement.largeur;
    }
    if (hScrollBarVisible) {
        effectiveHeight -= _style.styleBarreDefilement.largeur;
    }

    hScrollBarVisible = _contentWidth > effectiveWidth;
    vScrollBarVisible = _contentHeight > effectiveHeight;

    // Calcule le rectangle de découpage effectif
    UIRect clippingRect = rect;
    if (vScrollBarVisible) {
        clippingRect.w -= _style.styleBarreDefilement.largeur;
    }
    if (hScrollBarVisible) {
        clippingRect.h -= _style.styleBarreDefilement.largeur;
    }

    applyClipping(tft, clippingRect); // Applique la région de découpage avec la zone de contenu effective

    // Dessine les enfants
    for (const auto& child : _children) {
        // Stocke le rectangle original
        UIRect originalChildRect = child->getRect();

        // Calcule la nouvelle position basée sur le décalage de défilement et la position du conteneur
        int newChildX = originalChildRect.x + rect.x - _scrollX;
        int newChildY = originalChildRect.y + rect.y - _scrollY;

        // Définit temporairement la position de l'enfant pour le dessin
        child->setPosition(newChildX, newChildY);

        child->draw(tft, force); // Dessine l'enfant

        // Restaure le rectangle original
        child->setRect(originalChildRect);
    }

    removeClipping(tft); // Supprime la région de découpage

    // Dessine les barres de défilement en utilisant les nouveaux objets
    _barreDeDefilementHorizontale.dessiner(tft, _contentWidth, _contentHeight, _scrollX, _scrollY, true, hScrollBarVisible);
    _barreDeDefilementVerticale.dessiner(tft, _contentWidth, _contentHeight, _scrollX, _scrollY, false, vScrollBarVisible);
}

void UIScrollContainer::applyClipping(TFT_eSPI& tft, const UIRect& clippingRect) {
    // Définit la région de découpage sur la zone interne du conteneur en utilisant setViewport
    // Ajuste pour la bordure si présente (supposant une bordure de 1 pixel)
    tft.setViewport(clippingRect.x + 1, clippingRect.y + 1, clippingRect.w - 2, clippingRect.h - 2, false); // vpDatum = false pour les coordonnées absolues
}

void UIScrollContainer::removeClipping(TFT_eSPI& tft) {
    // Réinitialise la région de découpage à l'écran entier en utilisant resetViewport
    tft.resetViewport();
}

void UIScrollContainer::clampScroll(bool hScrollBarVisible, bool vScrollBarVisible) {
    // Clampe le défilement horizontal
    int maxScrollX = _contentWidth - rect.w;
    if (vScrollBarVisible) { // Prend en compte l'espace occupé par la barre de défilement verticale
        maxScrollX += _style.styleBarreDefilement.largeur;
    }
    if (maxScrollX < 0) maxScrollX = 0; // Pas de défilement nécessaire si le contenu tient

    if (_scrollX < 0) _scrollX = 0;
    if (_scrollX > maxScrollX) _scrollX = maxScrollX;

    // Clampe le défilement vertical
    int maxScrollY = _contentHeight - rect.h;
    if (hScrollBarVisible) { // Prend en compte l'espace occupé par la barre de défilement horizontale
        maxScrollY += _style.styleBarreDefilement.largeur;
    }
    if (maxScrollY < 0) maxScrollY = 0; // Pas de défilement nécessaire si le contenu tient

    if (_scrollY < 0) _scrollY = 0;
    if (_scrollY > maxScrollY) _scrollY = maxScrollY;
}