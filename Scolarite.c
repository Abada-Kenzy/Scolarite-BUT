#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma warning (disable : 4996)

enum {
    MAX_ETUDIANT = 100,
    MAX_NOTES = 200,
    MAX_ACTION = 30,
    MAX_NOM_PRENOM = 31,
    NB_SEMESTRES = 6,
    NB_UE = 6,
    SEMESTRE_1 = 1,
    SEMESTRE_2 = 2,
    SEMESTRE_3 = 3,
    SEMESTRE_4 = 4,
    SEMESTRE_5 = 5,
    SEMESTRE_6 = 6,
    MOYENNE = 10,
    NOTE_MAX = 20,
    MIN_AJ = 8,
    RCUE_ADM = 4
}; 

typedef enum {
    NOTE_VIDE = -1,
    NOTE_AJB,
    NOTE_AJ,
    NOTE_ADM,
    NOTE_ADC
}Note;

typedef enum {
    EN_COURS = 0,
    DEMISSION,
    DEFAILLANCE,
    AJOURNE,
    DIPLOME
} Statut;

typedef struct {
    int id; // Identifiant unique de l'etudiant
    char nom[MAX_NOM_PRENOM]; // Nom de l'etudiant
    char prenom[MAX_NOM_PRENOM]; // Prenom de l'etudiant
    int  semestre; // Semestre actuel(1-6)
    Statut  statut; // EN_COURS, DEMISSION, DEFAILLANCE, AJOURNE, DIPLOME
    float notes[NB_SEMESTRES][NB_UE]; // note non saisie
}Etudiant;

//_________________________________________Prototypes des Fonctions_____________________________________________________________

int        est_inscrit(char* nom, char* prenom, Etudiant etudiants[], int* nb_etudiants);
void       inscription_etudiant(char* nom, char* prenom, Etudiant etudiants[], int* nb_etudiants); // Fonction pour inscrire l'etudiant
float      tronquer(float n);
void       afficher_ue(float note);
void       afficher_cursus(int id, Etudiant* etudiants, int nb_etudiants);
void       saisir_note(int id, int ue, float note, Etudiant* etudiants, int nb_etudiants);
void       saisir_demission(int id, Etudiant* etudiants, int nb_etudiants);
void       saisir_defaillance(int id, Etudiant* etudiants, int nb_etudiants);
int        verif_note(Etudiant* etudiants, int semestre, int nb_etudiants);
void       saisir_jury_impair(int semestre, Etudiant* etudiants, int nb_etudiants);
void       afficher_etudiants(Etudiant* etudiants, int nb_etudiants);
void       saisir_jury_pair(int semestre, Etudiant* etudiants, int nb_etudiants);
void       afficher_moyenne(int semestre_pair, Etudiant etudiants[], int a);

// ______________________________Fonction principale du programme________________________________________________________

/*
 * Rôle : Boucle principale de lecture des commandes (INSCRIRE, CURSUS, NOTE, DEMISSION, DEFAILLANCE, ETUDIANTS, JURY, EXIT).
 * Retour : int (code de fin de programme standard).
 * Effets : lit l'entrée standard, appelle les fonctions métiers correspondantes, s'arrête lorsque l'utilisateur saisit "EXIT".
 */
int main() {
    char action[MAX_ACTION];
    Etudiant etudiants[MAX_ETUDIANT];
    int nb_etudiants = 0;
    do {
        if (scanf("%s", action) != 1) break;
        // Commande qui permet d'entrer dans la fonction inscription_etudiant
        if (strcmp("INSCRIRE", action) == 0) {
            char nom[MAX_NOM_PRENOM];
            char prenom[MAX_NOM_PRENOM];
            if (scanf("%s %s", nom, prenom) != 2)
                break;
            inscription_etudiant(nom, prenom, etudiants, &nb_etudiants);
        }
        // Commande qui permet d'entrer dans la fonction afficher_cursus
        else if (strcmp("CURSUS", action) == 0) {
            int id;

            if (scanf("%d", &id) != 1)
                break;
            afficher_cursus(id, etudiants, nb_etudiants);
        }
        // Commande qui permet d'entrer dans la fonction saisir_note
        else if (strcmp("NOTE", action) == 0) {
            int id, ue;
            float note;
            if (scanf("%d %d %f", &id, &ue, &note) != 3)
                break;
            saisir_note(id, ue, note, etudiants, nb_etudiants);
        }
        // Commande qui permet d'entrer dans la fonction saisir_demission
        else if (strcmp("DEMISSION", action) == 0) {
            int id;
            if (scanf("%d", &id) != 1)
                break;
            saisir_demission(id, etudiants, nb_etudiants);
        }
        // Commande qui permet d'entrer dans la fonction saisir_defaillance
        else if (strcmp("DEFAILLANCE", action) == 0) {
            int id;
            if (scanf("%d", &id) != 1)
                break;
            saisir_defaillance(id, etudiants, nb_etudiants);
        }
        // Commande qui permet d'entrer dans la fonction afficher_etudiants
        else if (strcmp("ETUDIANTS", action) == 0) {
            afficher_etudiants(etudiants, nb_etudiants);
        }
        // Commande qui permet d'entrer dans la fonction saisir_jury_pair ou impair
        else if (strcmp("JURY", action) == 0) {
            int semestre;
            if (scanf("%d", &semestre) != 1)
                break;
            if (semestre % 2 != 0)
                saisir_jury_impair(semestre, etudiants, nb_etudiants);
            else
                saisir_jury_pair(semestre, etudiants, nb_etudiants);
        }
        // SORTIE DU PROGRAMME
    } while (strcmp(action, "EXIT") != 0);
}

//_____________________________________Declaration Des Fonctions______________________________________________________________

/*
 * est_inscrit
 * Rôle : Vérifie si un étudiant (nom/prénom) est déjà présent dans le tableau.
 * Retour : int (1 si trouvé, 0 sinon).
 * Paramètres :
 *   - nom (char*) : nom recherché.
 *   - prenom (char*) : prénom recherché.
 *   - etudiants (Etudiant[]) : tableau des étudiants.
 *   - nb_etudiants (int*) : nombre courant d'étudiants (valeur lue, non modifiée).
 */
int est_inscrit(char* nom, char* prenom, Etudiant etudiants[], int* nb_etudiants) {
    for (int i = 0; i < nb_etudiants; i++) {
        if (strcmp(etudiants[i].nom, nom) == 0 && strcmp(etudiants[i].prenom, prenom) == 0) {
            return 1;
        }
    }
    return 0;
}

/*
 * inscription_etudiant
 * Rôle : Ajoute un nouvel étudiant si non présent (ID auto, S1, statut EN_COURS, notes à -1.0).
 * Retour : void.
 * Paramètres :
 *   - nom (char*) : nom à enregistrer.
 *   - prenom (char*) : prénom à enregistrer.
 *   - etudiants (Etudiant[]) : tableau des étudiants à compléter.
 *   - nb_etudiants (int*) : compteur d'étudiants, sera incrémenté si inscription réussie.
 * Effets :
 *   - Affiche "Nom incorrect" si doublon.
 *   - Affiche "Inscription enregistree (ID)" si succès.
 */
void inscription_etudiant(char* nom, char* prenom, Etudiant etudiants[], int* nb_etudiants) {
    
    if (est_inscrit(nom, prenom, etudiants, *nb_etudiants)) {
        printf("Nom incorrect\n"); // Verifie si l'etudiant est deja inscrit
        return;
    }
    Etudiant e;
    e.id = *nb_etudiants + 1;
    strcpy(e.nom, nom); 
    strcpy(e.prenom, prenom); 
    e.semestre = 1;  
    e.statut = EN_COURS; 

    for (int s = 0; s < NB_SEMESTRES; s++) {
        for (int u = 0; u < NB_UE; u++) {
            e.notes[s][u] = -1.0f;  
        }
    }
    etudiants[*nb_etudiants] = e; 
    (*nb_etudiants)++;
    printf("Inscription enregistree (%d)\n", e.id);
}

/*
 * tronquer
 * Rôle : Tronque un flottant à une décimale (sans arrondi), ex : 12.34 -> 12.3.
 * Retour : float (valeur tronquée ; valeurs négatives renvoyées telles quelles).
 * Paramètres :
 * - n (float) : valeur à tronquer.
 */
float tronquer(float n) {
    if (n < 0.0f)
        return n;              
    int t = (int)(n * MOYENNE);           
    return (float)t / MOYENNE; 
}

/*
 * afficher_ue
 * Rôle : Affiche une note d'UE au format "x.y (ADM|AJ)" ou "* (*)" si non renseignée.
 * Retour : void.
 * Paramètres :
 *   - note (float) : note brute (négative si absente).
 * Effets :
 *   - Écrit sur la sortie standard.
 */
void afficher_ue(float note) {
    if (note < 0.0f) {
        printf("* (*)");  
        return;
    }
    float nt = tronquer(note);   
    if (nt >= MOYENNE) {
        printf("%.1f (ADM)", nt);
    }
    else if (nt < MOYENNE) {
        printf("%.1f (AJ)", nt);
    }
}

/*
 * afficher_cursus
 * Rôle : Affiche l'identité puis, pour chaque semestre atteint, les 6 UE avec codes (ADM/AJ/ADC/ADS) + statut de ligne si requis.
 *        Affiche aussi les bilans d'année (B1/B2/B3) via afficher_moyenne quand applicable.
 * Retour : void.
 * Paramètres :
 *   - id (int) : identifiant de l'étudiant à afficher.
 *   - etudiants (Etudiant*) : tableau des étudiants.
 *   - nb_etudiants (int) : nombre courant d'étudiants.
 * Effets :
 *   - "Identifiant incorrect" si id invalide.
 *   - Écrit l'intégralité du cursus et éventuels bilans.
 */
void afficher_cursus(int id, Etudiant* etudiants, int nb_etudiants) {

    if (id < 1 || id > nb_etudiants) {
        printf("Identifiant incorrect\n");      
        return;
    }
    int a = id - 1;
    Etudiant etudiant = etudiants[a];
    printf("%d %s %s\n", etudiant.id, etudiant.nom, etudiant.prenom); 
    for (int i = 1; i <= etudiant.semestre; ++i) {      
        printf("S%d - ", i);
        int passe = 0;
        if (i <= SEMESTRE_2)
            passe = (etudiant.semestre >= SEMESTRE_3 || (etudiant.semestre == SEMESTRE_2 && etudiant.statut == AJOURNE));
        else if (i <= SEMESTRE_4)
            passe = (etudiant.semestre >= SEMESTRE_5 || (etudiant.semestre == SEMESTRE_4 && etudiant.statut == AJOURNE));
        else if (i <= SEMESTRE_6)
            passe = (etudiant.semestre == DIPLOME || etudiant.semestre == DIPLOME && etudiant.statut == AJOURNE);
        for (int j = 0; j < NB_UE; ++j) {
            float n = etudiant.notes[i - 1][j];
            if (n < 0.0f) {
                printf("* (*)");
            }
            else {
                float nt = tronquer(n);
                int autre = i;
                if (i % 2 == 1) {
                    autre = i + 1;
                }
                else {
                    autre = i - 1;
                }
                float n_autre = -1.0f;
                if (autre >= 1 && autre <= NB_SEMESTRES) {
                    n_autre = etudiant.notes[autre - 1][j];
                }
                float m = -1.0f;
                if (n_autre >= 0.0f) {
                    m = (n + n_autre) / 2.0f;
                }
                if (nt >= MOYENNE) {
                    printf("%.1f (ADM)", nt);
                }
                else {
                    if (passe && m >= MOYENNE) {
                        printf("%.1f (ADC)", nt);
                    }
                    else {
                        int afficher_ads = 0;
                        if (i <= SEMESTRE_2) {
                            afficher_ads = (etudiant.semestre >= SEMESTRE_5) || (etudiant.semestre == SEMESTRE_4 && etudiant.statut == AJOURNE);
                        }
                        else if (i <= SEMESTRE_4) {
                            afficher_ads = (etudiant.statut == DIPLOME) || (etudiant.semestre == SEMESTRE_6 && etudiant.statut == AJOURNE);
                        }
                        if (afficher_ads)
                            printf("%.1f (ADS)", nt);
                        else
                            printf("%.1f (AJ)", nt);
                    }
                }
            }
            if (j < NB_UE)
                printf(" - ");
        }
        if (i == etudiant.semestre && (etudiant.statut == EN_COURS || etudiant.statut == DEMISSION || etudiant.statut == DEFAILLANCE)) {
            switch (etudiant.statut) {
            case EN_COURS:
                printf("en cours");
                break;
            case DEMISSION:
                printf("demission");
                break;
            case DEFAILLANCE:
                printf("defaillance");
                break;
            default:
                break;
            }
        }
        printf("\n");
        int cmp = 1;
        int cmp1 = 1;
        if (i >= 2) {
            for (int j = 0; j < NB_UE; ++j) {
                if (etudiants[a].notes[i - 1][j] < 0.0f) {
                    cmp = 0;
                }
                if (etudiants[a].notes[i - 2][j] < 0.0f) {
                    cmp1 = 0;
                }
            }
        }

        if ((i % 2) == 0 && i >= 2 && cmp && cmp1 && (etudiants[a].semestre > i || etudiants[a].statut != EN_COURS)) {
            afficher_moyenne(i, etudiants, a);
        }

    }

}

/*
 * saisir_note
 * Rôle : Enregistre une note pour une UE donnée dans le semestre en cours d'un étudiant.
 * Retour : void.
 * Paramètres :
 *   - id (int) : identifiant de l'étudiant.
 *   - ue (int) : index d'UE à noter (1..6).
 *   - note (float) : valeur à enregistrer (0.0..20.0).
 *   - etudiants (Etudiant*) : tableau des étudiants.
 *   - nb_etudiants (int) : nombre d'étudiants.
 * Effets :
 *   - Messages d'erreur : "Identifiant incorrect", "Etudiant hors formation", "UE incorrecte", "Note incorrecte".
 *   - Message de succès : "Note enregistree".
 */
void saisir_note(int id, int ue, float note, Etudiant* etudiants, int nb_etudiants) {
    
    if (id < 1 || id > nb_etudiants) {
        printf("Identifiant incorrect\n"); 
        return;
    }
    int index = id - 1;
    if (etudiants[index].statut != EN_COURS) {   
        printf("Etudiant hors formation\n");    
        return;
    }
    if (ue < 1 || ue > NB_UE) {                 
        printf("UE incorrecte\n");
        return;
    }
    if (note < 0.0f || note > NOTE_MAX) {
        printf("Note incorrecte\n");
        return;
    }
    etudiants[index].notes[etudiants[index].semestre - 1][ue - 1] = note; 
    printf("Note enregistree\n"); 
}

/*
 * saisir_demission
 * Rôle : Marque un étudiant "EN_COURS" comme "DEMISSION".
 * Retour : void.
 * Paramètres :
 *   - id (int) : identifiant de l'étudiant.
 *   - etudiants (Etudiant*) : tableau des étudiants.
 *   - nb_etudiants (int) : nombre d'étudiants.
 */
void saisir_demission(int id, Etudiant* etudiants, int nb_etudiants) {

    if (id < 1 || id > nb_etudiants) {
        printf("Identifiant incorrect\n");
        return;
    }
    int index = id - 1;
    if (etudiants[index].statut != EN_COURS) {
        printf("Etudiant hors formation\n");
        return;
    }
    else
        etudiants[index].statut = DEMISSION;
    printf("Demission enregistree\n");
}

/*
 * saisir_defaillance
 * Rôle : Marque un étudiant "EN_COURS" comme "DEFAILLANCE".
 * Retour : void.
 * Paramètres :
 *   - id (int) : identifiant de l'étudiant.
 *   - etudiants (Etudiant*) : tableau des étudiants.
 *   - nb_etudiants (int) : nombre d'étudiants.
 * Effets :
 *   - Messages : "Identifiant incorrect" / "Etudiant hors formation" / "Defaillance enregistree".
 */
void saisir_defaillance(int id, Etudiant* etudiants, int nb_etudiants) {

    if (id < 1 || id > nb_etudiants) {
        printf("Identifiant incorrect\n");
        return;
    }
    int index = id - 1;
    if (etudiants[index].statut != EN_COURS) {
        printf("Etudiant hors formation\n");
        return;
    }
    else
        etudiants[index].statut = DEFAILLANCE;
    printf("Defaillance enregistree\n");

}

/*
 * afficher_etudiants
 * Rôle : Affiche la liste synthétique de tous les étudiants.
 * Retour : void.
 * Paramètres :
 *   - etudiants (Etudiant*) : tableau des étudiants.
 *   - nb_etudiants (int) : nombre courant d'étudiants.
 * Effets :
 *   - Écrit pour chaque étudiant : "ID - NOM PRENOM - Sx - statut"
 */
void afficher_etudiants(Etudiant* etudiants, int nb_etudiants) {
    for (int i = 0; i < nb_etudiants; ++i) {
        Etudiant e = etudiants[i];
        printf("%d - %s %s - S%d - ", e.id, e.nom, e.prenom, e.semestre);
        switch (e.statut) {
        case EN_COURS: printf("en cours");
            break;
        case DEMISSION: printf("demission");
            break;
        case DEFAILLANCE: printf("defaillance");
            break;
        case AJOURNE: printf("ajourne");
            break;
        case DIPLOME: printf("diplome");
            break;
        }
        printf("\n");
    }
}

/*
 * verif_note
 * Rôle : Contrôle qu'aucune note n'est manquante pour tous les étudiants "EN_COURS" du semestre donné.
 * Retour : int (1 si tout est complet, 0 sinon avec message).
 * Paramètres :
 *   - etudiants (Etudiant*) : tableau des étudiants.
 *   - semestre (int) : semestre à vérifier (1..6).
 *   - nb_etudiants (int) : nombre d'étudiants.
 * Effets :
 *   - Messages : "Semestre incorrect" si hors bornes, "Des notes sont manquantes" si au moins une note est absente.
 */
int verif_note(Etudiant* etudiants, int semestre, int nb_etudiants) {
    if (semestre < 1 || semestre > NB_SEMESTRES) {
        printf("Semestre incorrect\n");
        return 0;
    }
    for (int i = 0; i < nb_etudiants; ++i) {
        if (etudiants[i].statut == EN_COURS && etudiants[i].semestre == semestre) {
            for (int j = 0; j < NB_UE; ++j) {
                if (etudiants[i].notes[semestre - 1][j] < 0.0f) {
                    printf("Des notes sont manquantes\n");
                    return 0;
                }
            }
        }
    }
    return 1;
}

/*
 * saisir_jury_impair
 * Rôle : Jury de fin de semestre impair (S1/S3/S5) : si toutes les notes du semestre sont présentes, passage au semestre suivant.
 * Retour : void.
 * Paramètres :
 *   - semestre (int) : numéro impair (1,3,5).
 *   - etudiants (Etudiant*) : tableau des étudiants.
 *   - nb_etudiants (int) : nombre d'étudiants.
 * Effets :
 *   - Messages : "Semestre incorrect" / "Des notes sont manquantes" / "Semestre termine pour X etudiant(s)".
 */
void saisir_jury_impair(int semestre, Etudiant* etudiants, int nb_etudiants) {
    if (semestre < 1 || semestre > NB_SEMESTRES || (semestre % 2 == 0)) {
        printf("Semestre incorrect\n");
        return;
    }

    if (!verif_note(etudiants, semestre, nb_etudiants)) {
        return;
    }
    int admis = 0;
    for (int i = 0; i < nb_etudiants; ++i) {
        if (etudiants[i].statut == EN_COURS && etudiants[i].semestre == semestre) {
            if (etudiants[i].semestre < NB_SEMESTRES)
                etudiants[i].semestre++;
            admis++;
        }
    }
    printf("Semestre termine pour %d etudiant(s)\n", admis);
}

/*
 * saisir_jury_pair
 * Rôle : Jury de fin de semestre pair (S2/S4/S6) : applique les règles de RCUE (≥4 UE moyennées ≥10 et aucune <8) ; met AJOURNE/DIPLOME/passe.
 * Retour : void.
 * Paramètres :
 *   - semestre (int) : numéro pair (2,4,6).
 *   - etudiants (Etudiant*) : tableau des étudiants.
 *   - nb_etudiants (int) : nombre d'étudiants.
 * Effets :
 *   - Messages : "Semestre incorrect" / "Des notes sont manquantes" / "Semestre termine pour X etudiant(s)".
 *   - Modifie les statuts (AJOURNE/DIPLOME) ou incrémente le semestre si passage.
 */
void saisir_jury_pair(int semestre, Etudiant* etudiants, int nb_etudiants) {

    if (semestre < SEMESTRE_1 || semestre > NB_SEMESTRES || (semestre % 2 != 0)) {
        printf("Semestre incorrect\n");
        return;
    }
    if (!verif_note(etudiants, semestre, nb_etudiants))
        return;
    if (!verif_note(etudiants, semestre - 1, nb_etudiants))
        return;
    int admis = 0;
    for (int i = 0; i < nb_etudiants; ++i) {
        if (etudiants[i].statut == EN_COURS && etudiants[i].semestre == semestre) {
            int nb_rcue_adm = 0;
            int rcue_ajb = 0;
            for (int u = 0; u < NB_UE; ++u) {
                float moyenne = ((etudiants[i].notes[semestre - 2][u]) + (etudiants[i].notes[semestre - 1][u])) / 2.0f;
                float note1 = etudiants[i].notes[semestre - 2][u];
                float note2 = etudiants[i].notes[semestre - 1][u];
                if (moyenne >= MOYENNE) {
                    nb_rcue_adm++;
                }
                else if (moyenne < MIN_AJ)
                    rcue_ajb = 1;
            }
            int passe = (nb_rcue_adm >= RCUE_ADM && !rcue_ajb);

            if (!passe) {
                etudiants[i].statut = AJOURNE;
            }
            else if (passe && semestre == NB_SEMESTRES) {
                etudiants[i].statut = DIPLOME;
            }
            else if (passe) {
                if (semestre == NB_UE - 2) {
                    int okB1 = 1;
                    for (int u = 0; u < NB_UE; ++u) {
                        float n1 = etudiants[i].notes[0][u];
                        float n2 = etudiants[i].notes[1][u];
                        if (n1 < 0.0f || n2 < 0.0f) {
                            okB1 = 0;
                            break;
                        }
                        if (!(n1 >= MOYENNE || n2 >= MOYENNE || ((n1 + n2) / 2.0f) >= MOYENNE)) {
                            okB1 = 0;
                            break;
                        }
                    }
                    if (!okB1) {
                        etudiants[i].statut = AJOURNE;
                    }
                    else {
                        etudiants[i].semestre++;
                    }
                }
                else if (semestre == NB_SEMESTRES) {
                    etudiants[i].statut = DIPLOME;
                }
                else {
                    etudiants[i].semestre++;
                }
            }
            admis++;
        }
    }
    printf("Semestre termine pour %d etudiant(s)\n", admis);
}

/*
 * afficher_moyenne
 * Rôle : Affiche le bilan annuel Bk (k = semestre_pair/2) en moyennant S(semestre_pair-1) et S(semestre_pair).
 *        Pour chaque UE : affiche "x.y (ADM|AJ|AJB)" selon la moyenne. Ajoute statut final si la ligne correspond à la fin du parcours.
 * Retour : void.
 * Paramètres :
 *   - semestre_pair (int) : semestre pair de l'année (2,4,6) servant à identifier les deux semestres d'une même année.
 *   - etudiants (Etudiant[]) : tableau des étudiants.
 *   - a (int) : index de l'étudiant dans le tableau.
 */
void afficher_moyenne(int semestre_pair, Etudiant etudiants[], int a) {
    int impair = semestre_pair - 2;
    int pair = semestre_pair - 1;
    int annee = semestre_pair / 2;

    printf("B%d - ", annee);

    for (int i = 0; i < NB_UE; ++i) {
        float note1 = etudiants[a].notes[impair][i];
        float note2 = etudiants[a].notes[pair][i];
        if (note1 < 0.0f || note2 < 0.0f) {
            printf("* (*)");
        }
        else {
            float moyenne = (note1 + note2) / 2.0f;
            float moyenne_t = tronquer(moyenne);

            if (moyenne >= MOYENNE) {
                printf("%.1f (ADM)", moyenne_t);
            }
            else if (moyenne < MIN_AJ) {
                printf("%.1f (AJB)", moyenne_t);
            }
            else {
                printf("%.1f (AJ)", moyenne_t);
            }
        }
        if (i < NB_UE - 1)
            printf(" - ");
    }
    printf(" - ");

    if (etudiants[a].semestre == semestre_pair && (etudiants[a].statut == AJOURNE || etudiants[a].statut == DIPLOME)) {

        switch (etudiants[a].statut) {
        case AJOURNE:
            printf("ajourne");
            break;
        case DIPLOME:
            printf("diplome");
            break;

        default:
            break;
        }
    }
    printf("\n");
}
