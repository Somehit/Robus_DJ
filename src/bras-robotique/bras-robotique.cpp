/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    bras-robotique.cpp
 *  @brief   Commande des bras du robot (voir bras-robotique.h).
 *  @author  Samit Adelyar
 *  @date    2026-11-13
 * ============================================================================
 */

#include <bras-robotique/bras-robotique.h>

Adafruit_PWMServoDriver pca9685 = Adafruit_PWMServoDriver(ADRESSE_PCA9685);
uint8_t anglesActuels[NB_SERVOS_BRAS] = {90, 90, 90, 90};  // position inconnue au démarrage
float vitesseBras = VITESSE_NORMALE;

static float positionPrecise[NB_SERVOS_BRAS] = {90, 90, 90, 90};  // angle à virgule

// Angle vu « côté gauche » -> angle pour un servo du côté droit
static uint8_t Miroir(uint8_t angle){
    angle = constrain(angle, ANGLE_MIN, ANGLE_MAX);
    return COTE_DROIT_INVERSE ? ANGLE_MAX - angle : angle;
}

// Limites de sécurité d'un servo, en angle brut
static uint8_t LimiterBrut(ServoBras servo, uint8_t angle){
    if (servo == COUDE_GAUCHE) {
        return constrain(angle, ANGLE_COUDE_MIN + CORRECTION_COUDE_GAUCHE,
                                ANGLE_COUDE_MAX + CORRECTION_COUDE_GAUCHE);
    }
    if (servo == COUDE_DROIT) {
        uint8_t a = Miroir(ANGLE_COUDE_DROIT_MIN), b = Miroir(ANGLE_COUDE_DROIT_MAX);
        return constrain(angle, min(a, b), max(a, b));
    }
    return constrain(angle, ANGLE_MIN, ANGLE_MAX);
}

uint8_t AngleServo(ServoBras servo, uint8_t anglePose){
    int angle;  // int : la correction peut sortir de 0..180

    if (servo == COUDE_GAUCHE || servo == COUDE_DROIT) {
        anglePose = constrain(anglePose, ANGLE_COUDE_MIN, ANGLE_COUDE_MAX);
    } else {
        uint8_t plancher = ANGLE_EPAULE_PLANCHER;
        if (servo == EPAULE_DROITE) plancher += RELEVE_PLANCHER_EPAULE_DROITE;
        anglePose = constrain(anglePose, plancher, ANGLE_MAX);
    }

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
    default:  // COUDE_DROIT : pose 75..105 -> sa vraie plage 28..58
        if (COUDE_DROIT_SENS_INVERSE) {
            angle = map(anglePose, ANGLE_COUDE_MIN, ANGLE_COUDE_MAX,
                        ANGLE_COUDE_DROIT_MAX, ANGLE_COUDE_DROIT_MIN);
        } else {
            angle = map(anglePose, ANGLE_COUDE_MIN, ANGLE_COUDE_MAX,
                        ANGLE_COUDE_DROIT_MIN, ANGLE_COUDE_DROIT_MAX);
        }
        angle += CORRECTION_COUDE_DROIT;
        break;
    }

    angle = constrain(angle, ANGLE_MIN, ANGLE_MAX);
    if (servo == EPAULE_DROITE || servo == COUDE_DROIT) angle = Miroir(angle);
    return LimiterBrut(servo, angle);
}

void BrasInit(float facteurVitesse){
    pca9685.begin();
    Wire.setWireTimeout(3000, true);  // un fil I2C qui lâche ne fige plus tout le robot
    pca9685.setPWMFreq(FREQUENCE_SERVO_HZ);
    delay(10);

    Wire.beginTransmission(ADRESSE_PCA9685);  // begin() ne dit pas si la carte répond
    if (Wire.endTransmission() == 0) {
        Serial.println("[OK] Bras : carte PCA9685 detectee (0x41)");
    } else {
        Serial.println("[ERREUR] Bras : carte PCA9685 introuvable (VCC ? fils I2C 20/21 ? pont A0 ?)");
    }

    // Premier signal à chaque servo, sinon un servo déjà « en place » resterait mou
    for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++) {
        BougerServo((ServoBras)i, anglesActuels[i]);
    }
    BrasAuRepos(facteurVitesse);
    Serial.println("[OK] Bras au repos");
}

void BougerServo(ServoBras servo, uint8_t angle){
    angle = LimiterBrut(servo, angle);
    bool coude = (servo == COUDE_GAUCHE || servo == COUDE_DROIT);
    uint16_t impulsion = coude
        ? map(angle, ANGLE_MIN, ANGLE_MAX, IMPULSION_COUDE_MIN, IMPULSION_COUDE_MAX)
        : map(angle, ANGLE_MIN, ANGLE_MAX, IMPULSION_MIN, IMPULSION_MAX);
    pca9685.setPWM(CANAL_SERVO[servo], 0, impulsion);
    anglesActuels[servo] = angle;
    positionPrecise[servo] = angle;
}

// ============================================================================
//  Mouvements doux : chaque mouvement accélère puis freine (courbe en S).
// ============================================================================

const unsigned long PERIODE_MAJ_SERVOS_MS = 10;  // évite de saturer le bus I2C

struct Segment {
    float depart[NB_SERVOS_BRAS];
    uint8_t cible[NB_SERVOS_BRAS];
    float dureeBaseMs;        // durée à la vitesse 1.0
    float progression;        // 0 = départ, 1 = arrivé
    unsigned long dernierMs;
    bool actif;
};

// Envoie un angle à virgule (pas d'effet « escalier » quand c'est lent)
static void EnvoyerAngle(ServoBras servo, float angle){
    angle = constrain(angle, (float)LimiterBrut(servo, ANGLE_MIN),
                             (float)LimiterBrut(servo, ANGLE_MAX));
    bool coude = (servo == COUDE_GAUCHE || servo == COUDE_DROIT);
    float impMin = coude ? IMPULSION_COUDE_MIN : IMPULSION_MIN;
    float impMax = coude ? IMPULSION_COUDE_MAX : IMPULSION_MAX;
    uint16_t impulsion = (uint16_t)(impMin + (impMax - impMin) * angle / ANGLE_MAX + 0.5f);

    pca9685.setPWM(CANAL_SERVO[servo], 0, impulsion);
    positionPrecise[servo] = angle;
    anglesActuels[servo] = (uint8_t)(angle + 0.5f);
}

// Prépare un segment ; dureeBaseMs = 0 : durée selon le plus grand écart
static void DemarrerSegment(Segment &seg, const uint8_t cibles[NB_SERVOS_BRAS],
                            float dureeBaseMs = 0){
    float ecartMax = 0;
    for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++) {
        float depart = positionPrecise[i];
        if ((uint8_t)(depart + 0.5f) != anglesActuels[i]) depart = anglesActuels[i];
        seg.depart[i] = depart;
        seg.cible[i]  = cibles[i];
        ecartMax = max(ecartMax, fabs(cibles[i] - depart));
    }
    seg.dureeBaseMs = (dureeBaseMs > 0) ? dureeBaseMs : ecartMax * DELAI_PAR_DEGRE_MS;
    seg.progression = 0;
    seg.dernierMs   = millis();
    seg.actif       = true;
}

// Avance le segment selon le temps écoulé (ne bloque pas). @return true si fini.
static bool AvancerSegment(Segment &seg, float facteurVitesse){
    if (!seg.actif) return true;
    if (facteurVitesse <= 0.0f) facteurVitesse = VITESSE_NORMALE;

    unsigned long maintenant = millis();
    unsigned long ecoule = maintenant - seg.dernierMs;
    if (ecoule < PERIODE_MAJ_SERVOS_MS && seg.dureeBaseMs > 0) return false;
    seg.dernierMs = maintenant;

    if (seg.dureeBaseMs <= 0) {
        seg.progression = 1;
    } else {
        seg.progression += ecoule * facteurVitesse / seg.dureeBaseMs;
        if (seg.progression > 1) seg.progression = 1;
    }

    float e = (1.0f - cos(PI * seg.progression)) / 2.0f;
    for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++) {
        float angle = seg.depart[i] + (seg.cible[i] - seg.depart[i]) * e;
        if (fabs(angle - positionPrecise[i]) > 0.05f || seg.progression >= 1) {
            EnvoyerAngle((ServoBras)i, angle);
        }
    }

    if (seg.progression >= 1) {
        seg.actif = false;
        return true;
    }
    return false;
}

// Segment complet (bloquant)
static void FaireSegment(const uint8_t cibles[NB_SERVOS_BRAS], float facteurVitesse,
                         float dureeBaseMs = 0){
    Segment seg;
    DemarrerSegment(seg, cibles, dureeBaseMs);
    while (!AvancerSegment(seg, facteurVitesse)) {
        delay(1);
    }
}

// Angles bruts d'une pose
static void CiblesPose(const PoseBras &pose, uint8_t cibles[NB_SERVOS_BRAS]){
    cibles[EPAULE_GAUCHE] = AngleServo(EPAULE_GAUCHE, pose.epauleGauche);
    cibles[COUDE_GAUCHE]  = AngleServo(COUDE_GAUCHE, pose.coudeGauche);
    cibles[EPAULE_DROITE] = AngleServo(EPAULE_DROITE, pose.epauleDroite);
    cibles[COUDE_DROIT]   = AngleServo(COUDE_DROIT, pose.coudeDroit);
}

void BrasAuRepos(float facteurVitesse){
    PositionBras(ANGLE_REPOS_EPAULE, ANGLE_REPOS_COUDE,
                 ANGLE_REPOS_EPAULE, ANGLE_REPOS_COUDE, facteurVitesse);
}

void PositionBras(uint8_t epauleGauche, uint8_t coudeGauche,
                  uint8_t epauleDroite, uint8_t coudeDroit,
                  float facteurVitesse){
    uint8_t cibles[NB_SERVOS_BRAS];
    CiblesPose({epauleGauche, coudeGauche, epauleDroite, coudeDroit}, cibles);
    FaireSegment(cibles, facteurVitesse);
}

// ============================================================================
//  Danses non bloquantes : DemarrerDanseBras() puis ActualiserBras() souvent.
//  Ordre des poses : épaule G, coude G, épaule D, coude D.
// ============================================================================

static const PoseBras POSES_DANSE_1[] = {   // A4 : bras levés, coudes battent
    {120, ANGLE_COUDE_MIN, 120, ANGLE_COUDE_MIN},
    {120, ANGLE_COUDE_MAX, 120, ANGLE_COUDE_MAX},
};
static const PoseBras POSES_DANSE_2[] = {   // A5 : vague
    {120, ANGLE_REPOS_COUDE, 30, ANGLE_REPOS_COUDE},
    {30, ANGLE_REPOS_COUDE, 120, ANGLE_REPOS_COUDE},
};
static const PoseBras POSES_DANSE_3[] = {   // A6 : DJ, bras droit qui scratche
    {120, ANGLE_REPOS_COUDE, 60, ANGLE_COUDE_MIN},
    {120, ANGLE_REPOS_COUDE, 60, ANGLE_COUDE_MAX},
};
static const PoseBras POSES_OISEAU[] = {    // ailes qui battent, avant-bras ouverts
    {ANGLE_OISEAU_EPAULE + AMPLITUDE_OISEAU, ANGLE_COUDE_MIN,
     ANGLE_OISEAU_EPAULE + AMPLITUDE_OISEAU, ANGLE_COUDE_MIN},
    {ANGLE_OISEAU_EPAULE - AMPLITUDE_OISEAU, ANGLE_COUDE_MIN,
     ANGLE_OISEAU_EPAULE - AMPLITUDE_OISEAU, ANGLE_COUDE_MIN},
};
static const PoseBras POSES_REVERSE_67[] = { // 6-7 avec les bras levés
    {ANGLE_EPAULE_HAUT_MAX, ANGLE_67_COUDE_HAUT, ANGLE_EPAULE_HAUT_MAX, ANGLE_67_COUDE_BAS_DROIT},
    {ANGLE_EPAULE_HAUT_MAX, ANGLE_67_COUDE_BAS,  ANGLE_EPAULE_HAUT_MAX, ANGLE_67_COUDE_HAUT},
};
static const PoseBras POSES_67[] = {         // 6-7 normal, épaules en bas
    {ANGLE_67_EPAULE, ANGLE_67_COUDE_HAUT, ANGLE_67_EPAULE, ANGLE_67_COUDE_BAS_DROIT},
    {ANGLE_67_EPAULE, ANGLE_67_COUDE_BAS,  ANGLE_67_EPAULE, ANGLE_67_COUDE_HAUT},
};

static const DanseBras DANSES[NB_MOUVEMENTS_BRAS] = {
    {POSES_DANSE_1, sizeof(POSES_DANSE_1) / sizeof(PoseBras), 4},
    {POSES_DANSE_2, sizeof(POSES_DANSE_2) / sizeof(PoseBras), 3},
    {POSES_DANSE_3, sizeof(POSES_DANSE_3) / sizeof(PoseBras), 6},
    {POSES_OISEAU, sizeof(POSES_OISEAU) / sizeof(PoseBras), 5},
    {POSES_REVERSE_67, sizeof(POSES_REVERSE_67) / sizeof(PoseBras), 8},
    {POSES_67, sizeof(POSES_67) / sizeof(PoseBras), 0, DUREE_DANSE_67_MS},
};

static const PoseBras POSE_REPOS = {ANGLE_REPOS_EPAULE, ANGLE_REPOS_COUDE,
                                    ANGLE_REPOS_EPAULE, ANGLE_REPOS_COUDE};

static const DanseBras *danseEnCours = nullptr;
static uint8_t indexPose = 0;
static uint8_t tour = 0;
static unsigned long debutDanse = 0;
static bool retourAuRepos = false;
static Segment segmentDanse;

static void ViserPose(const PoseBras &pose){
    uint8_t cibles[NB_SERVOS_BRAS];
    CiblesPose(pose, cibles);
    DemarrerSegment(segmentDanse, cibles);
}

// Passe à la pose suivante quand la pose visée est atteinte. @return false si finie.
static bool AvancerDanse(float facteurVitesse){
    if (!AvancerSegment(segmentDanse, facteurVitesse)) return true;

    if (retourAuRepos) {
        danseEnCours = nullptr;
        return false;
    }
    indexPose++;
    if (indexPose >= danseEnCours->nbPoses) {
        indexPose = 0;
        tour++;
        bool finie = (danseEnCours->dureeMs > 0)
            ? (millis() - debutDanse >= danseEnCours->dureeMs)
            : (tour >= danseEnCours->nbTours);
        if (finie) {
            retourAuRepos = true;
            ViserPose(POSE_REPOS);
            return true;
        }
    }
    ViserPose(danseEnCours->poses[indexPose]);
    return true;
}

void DemarrerDanseBras(uint8_t numero){
    if (numero < 1 || numero > NB_MOUVEMENTS_BRAS) return;
    danseEnCours  = &DANSES[numero - 1];
    indexPose     = 0;
    tour          = 0;
    debutDanse    = millis();
    retourAuRepos = false;
    ViserPose(danseEnCours->poses[0]);
}

bool ActualiserBras(float facteurVitesse){
    if (danseEnCours == nullptr) return false;
    return AvancerDanse(facteurVitesse);
}

bool BrasEnDanse(){
    return danseEnCours != nullptr;
}

void ArreterDanseBras(){
    danseEnCours = nullptr;
}

void LancerMouvementBras(uint8_t numero, float facteurVitesse){
    DemarrerDanseBras(numero);
    while (ActualiserBras(facteurVitesse)) { }
}

void MouvementBras1(float facteurVitesse){ LancerMouvementBras(DANSE_BRAS_LEVES, facteurVitesse); }
void MouvementBras2(float facteurVitesse){ LancerMouvementBras(DANSE_VAGUE, facteurVitesse); }
void MouvementBras3(float facteurVitesse){ LancerMouvementBras(DANSE_DJ, facteurVitesse); }
void DanseOiseau(float facteurVitesse){ LancerMouvementBras(DANSE_OISEAU, facteurVitesse); }
void Reverse67(float facteurVitesse){ LancerMouvementBras(DANSE_REVERSE_67, facteurVitesse); }
void Danse67(float facteurVitesse){ LancerMouvementBras(DANSE_67, facteurVitesse); }

uint8_t DemarrerDanseBrasAuHasard(){
    static uint8_t ordre[NB_MOUVEMENTS_BRAS];
    static uint8_t prochain = NB_MOUVEMENTS_BRAS;  // mélange au premier appel
    static uint8_t dernierJoue = 0;

    if (prochain >= NB_MOUVEMENTS_BRAS) {
        for (uint8_t i = 0; i < NB_MOUVEMENTS_BRAS; i++) {
            ordre[i] = i + 1;
        }
        for (uint8_t i = NB_MOUVEMENTS_BRAS - 1; i > 0; i--) {  // Fisher-Yates
            uint8_t j = random(i + 1);
            uint8_t temp = ordre[i];
            ordre[i] = ordre[j];
            ordre[j] = temp;
        }
        if (NB_MOUVEMENTS_BRAS > 1 && ordre[0] == dernierJoue) {  // pas deux fois de suite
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

// ============================================================================
//  6-7
// ============================================================================

static void Cibles67(bool gaucheEnHaut, uint8_t cibles[NB_SERVOS_BRAS]){
    CiblesPose(gaucheEnHaut ? POSES_67[0] : POSES_67[1], cibles);
}

void Pose67(bool gaucheEnHaut){
    ArreterDanseBras();  // sinon ActualiserBras() ramènerait les bras vers la danse
    uint8_t cibles[NB_SERVOS_BRAS];
    Cibles67(gaucheEnHaut, cibles);
    for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++) {
        BougerServo((ServoBras)i, cibles[i]);
    }
}

uint16_t Spam67(unsigned long dureeMs, float facteurVitesse){
    uint8_t cibles6[NB_SERVOS_BRAS], cibles7[NB_SERVOS_BRAS];
    Cibles67(true, cibles6);
    Cibles67(false, cibles7);

    ArreterDanseBras();
    uint16_t compteur = 0;
    unsigned long debut = millis();
    while (millis() - debut < dureeMs) {
        FaireSegment(cibles6, facteurVitesse, DELAI_67_MS);
        FaireSegment(cibles7, facteurVitesse, DELAI_67_MS);
        compteur++;
    }

    BrasAuRepos(facteurVitesse);
    Serial.print("6-7 faits : ");
    Serial.println(compteur);
    return compteur;
}
