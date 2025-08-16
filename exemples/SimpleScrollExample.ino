#include <TFT_eSPI.h>          // Bibliothèque pour le contrôle de l'écran TFT
#include <U8g2_for_TFT_eSPI.h> // Bibliothèque pour le rendu de polices de caractères avancées
#include "u8g2_fonts.h"        // Fichiers de polices pour U8g2

#include "UIScrollContainer.h" // Le composant de conteneur défilant
#include "UILabel.h"           // Le composant de label
#include "UIButton.h"          // Le composant de bouton
#include "UIComponent.h"       // Classe de base pour tous les composants
#include "UITypes/UIRect.h"    // Pour la structure UIRect
#include "UITypes/Theme.h"     // Pour les couleurs TFT_... si non définies ailleurs
#include "UIButtonStyle.h"     // Pour le style de bouton
#include "UILabelStyle.h"      // Pour le style de label

// Définition de la broche pour le contrôle du rétroéclairage de l'écran (exemple)
#define BACKLIGHT_PIN 32

// Objets globaux pour l'écran et les polices
TFT_eSPI tft = TFT_eSPI();
U8g2_for_TFT_eSPI u8g2;

// Déclaration du conteneur de défilement
std::unique_ptr<UIScrollContainer> scrollContainer;

// Variables pour la gestion du toucher
static bool wasTouched = false;
static uint16_t touchX = 0, touchY = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("Démarrage de l'exemple UIScrollContainer");

    // Initialisation du rétroéclairage (si applicable)
    pinMode(BACKLIGHT_PIN, OUTPUT);
    analogWrite(BACKLIGHT_PIN, 255); // Luminosité maximale

    // Initialisation de l'écran TFT
    tft.begin();
    tft.setRotation(3); // Ajustez la rotation selon votre écran
    tft.fillScreen(TFT_BLACK);

    // Calibration tactile (exemple, utilisez vos propres données de calibration)
    uint16_t calData[5] = { 255, 3626, 216, 3663, 1 };
    tft.setTouch(calData);

    // Initialisation de U8g2 pour les polices
    u8g2.begin(tft);

    // --- Définition des styles ---
    UIScrollContainerStyle scrollContainerStyle = {
        .bgColor = TFT_BLACK,
        .borderColor = TFT_WHITE,
        .styleBarreDefilement = {
            .couleurFond = TFT_DARKGREY,
            .couleurCurseur = TFT_LIGHTGREY,
            .largeur = 8
        }
    };

    UILabelStyle labelStyle;
    labelStyle.font = u8g2_font_profont17_tf;
    labelStyle.textColor = TFT_WHITE;
    labelStyle.bgColor = TFT_BLACK;
    labelStyle.disabledTextColor = TFT_DARKGREY;

    UIButtonStyle buttonStyle;
    buttonStyle.font = u8g2_font_profont17_tf;
    buttonStyle.textColor = TFT_WHITE;
    buttonStyle.fillColor = TFT_BLUE;
    buttonStyle.pressedTextColor = TFT_WHITE;
    buttonStyle.pressedFillColor = TFT_DARKGREY;
    buttonStyle.outlineColor = TFT_WHITE;
    buttonStyle.cornerRadius = 5;

    // --- Création du UIScrollContainer ---
    // Le conteneur prend 80% de la largeur et de la hauteur de l'écran, centré
    int containerWidth = tft.width() * 0.8;
    int containerHeight = tft.height() * 0.8;
    int containerX = (tft.width() - containerWidth) / 2;
    int containerY = (tft.height() - containerHeight) / 2;

    UIRect scrollContainerRect(containerX, containerY, containerWidth, containerHeight);
    scrollContainer = std::make_unique<UIScrollContainer>(scrollContainerRect, scrollContainerStyle);

    // --- Ajout de contenu au conteneur de défilement ---
    int currentY = 5; // Position Y de départ pour les enfants
    for (int i = 0; i < 20; ++i) {
        String labelText = "Élément défilant " + String(i + 1);
        auto label = new UILabel(u8g2, {5, currentY, 150, 20}, labelText, labelStyle);
        scrollContainer->addChild(std::unique_ptr<UILabel>(label));
        currentY += 25; // Déplace vers le bas pour le prochain label
    }

    // Ajout d'un bouton à l'intérieur du conteneur défilant
    auto scrollButton = new UIButton(u8g2, {5, currentY + 10, 150, 40}, "Bouton Scroll", buttonStyle);
    scrollButton->onRelease([]() {
        Serial.println("Bouton dans le conteneur défilant cliqué !");
    });
    scrollContainer->addChild(std::unique_ptr<UIButton>(scrollButton));
    currentY += 50; // Ajuste la position Y après le bouton

    // Très important : Mettre à jour la taille du contenu après avoir ajouté tous les enfants
    scrollContainer->updateContentSize();

    // Marque le conteneur comme sale pour le premier dessin
    scrollContainer->setDirty(true);
}

void loop() {
    // Gestion des événements tactiles
    bool isTouched = tft.getTouch(&touchX, &touchY);

    if (isTouched && !wasTouched) { // Événement de pression
        scrollContainer->handlePress(tft, touchX, touchY);
    } else if (!isTouched && wasTouched) { // Événement de relâchement
        scrollContainer->handleRelease(tft, touchX, touchY);
    } else if (isTouched) { // Événement de glissement
        scrollContainer->handleDrag(tft, touchX, touchY);
    }

    wasTouched = isTouched;

    // Dessin de l'UI si nécessaire
    if (scrollContainer->isDirty()) {
        scrollContainer->draw(tft);
    }

    delay(20); // Petite pause pour éviter une utilisation excessive du CPU
}
