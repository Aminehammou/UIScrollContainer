#ifndef BARRE_DE_DEFILEMENT_H
#define BARRE_DE_DEFILEMENT_H

#include <cstdint> // For uint16_t, uint8_t
#include "../UITypes/UIRect.h" // Correct path for UIRect.h
#include <TFT_eSPI.h> // For TFT_eSPI reference

/**
 * @brief Définit l'apparence visuelle d'une barre de défilement.
 */
struct StyleBarreDeDefilement {
    uint16_t couleurFond;       ///< Couleur de fond de la barre de défilement.
    uint16_t couleurCurseur;    ///< Couleur du curseur (thumb) de la barre de défilement.
    uint8_t largeur;            ///< Largeur/hauteur de la barre de défilement (selon l'orientation).
};

/**
 * @brief Gère le dessin et l'interaction d'une barre de défilement.
 */
class BarreDeDefilement {
public:
    BarreDeDefilement(const UIRect& zoneConteneur, const StyleBarreDeDefilement& style);

    void dessiner(TFT_eSPI& tft, int contenuLargeur, int contenuHauteur, int scrollX, int scrollY, bool estHorizontal, bool estVisible);

    /**
     * @brief Vérifie si un point donné est sur la barre de défilement (fond ou curseur).
     * @param x Coordonnée X du point.
     * @param y Coordonnée Y du point.
     * @param contenuLargeur Largeur totale du contenu.
     * @param contenuHauteur Hauteur totale du contenu.
     * @param scrollX Position de défilement horizontale actuelle.
     * @param scrollY Position de défilement verticale actuelle.
     * @param estHorizontal Vrai si c'est une barre horizontale, faux sinon.
     * @param estVisible Vrai si la barre est visible.
     * @return Vrai si le point est sur la barre, faux sinon.
     */
    bool contientPoint(int x, int y, int contenuLargeur, int contenuHauteur, int scrollX, int scrollY, bool estHorizontal, bool estVisible) const;

    /**
     * @brief Gère l'événement de pression sur la barre de défilement.
     * @param tx Coordonnée X du toucher.
     * @param ty Coordonnée Y du toucher.
     * @param contenuLargeur Largeur totale du contenu.
     * @param contenuHauteur Hauteur totale du contenu.
     * @param scrollX Position de défilement horizontale actuelle.
     * @param scrollY Position de défilement verticale actuelle.
     * @param estHorizontal Vrai si c'est une barre horizontale, faux sinon.
     * @return Vrai si la pression a été gérée par la barre de défilement (i.e., sur le curseur).
     */
    bool gererPression(int tx, int ty, int contenuLargeur, int contenuHauteur, int scrollX, int scrollY, bool estHorizontal);

    /**
     * @brief Gère l'événement de glissement sur la barre de défilement.
     * @param tx Coordonnée X du toucher actuel.
     * @param ty Coordonnée Y du toucher actuel.
     * @param contenuLargeur Largeur totale du contenu.
     * @param contenuHauteur Hauteur totale du contenu.
     * @param scrollX Position de défilement horizontale actuelle.
     * @param scrollY Position de défilement verticale actuelle.
     * @param estHorizontal Vrai si c'est une barre horizontale, faux sinon.
     * @param dragStartX Coordonnée X du début du glissement.
     * @param dragStartY Coordonnée Y du début du glissement.
     * @param dragStartScrollX Position de défilement X au début du glissement.
     * @param dragStartScrollY Position de défilement Y au début du glissement.
     * @return La nouvelle position de défilement (scrollX ou scrollY) après le glissement.
     */
    int gererGlissement(int tx, int ty, int contenuLargeur, int contenuHauteur, int scrollX, int scrollY, bool estHorizontal, int dragStartX, int dragStartY, int dragStartScrollX, int dragStartScrollY);

    /**
     * @brief Réinitialise l'état de glissement de la barre de défilement.
     */
    void reinitialiserGlissement();

private:
    UIRect _zoneConteneur;
    StyleBarreDeDefilement _style;

    bool _estEnGlissementCurseur = false; // Indique si le curseur est en cours de glissement
    int _dragStartX = 0;
    int _dragStartY = 0;
    int _dragStartScrollX = 0;
    int _dragStartScrollY = 0;
    int _dragStartThumbX = 0; // Position du curseur au début du glissement
    int _dragStartThumbY = 0; // Position du curseur au début du glissement

    // Aide pour calculer le rectangle du curseur
    UIRect calculerRectCurseur(int contenuLargeur, int contenuHauteur, int scrollX, int scrollY, bool estHorizontal) const;
};

#endif // BARRE_DE_DEFILEMENT_H
