/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    bras-robotique.cpp
 *  @brief   Commande des bras du robot (servomoteurs sur carte PCA9685).
 *
 *  @details Code des fonctions déclarées dans bras-robotique.h.
 *           Chaque fonction du .h doit être écrite ici, avec exactement la même
 *           signature. Les explications (paramètres, retour) sont dans le .h.
 *
 *  @author  Samit Adelyar
 *  @date    2026-11-13
 * ============================================================================
 */

#include <bras-robotique/bras-robotique.h>

// --- Variables globales (déclarées « extern » dans le .h) ---
Adafruit_PWMServoDriver pca9685 = Adafruit_PWMServoDriver(ADRESSE_PCA9685);
// Position inconnue au démarrage : on part du milieu de la course
uint8_t anglesActuels[NB_SERVOS_BRAS] = {90, 90, 90, 90};
float vitesseBras = VITESSE_NORMALE;
bool brasDroitActif = true;

// false si le servo est du côté droit et que le bras droit est désactivé
static bool ServoActif(uint8_t servo){
    if (brasDroitActif) return true;
    return servo != EPAULE_DROITE && servo != COUDE_DROIT;
}

// Délai divisé par le facteur de vitesse (au moins 1 ms).
// Un facteur nul ou négatif est traité comme la vitesse normale.
static unsigned long DelaiAjuste(unsigned long delaiMs, float facteurVitesse){
    if (facteurVitesse <= 0.0f) facteurVitesse = VITESSE_NORMALE;
    unsigned long delai = (unsigned long)(delaiMs / facteurVitesse);
    return delai < 1 ? 1 : delai;
}

// Angle vu « côté gauche » -> angle réel pour un servo du côté droit
static uint8_t Miroir(uint8_t angle){
    angle = constrain(angle, ANGLE_MIN, ANGLE_MAX);
    return COTE_DROIT_INVERSE ? ANGLE_MAX - angle : angle;
}

// Angle BRUT permis pour un servo (après l'effet miroir pour le côté droit)
static uint8_t LimiterBrut(ServoBras servo, uint8_t angle){
    if (servo == COUDE_GAUCHE) {
        return constrain(angle, ANGLE_COUDE_MIN, ANGLE_COUDE_MAX);
    }
    if (servo == COUDE_DROIT) {
        // Plage logique 30..60 -> plage brute 120..150 si le côté droit est inversé
        uint8_t a = Miroir(ANGLE_COUDE_DROIT_MIN), b = Miroir(ANGLE_COUDE_DROIT_MAX);
        return constrain(angle, min(a, b), max(a, b));
    }
    return constrain(angle, ANGLE_MIN, ANGLE_MAX);
}

// Angle de pose du coude droit (75..105) -> angle BRUT pour son servo :
// conversion vers sa vraie plage 30..60, puis effet miroir.
static uint8_t anglesPose[NB_SERVOS_BRAS] = {90, 90, 90, 90}; // dernier angle demandé

uint8_t AngleServo(ServoBras servo, uint8_t anglePose){
    int angle;   // int : la correction peut faire passer sous 0 ou au-dessus de 180

    if (servo == COUDE_GAUCHE || servo == COUDE_DROIT) {
        anglePose = constrain(anglePose, ANGLE_COUDE_MIN, ANGLE_COUDE_MAX);
    } else {
        // Plancher commun : les deux épaules s'arrêtent au même niveau en bas
        uint8_t plancher = ANGLE_EPAULE_PLANCHER;
        if (servo == EPAULE_DROITE) plancher += RELEVE_PLANCHER_EPAULE_DROITE;
        anglePose = constrain(anglePose, plancher, ANGLE_MAX);
    }
    anglesPose[servo] = anglePose;

    switch (servo) {
    case EPAULE_GAUCHE:
        angle = anglePose + CORRECTION_EPAULE_GAUCHE;
        break;
    case COUDE_GAUCHE:
        angle = anglePose + CORRECTION_COUDE_GAUCHE;
        break;
    case EPAULE_DROITE:
        angle = anglePose + CORRECTION_EPAULE_DROITE;
        break;
    default: // COUDE_DROIT : plage de pose 75..105 -> sa vraie plage 30..60
        angle = map(anglePose, ANGLE_COUDE_MIN, ANGLE_COUDE_MAX,
                    ANGLE_COUDE_DROIT_MIN, ANGLE_COUDE_DROIT_MAX)
              + CORRECTION_COUDE_DROIT;
        break;
    }

    angle = constrain(angle, ANGLE_MIN, ANGLE_MAX);
    bool droit = (servo == EPAULE_DROITE || servo == COUDE_DROIT);
    if (droit) angle = Miroir(angle);
    return LimiterBrut(servo, angle);   // limites de sécurité des coudes
}

void BrasInit(float facteurVitesse, bool allerAuRepos){
    pca9685.begin();                          // démarre l'I2C (pins 20/21)
    pca9685.setPWMFreq(FREQUENCE_SERVO_HZ);   // 50 Hz pour des servos
    delay(10);                                // laisse la carte démarrer

    // Vérifie que la carte répond sur l'I2C (begin() ne le dit pas)
    Wire.beginTransmission(ADRESSE_PCA9685);
    if (Wire.endTransmission() == 0) {
        Serial.print("[OK] Bras : carte PCA9685 detectee (0x");
        Serial.print(ADRESSE_PCA9685, HEX);
        Serial.println(")");
    } else {
        Serial.println("[ERREUR] Bras : carte PCA9685 introuvable (pont A0 ? fils I2C 20/21 ?)");
    }

    // Envoie une première commande à chaque servo actif. Sans ça, un servo déjà
    // « à la bonne position » selon anglesActuels (ex. coude à 90 = repos)
    // ne recevrait jamais de signal et resterait mou (aucune force).
    for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++) {
        if (ServoActif(i)) {
            BougerServo((ServoBras)i, anglesActuels[i]);
        }
    }

    if (allerAuRepos) {
        BrasAuRepos(facteurVitesse);
        Serial.println("[OK] Bras au repos");
    }
}

void AfficherAnglesBras(){
    // Angle demandé = celui écrit dans les poses ; angle servo = celui
    // réellement envoyé (après plage du coude droit, correction et miroir).
    const char *noms[NB_SERVOS_BRAS];
    noms[EPAULE_GAUCHE] = "Epaule gauche";
    noms[COUDE_GAUCHE]  = "Coude gauche ";
    noms[EPAULE_DROITE] = "Epaule droite";
    noms[COUDE_DROIT]   = "Coude droit  ";

    Serial.println("--- Angles des servos ---");
    for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++) {
        Serial.print(noms[i]);
        Serial.print(" (canal ");
        Serial.print(CANAL_SERVO[i]);
        Serial.print(") : demande ");
        Serial.print(anglesPose[i]);
        Serial.print(" deg   [servo : ");
        Serial.print(anglesActuels[i]);
        Serial.println(" deg]");
    }
}

void BougerServo(ServoBras servo, uint8_t angle){
    angle = LimiterBrut(servo, angle);
    // Les coudes gardent l'ancienne plage d'impulsions (collés avec elle)
    bool coude = (servo == COUDE_GAUCHE || servo == COUDE_DROIT);
    uint16_t impulsion = coude
        ? map(angle, ANGLE_MIN, ANGLE_MAX, IMPULSION_COUDE_MIN, IMPULSION_COUDE_MAX)
        : map(angle, ANGLE_MIN, ANGLE_MAX, IMPULSION_MIN, IMPULSION_MAX);
    pca9685.setPWM(CANAL_SERVO[servo], 0, impulsion);
    anglesActuels[servo] = angle;
}

void BougerServoDoucement(ServoBras servo, uint8_t angle){
    // Même limite que BougerServo, sinon la boucle ne finirait jamais
    angle = LimiterBrut(servo, angle);
    while(anglesActuels[servo] != angle){
        if(anglesActuels[servo] < angle)
            BougerServo(servo, anglesActuels[servo] + 1);
        else
            BougerServo(servo, anglesActuels[servo] - 1);
        delay(DELAI_PAR_DEGRE_MS);
    }
}

void BrasAuRepos(float facteurVitesse){
    PositionBras(ANGLE_REPOS_EPAULE, ANGLE_REPOS_COUDE,
                 ANGLE_REPOS_EPAULE, ANGLE_REPOS_COUDE, facteurVitesse);
}

void PositionBras(uint8_t epauleGauche, uint8_t coudeGauche,
                  uint8_t epauleDroite, uint8_t coudeDroit,
                  float facteurVitesse){
    // Cible de chaque servo, rangée par numéro de canal (voir enum ServoBras).
    // Côté droit monté en miroir : même geste = angle inversé.
    uint8_t cibles[NB_SERVOS_BRAS];
    cibles[EPAULE_GAUCHE] = AngleServo(EPAULE_GAUCHE, epauleGauche);
    cibles[COUDE_GAUCHE]  = AngleServo(COUDE_GAUCHE, coudeGauche);
    cibles[EPAULE_DROITE] = AngleServo(EPAULE_DROITE, epauleDroite);
    cibles[COUDE_DROIT]   = AngleServo(COUDE_DROIT, coudeDroit);

    const unsigned long delai = DelaiAjuste(DELAI_PAR_DEGRE_MS, facteurVitesse);

    // Chaque tour : tous les servos qui ne sont pas arrivés avancent d'un degré.
    // Ils bougent donc ensemble, au lieu d'un après l'autre.
    bool enMouvement = true;
    while (enMouvement) {
        enMouvement = false;
        for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++) {
            if (!ServoActif(i)) continue;   // bras droit désactivé : on n'y touche pas
            if (anglesActuels[i] < cibles[i]) {
                BougerServo((ServoBras)i, anglesActuels[i] + 1);
                enMouvement = true;
            } else if (anglesActuels[i] > cibles[i]) {
                BougerServo((ServoBras)i, anglesActuels[i] - 1);
                enMouvement = true;
            }
        }
        if (enMouvement) delay(delai);
    }
}

// ----------------------------------------------------------------------------
// Danses de bras NON BLOQUANTES.
// Une danse = des poses répétées nbTours fois, puis retour au repos.
// DemarrerDanseBras() choisit la danse et revient tout de suite ;
// ActualiserBras(), appelée très souvent, fait avancer les servos.
//
// Épaule 0 = bras en bas (repos), plus grand = plus haut. Coudes : 75 à 105.
// Angles de départ, à ajuster sur le robot.
// Ordre : épaule G, coude G, épaule D, coude D.
// ----------------------------------------------------------------------------

static const PoseBras POSES_DANSE_1[] = {   // A4 — bras levés, coudes battent
    {120, 75, 120, 75},
    {120, 105, 120, 105},
};
static const PoseBras POSES_DANSE_2[] = {   // A5 — vague
    {120, 90, 30, 90},
    {30, 90, 120, 90},
};
static const PoseBras POSES_DANSE_3[] = {   // A6 — DJ, bras droit qui scratche
    {120, 90, 60, 75},
    {120, 90, 60, 105},
};

static const DanseBras DANSES[NB_MOUVEMENTS_BRAS] = {
    {POSES_DANSE_1, sizeof(POSES_DANSE_1) / sizeof(PoseBras), 4},
    {POSES_DANSE_2, sizeof(POSES_DANSE_2) / sizeof(PoseBras), 3},
    {POSES_DANSE_3, sizeof(POSES_DANSE_3) / sizeof(PoseBras), 6},
};

static const PoseBras POSE_REPOS = {ANGLE_REPOS_EPAULE, ANGLE_REPOS_COUDE,
                                    ANGLE_REPOS_EPAULE, ANGLE_REPOS_COUDE};

// Au plus ce nombre de degrés rattrapés en un appel (si ActualiserBras n'a pas
// été appelée pendant longtemps, on ne saute pas brusquement).
const uint8_t MAX_PAS_PAR_APPEL = 10;

// --- État de la danse en cours ---
static const DanseBras *danseEnCours = nullptr; // nullptr = pas de danse
static uint8_t indexPose = 0;
static uint8_t tour = 0;
static bool retourAuRepos = false;
static uint8_t cibles[NB_SERVOS_BRAS];          // angles bruts visés
static unsigned long dernierPas = 0;

// Transforme une pose en angles bruts (miroir à droite, coudes limités)
static void ViserPose(const PoseBras &pose){
    cibles[EPAULE_GAUCHE] = AngleServo(EPAULE_GAUCHE, pose.epauleGauche);
    cibles[COUDE_GAUCHE]  = AngleServo(COUDE_GAUCHE, pose.coudeGauche);
    cibles[EPAULE_DROITE] = AngleServo(EPAULE_DROITE, pose.epauleDroite);
    cibles[COUDE_DROIT]   = AngleServo(COUDE_DROIT, pose.coudeDroit);
}

// Avance chaque servo d'UN degré vers sa cible. Retourne true si tous sont arrivés.
static bool UnPasVersCibles(){
    bool tousArrives = true;
    for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++) {
        if (!ServoActif(i)) continue;       // bras droit désactivé : on n'y touche pas
        if (anglesActuels[i] < cibles[i]) {
            BougerServo((ServoBras)i, anglesActuels[i] + 1);
            tousArrives = false;
        } else if (anglesActuels[i] > cibles[i]) {
            BougerServo((ServoBras)i, anglesActuels[i] - 1);
            tousArrives = false;
        }
    }
    return tousArrives;
}

// Un pas de danse : un degré, et passage à la pose suivante si elle est atteinte.
// Retourne false quand la danse est finie (bras revenus au repos).
static bool UnPasDeDanse(){
    if (!UnPasVersCibles()) return true;                 // pose pas encore atteinte

    // --- La pose est atteinte : on passe à la suivante ---
    if (retourAuRepos) {                                 // le repos était la dernière
        danseEnCours = nullptr;
        return false;
    }
    indexPose++;
    if (indexPose >= danseEnCours->nbPoses) {            // fin d'un tour
        indexPose = 0;
        tour++;
        if (tour >= danseEnCours->nbTours) {             // tous les tours faits
            retourAuRepos = true;
            ViserPose(POSE_REPOS);
            return true;
        }
    }
    ViserPose(danseEnCours->poses[indexPose]);
    return true;
}

void DemarrerDanseBras(uint8_t numero){
    if (numero < 1 || numero > NB_MOUVEMENTS_BRAS) return; // ex. message corrompu
    danseEnCours  = &DANSES[numero - 1];
    indexPose     = 0;
    tour          = 0;
    retourAuRepos = false;
    dernierPas    = millis();
    ViserPose(danseEnCours->poses[0]);
}   // revient tout de suite : rien ne bouge encore

bool ActualiserBras(float facteurVitesse){
    if (danseEnCours == nullptr) return false;           // rien à faire

    // Délai recalculé à chaque appel : la vitesse peut changer en pleine danse
    const unsigned long delaiPas = DelaiAjuste(DELAI_PAR_DEGRE_MS, facteurVitesse);
    unsigned long ecoule = millis() - dernierPas;
    if (ecoule < delaiPas) return true;                  // pas encore le moment

    // Autant de degrés que le temps écoulé le permet : la vitesse reste juste
    // même si on est appelé toutes les 10 ms alors qu'un pas dure 5 ms.
    uint8_t nbPas = min(ecoule / delaiPas, (unsigned long)MAX_PAS_PAR_APPEL);
    dernierPas = millis();
    for (uint8_t k = 0; k < nbPas; k++) {
        if (!UnPasDeDanse()) return false;               // danse finie
    }
    return true;
}

bool BrasEnDanse(){
    return danseEnCours != nullptr;
}

void ArreterDanseBras(){
    danseEnCours = nullptr;   // les servos restent où ils sont
}

void LancerMouvementBras(uint8_t numero, float facteurVitesse){
    DemarrerDanseBras(numero);
    while (ActualiserBras(facteurVitesse)) { }   // attend la fin (bloquant)
}

void MouvementBras1(float facteurVitesse){ LancerMouvementBras(1, facteurVitesse); }
void MouvementBras2(float facteurVitesse){ LancerMouvementBras(2, facteurVitesse); }
void MouvementBras3(float facteurVitesse){ LancerMouvementBras(3, facteurVitesse); }

uint8_t DemarrerDanseBrasAuHasard(){
    // Ordre de passage des danses, remélangé à chaque tour (« shuffle »)
    static uint8_t ordre[NB_MOUVEMENTS_BRAS];
    static uint8_t prochain = NB_MOUVEMENTS_BRAS; // tour fini : on mélange au 1er appel
    static uint8_t dernierJoue = 0;

    if (prochain >= NB_MOUVEMENTS_BRAS) {
        for (uint8_t i = 0; i < NB_MOUVEMENTS_BRAS; i++) {
            ordre[i] = i + 1;
        }
        // Mélange de Fisher-Yates : chaque ordre a la même chance de sortir
        for (uint8_t i = NB_MOUVEMENTS_BRAS - 1; i > 0; i--) {
            uint8_t j = random(i + 1);   // 0 à i
            uint8_t temp = ordre[i];
            ordre[i] = ordre[j];
            ordre[j] = temp;
        }
        // Pas deux fois la même de suite entre deux tours
        if (NB_MOUVEMENTS_BRAS > 1 && ordre[0] == dernierJoue) {
            uint8_t temp = ordre[0];
            ordre[0] = ordre[1];
            ordre[1] = temp;
        }
        prochain = 0;
    }

    dernierJoue = ordre[prochain++];
    DemarrerDanseBras(dernierJoue);
    return dernierJoue;
}

void Pose67(bool gaucheEnHaut){
    // Le 6-7 a priorité : on coupe la danse en cours, sinon ActualiserBras()
    // ramènerait les servos vers ses poses.
    ArreterDanseBras();

    // Le 6-7 se fait avec les avant-bras : épaules en bas, les COUDES bougent.
    uint8_t coudeGauche = gaucheEnHaut ? ANGLE_67_COUDE_HAUT : ANGLE_67_COUDE_BAS;
    uint8_t coudeDroit  = gaucheEnHaut ? ANGLE_67_COUDE_BAS_DROIT : ANGLE_67_COUDE_HAUT;

    // BougerServo et non PositionBras : on saute directement à l'angle,
    // c'est beaucoup plus rapide (PositionBras avance de 1° à la fois).
    BougerServo(EPAULE_GAUCHE, AngleServo(EPAULE_GAUCHE, ANGLE_67_EPAULE));
    BougerServo(EPAULE_DROITE, AngleServo(EPAULE_DROITE, ANGLE_67_EPAULE));
    BougerServo(COUDE_GAUCHE, AngleServo(COUDE_GAUCHE, coudeGauche));
    BougerServo(COUDE_DROIT, AngleServo(COUDE_DROIT, coudeDroit));
}

uint16_t Spam67(unsigned long dureeMs, float facteurVitesse){
    const unsigned long delai = DelaiAjuste(DELAI_67_MS, facteurVitesse);
    uint16_t compteur = 0;
    unsigned long debut = millis();

    while (millis() - debut < dureeMs) {
        Pose67(true);            // 6
        delay(delai);
        Pose67(false);           // 7
        delay(delai);
        compteur++;
    }

    BrasAuRepos(facteurVitesse);
    Serial.print("6-7 faits : ");
    Serial.println(compteur);
    return compteur;
}
