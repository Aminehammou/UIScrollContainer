# UIScrollContainer

Le `UIScrollContainer` est un composant d'interface utilisateur (UI) conçu pour afficher un contenu plus grand que sa zone visible, en permettant le défilement horizontal et/ou vertical. Il est particulièrement utile pour les écrans tactiles où l'espace est limité et où la navigation dans de longues listes ou de grands panneaux est nécessaire.

## Fonctionnalités

*   **Conteneur de Composants**: Peut contenir n'importe quel `UIComponent` comme enfant, permettant ainsi d'organiser des interfaces complexes.
*   **Défilement Automatique**: Détecte si le contenu dépasse les limites du conteneur et affiche automatiquement les barres de défilement nécessaires (horizontale et/ou verticale).
*   **Interaction Tactile**: Gère les événements de pression, de glissement et de relâchement pour permettre le défilement du contenu et l'interaction directe avec les barres de défilement.
*   **Découpage (Clipping)**: Assure que seul le contenu visible dans la zone du conteneur est dessiné, évitant ainsi les débordements visuels.
*   **Optimisation du Dessin**: Redessine intelligemment l'arrière-plan et la bordure du conteneur uniquement lorsque cela est nécessaire, réduisant ainsi le scintillement.

## Fonctionnement Détaillé

Le `UIScrollContainer` hérite de `UIComponent` et gère une collection de `std::unique_ptr<UIComponent>` pour ses enfants.

1.  **`updateContentSize()`**: Cette méthode est cruciale. Elle est appelée chaque fois qu'un enfant est ajouté ou que la taille du conteneur change. Elle calcule la largeur et la hauteur totales occupées par tous les enfants (`_contentWidth`, `_contentHeight`). Elle détermine ensuite si les barres de défilement horizontales (`_hScrollBarVisible`) et/ou verticales (`_vScrollBarVisible`) doivent être affichées en comparant la taille du contenu à la taille visible du conteneur. Elle ajuste également les dimensions effectives du conteneur pour tenir compte de l'espace pris par les barres de défilement. Enfin, elle appelle `clampScroll()` pour s'assurer que les positions de défilement actuelles sont valides.

2.  **`handlePress()`, `handleRelease()`, `handleDrag()`**: Ces méthodes gèrent les interactions tactiles.
    *   Lors d'une pression (`handlePress`), le conteneur vérifie si le toucher est sur une barre de défilement visible. Si c'est le cas, il initialise un glissement de barre de défilement. Sinon, il initialise un glissement de contenu et propage l'événement de pression aux enfants.
    *   Lors d'un glissement (`handleDrag`), si un glissement de barre de défilement est actif, il utilise la classe `BarreDeDefilement` pour calculer la nouvelle position de défilement. Si c'est un glissement de contenu, il met à jour `_scrollX` et `_scrollY` en fonction du mouvement du doigt. Dans tous les cas de défilement, il appelle `clampScroll()` pour maintenir les positions dans les limites.
    *   Lors d'un relâchement (`handleRelease`), il réinitialise les drapeaux de glissement et propage l'événement aux enfants si un glissement de contenu était en cours.

3.  **`drawInternal()`**: Cette méthode est responsable du rendu visuel.
    *   Elle dessine l'arrière-plan et la bordure du conteneur, mais seulement si le drapeau `_backgroundDirty` est activé ou si un redessin forcé est demandé, ce qui optimise les performances et réduit le scintillement.
    *   Elle calcule un `clippingRect` qui représente la zone de contenu visible, en tenant compte de l'espace occupé par les barres de défilement.
    *   Elle appelle `applyClipping()` pour définir la région de découpage sur l'écran.
    *   Elle parcourt tous les enfants, ajuste temporairement leur position pour tenir compte du défilement et de la position du conteneur, puis les dessine.
    *   Après avoir dessiné les enfants, elle appelle `removeClipping()` pour réinitialiser la région de découpage à l'écran entier.
    *   Enfin, elle utilise les objets `BarreDeDefilement` (`_barreDeDefilementHorizontale`, `_barreDeDefilementVerticale`) pour dessiner les barres de défilement si elles sont visibles.

4.  **`applyClipping()` et `removeClipping()`**: Ces méthodes utilisent `tft.setViewport()` et `tft.resetViewport()` de la bibliothèque `TFT_eSPI` pour contrôler la zone de dessin. `applyClipping` définit la zone de découpage sur la zone interne du conteneur (avec un ajustement pour une bordure de 1 pixel), et `removeClipping` réinitialise le découpage à l'écran entier.

5.  **`clampScroll()`**: Cette fonction assure que les valeurs de `_scrollX` et `_scrollY` restent toujours dans les limites valides, empêchant le défilement au-delà du début ou de la fin du contenu. Elle prend en compte l'espace des barres de défilement pour calculer les limites maximales de défilement.

## Utilisation

Pour utiliser `UIScrollContainer`, vous devez :

1.  **Inclure l'en-tête**: `#include "UIScrollContainer.h"`
2.  **Définir un style**: Créez une instance de `UIScrollContainerStyle` et configurez ses couleurs et la largeur des barres de défilement.
    ```cpp
    UIScrollContainerStyle monStyleScroll = {
        .bgColor = TFT_BLACK,
        .borderColor = TFT_WHITE,
        .styleBarreDefilement = {
            .couleurFond = TFT_DARKGREY,
            .couleurCurseur = TFT_LIGHTGREY,
            .largeur = 8
        }
    };
    ```
3.  **Instancier le conteneur**: Créez une instance de `UIScrollContainer` en lui passant un `UIRect` pour sa position et sa taille, ainsi que votre style.
    ```cpp
    UIRect rectConteneur(10, 40, 300, 200); // x, y, largeur, hauteur
    auto monConteneurScroll = new UIScrollContainer(rectConteneur, monStyleScroll);
    ```
4.  **Ajouter des enfants**: Utilisez la méthode `addChild()` pour ajouter des `std::unique_ptr<UIComponent>` au conteneur.
    ```cpp
    // Exemple d'ajout de labels
    for (int i = 0; i < 10; ++i) {
        auto label = new UILabel(u8g2, {5, i * 25, 150, 20}, "Item " + String(i), monStyleLabel);
        monConteneurScroll->addChild(std::unique_ptr<UILabel>(label));
    }
    ```
5.  **Mettre à jour la taille du contenu**: Après avoir ajouté tous les enfants, appelez `updateContentSize()` pour que le conteneur calcule les dimensions de son contenu et la visibilité des barres de défilement.
    ```cpp
    monConteneurScroll->updateContentSize();
    ```
6.  **Intégration dans la boucle principale**: Assurez-vous que les méthodes `handlePress`, `handleRelease`, `handleDrag` et `draw` du `UIScrollContainer` sont appelées dans votre boucle principale (`loop()`) et votre fonction de dessin (`drawUI()`) comme pour tout autre `UIComponent`.

## Corrections Visuelles Restantes

Bien que des efforts aient été faits pour optimiser le dessin et le découpage, il est possible que des ajustements visuels mineurs soient encore nécessaires en fonction de l'environnement d'exécution spécifique (type d'écran, performances du microcontrôleur, etc.).

*   **Flickering résiduel**: Dans certains scénarios, un léger scintillement pourrait encore être perceptible, notamment lors de défilements rapides ou sur des plateformes moins performantes. Des optimisations supplémentaires au niveau du dessin des enfants ou de la gestion des zones "sales" pourraient être envisagées.
*   **Rendu des bordures**: L'ajustement de 1 pixel pour la bordure dans `applyClipping` est une hypothèse. Si la bordure de votre `UIScrollContainer` a une épaisseur différente ou si le rendu de `TFT_eSPI` est particulier, cela pourrait nécessiter un ajustement précis des valeurs `+1` et `-2` dans `tft.setViewport`.
*   **Comportement des barres de défilement**: Le comportement visuel et interactif des barres de défilement peut être affiné pour une meilleure expérience utilisateur (par exemple, des animations de défilement plus fluides, un feedback visuel lors du glissement du curseur).
