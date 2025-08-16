#ifndef UISCROLLCONTAINER_H
#define UISCROLLCONTAINER_H

#include "UIComponent.h"
#include <vector>
#include "BarreDeDefilement.h" // Inclut la nouvelle classe de barre de défilement


/**
 * @brief Définit l'apparence visuelle d'un composant UIScrollContainer.
 */
struct UIScrollContainerStyle {
    uint16_t bgColor;           ///< Couleur de fond du conteneur.
    uint16_t borderColor;       ///< Couleur de la bordure du conteneur.
    StyleBarreDeDefilement styleBarreDefilement; ///< Style des barres de défilement.
};

/**
 * @brief Composant UI conteneur avec capacités de défilement horizontal et vertical.
 * 
 * Permet d'afficher un contenu plus grand que la zone visible du conteneur,
 * avec des barres de défilement interactives.
 */
class UIScrollContainer : public UIComponent {
public:
    /**
     * @brief Construit un nouvel objet UIScrollContainer.
     * 
     * @param rect Rectangle définissant la position et la taille du conteneur.
     * @param style Style visuel à appliquer au conteneur.
     */
    UIScrollContainer(const UIRect& rect, const UIScrollContainerStyle& style);

    /**
     * @brief Ajoute un composant enfant au conteneur.
     * 
     * Le conteneur prend possession du pointeur unique.
     * @param child Pointeur unique vers le composant enfant à ajouter.
     */
    void addChild(std::unique_ptr<UIComponent> child);

    /**
     * @brief Met à jour la taille totale du contenu en fonction des enfants.
     * 
     * Cette méthode doit être appelée après l'ajout ou la modification de la taille des enfants.
     */
    void updateContentSize();

    // Surcharge des méthodes de UIComponent pour la gestion du tactile et du dessin
    void handlePress(TFT_eSPI& tft, int tx, int ty) override;
    void handleRelease(TFT_eSPI& tft, int tx, int ty) override;
    void handleDrag(TFT_eSPI& tft, int tx, int ty) override;

protected:
    void drawInternal(TFT_eSPI& tft, bool force) override;

private:
    
    UIScrollContainerStyle _style; ///< Style visuel du conteneur.
    std::vector<std::unique_ptr<UIComponent>> _children; ///< Composants enfants contenus dans le conteneur de défilement.

    int _contentWidth = 0;  ///< Largeur totale du contenu (somme des largeurs des enfants).
    int _contentHeight = 0; ///< Hauteur totale du contenu (somme des hauteurs des enfants).
    int _scrollX = 0;       ///< Position de défilement horizontale actuelle.
    int _scrollY = 0;       ///< Position de défilement verticale actuelle.

    // Variables pour la gestion du défilement par glissement
    bool _isDragging = false;
    bool _isDraggingHScrollBar = false;
    bool _isDraggingVScrollBar = false;
    int _dragStartX = 0;
    int _dragStartY = 0;
    int _dragStartScrollX = 0;
    int _dragStartScrollY = 0;
    int _dragStartThumbX = 0;
    int _dragStartThumbY = 0;

    // Nouveaux objets de barre de défilement
    BarreDeDefilement _barreDeDefilementHorizontale;
    BarreDeDefilement _barreDeDefilementVerticale;

    bool _backgroundDirty = true; // Indique si l'arrière-plan et la bordure doivent être redessinés

    /**
     * @brief Applique le découpage pour le dessin des enfants.
     * @param tft Référence à l'objet TFT_eSPI.
     * @param clippingRect Rectangle de découpage effectif.
     */
    void applyClipping(TFT_eSPI& tft, const UIRect& clippingRect);

    /**
     * @brief Supprime le découpage après le dessin des enfants.
     * @param tft Référence à l'objet TFT_eSPI.
     */
    void removeClipping(TFT_eSPI& tft);

    /**
     * @brief Clampe les valeurs de défilement pour qu'elles restent dans les limites valides.
     * @param hScrollBarVisible Indique si la barre de défilement horizontale est visible.
     * @param vScrollBarVisible Indique si la barre de défilement verticale est visible.
     */
    void clampScroll(bool hScrollBarVisible, bool vScrollBarVisible);
};

#endif // UISCROLLCONTAINER_H