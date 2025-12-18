#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DIPLOMES 10
#define MAX_TAILLE_DIPLOME 20
#define MAX_TAILLE_NOM 100

typedef struct {
    int jour;
    int mois;
    int annee;
} Date;

typedef struct {
    char nom_famille[MAX_TAILLE_NOM];
    char prenom[MAX_TAILLE_NOM];
    Date date_naissance;
    char** diplomes;
    int nb_diplomes;
    float note_eval1;
    float note_eval2;
} Apprenant;

typedef struct {
    Apprenant* apprenants;
    int taille;
    int capacite;
} ListeApprenants;

int calculer_age(Date date_naissance) {
    time_t maintenant = time(NULL);
    struct tm* tm_maintenant = localtime(&maintenant);
    int annee_actuelle = tm_maintenant->tm_year + 1900;
    int mois_actuel = tm_maintenant->tm_mon + 1;
    int jour_actuel = tm_maintenant->tm_mday;
    
    int age = annee_actuelle - date_naissance.annee;
    
    if (mois_actuel < date_naissance.mois || 
        (mois_actuel == date_naissance.mois && jour_actuel < date_naissance.jour)) {
        age--;
    }
    
    return age;
}

int date_valide(Date date) {
    if (date.annee < 1900 || date.annee > 2100) return 0;
    if (date.mois < 1 || date.mois > 12) return 0;
    if (date.jour < 1 || date.jour > 31) return 0;
    
    if ((date.mois == 4 || date.mois == 6 || date.mois == 9 || date.mois == 11) && date.jour > 30) {
        return 0;
    }
    if (date.mois == 2 && date.jour > 29) {
        return 0;
    }
    
    return 1;
}

int note_valide(float note) {
    return (note >= 0.0 && note <= 20.0);
}

void liberer_apprenant(Apprenant* apprenant) {
    if (apprenant->diplomes != NULL) {
        for (int i = 0; i < apprenant->nb_diplomes; i++) {
            free(apprenant->diplomes[i]);
        }
        free(apprenant->diplomes);
        apprenant->diplomes = NULL;
    }
}

ListeApprenants* initialiser_liste(int capacite_initiale) {
    ListeApprenants* liste = (ListeApprenants*)malloc(sizeof(ListeApprenants));
    if (liste == NULL) {
        printf("Erreur: Impossible d'allouer la memoire pour la liste.\n");
        return NULL;
    }
    
    liste->apprenants = (Apprenant*)malloc(capacite_initiale * sizeof(Apprenant));
    if (liste->apprenants == NULL) {
        printf("Erreur: Impossible d'allouer la memoire pour le tableau.\n");
        free(liste);
        return NULL;
    }
    
    liste->taille = 0;
    liste->capacite = capacite_initiale;
    
    return liste;
}

int agrandir_liste(ListeApprenants* liste) {
    if (liste->taille >= liste->capacite) {
        int nouvelle_capacite = liste->capacite * 2;
        Apprenant* nouveau_tableau = (Apprenant*)realloc(liste->apprenants, 
                                                         nouvelle_capacite * sizeof(Apprenant));
        if (nouveau_tableau == NULL) {
            printf("Erreur: Impossible d'agrandir le tableau.\n");
            return 0;
        }
        liste->apprenants = nouveau_tableau;
        liste->capacite = nouvelle_capacite;
    }
    return 1;
}

void liberer_liste(ListeApprenants* liste) {
    if (liste != NULL) {
        for (int i = 0; i < liste->taille; i++) {
            liberer_apprenant(&(liste->apprenants[i]));
        }
        free(liste->apprenants);
        free(liste);
    }
}

int creer_apprenant(ListeApprenants* liste) {
    if (!agrandir_liste(liste)) {
        return 0;
    }
    
    Apprenant* nouveau = &(liste->apprenants[liste->taille]);
    
    printf("\n=== Creation d'un nouveau dossier apprenant ===\n");
    
    printf("Nom de famille : ");
    scanf(" %[^\n]", nouveau->nom_famille);
    
    printf("Prenom : ");
    scanf(" %[^\n]", nouveau->prenom);
    
    do {
        printf("Date de naissance (jour mois annee) : ");
        scanf("%d %d %d", &nouveau->date_naissance.jour, 
                          &nouveau->date_naissance.mois, 
                          &nouveau->date_naissance.annee);
        if (!date_valide(nouveau->date_naissance)) {
            printf("Date invalide! Veuillez reessayer.\n");
        }
    } while (!date_valide(nouveau->date_naissance));
    
    printf("Nombre de diplomes : ");
    scanf("%d", &nouveau->nb_diplomes);
    
    if (nouveau->nb_diplomes < 0) nouveau->nb_diplomes = 0;
    if (nouveau->nb_diplomes > MAX_DIPLOMES) nouveau->nb_diplomes = MAX_DIPLOMES;
    
    if (nouveau->nb_diplomes > 0) {
        nouveau->diplomes = (char**)malloc(nouveau->nb_diplomes * sizeof(char*));
        if (nouveau->diplomes == NULL) {
            printf("Erreur: Impossible d'allouer la memoire pour les diplomes.\n");
            return 0;
        }
        
        for (int i = 0; i < nouveau->nb_diplomes; i++) {
            nouveau->diplomes[i] = (char*)malloc((MAX_TAILLE_DIPLOME + 1) * sizeof(char));
            if (nouveau->diplomes[i] == NULL) {
                printf("Erreur: Impossible d'allouer la memoire pour le diplome %d.\n", i + 1);
                for (int j = 0; j < i; j++) {
                    free(nouveau->diplomes[j]);
                }
                free(nouveau->diplomes);
                return 0;
            }
            printf("Diplome %d : ", i + 1);
            scanf(" %[^\n]", nouveau->diplomes[i]);
        }
    } else {
        nouveau->diplomes = NULL;
    }
    
    do {
        printf("Note Evaluation Numerique 1 (0.0 - 20.0) : ");
        scanf("%f", &nouveau->note_eval1);
        if (!note_valide(nouveau->note_eval1)) {
            printf("Note invalide! Veuillez entrer une note entre 0.0 et 20.0.\n");
        }
    } while (!note_valide(nouveau->note_eval1));
    
    do {
        printf("Note Evaluation Numerique 2 (0.0 - 20.0) : ");
        scanf("%f", &nouveau->note_eval2);
        if (!note_valide(nouveau->note_eval2)) {
            printf("Note invalide! Veuillez entrer une note entre 0.0 et 20.0.\n");
        }
    } while (!note_valide(nouveau->note_eval2));
    
    liste->taille++;
    printf("\nDossier apprenant cree avec succes!\n\n");
    
    return 1;
}

void afficher_apprenants(ListeApprenants* liste) {
    if (liste->taille == 0) {
        printf("\nAucun apprenant enregistre.\n\n");
        return;
    }
    
    printf("\n=== Liste des apprenants ===\n");
    printf("No  | Nom complet                          | Age | Note 1   | Note 2   \n");
    printf("----+--------------------------------------+-----+----------+----------\n");
    
    for (int i = 0; i < liste->taille; i++) {
        Apprenant* a = &(liste->apprenants[i]);
        int age = calculer_age(a->date_naissance);
        char nom_complet[MAX_TAILLE_NOM * 2 + 2];
        snprintf(nom_complet, sizeof(nom_complet), "%s %s", a->prenom, a->nom_famille);
        
        printf("%-3d | %-36s | %-3d | %8.2f | %8.2f\n", 
               i + 1, nom_complet, age, a->note_eval1, a->note_eval2);
    }
    
    printf("\n");
}

void afficher_statistiques(ListeApprenants* liste) {
    if (liste->taille == 0) {
        printf("\nAucun apprenant enregistre. Impossible de calculer les statistiques.\n\n");
        return;
    }
    
    float somme_note1 = 0.0, somme_note2 = 0.0;
    float moyenne_note1, moyenne_note2, moyenne_generale;
    int nb_apprenants_20_ans = 0;
    
    for (int i = 0; i < liste->taille; i++) {
        Apprenant* a = &(liste->apprenants[i]);
        somme_note1 += a->note_eval1;
        somme_note2 += a->note_eval2;
        
        int age = calculer_age(a->date_naissance);
        if (age > 20) {
            nb_apprenants_20_ans++;
        }
    }
    
    moyenne_note1 = somme_note1 / liste->taille;
    moyenne_note2 = somme_note2 / liste->taille;
    moyenne_generale = (somme_note1 + somme_note2) / (2 * liste->taille);
    
    printf("\n=== Statistiques ===\n");
    printf("Nombre total d'apprenants : %d\n", liste->taille);
    printf("Moyenne de la Note Evaluation 1 : %.2f / 20.0\n", moyenne_note1);
    printf("Moyenne de la Note Evaluation 2 : %.2f / 20.0\n", moyenne_note2);
    printf("Moyenne generale des apprenants : %.2f / 20.0\n", moyenne_generale);
    printf("Nombre d'apprenants ages de plus de 20 ans : %d\n", nb_apprenants_20_ans);
    printf("\n");
}

void rechercher_apprenant(ListeApprenants* liste) {
    if (liste->taille == 0) {
        printf("\nAucun apprenant enregistre.\n\n");
        return;
    }
    
    char nom_recherche[MAX_TAILLE_NOM];
    printf("\n=== Recherche d'un apprenant ===\n");
    printf("Entrez le nom ou prenom a rechercher : ");
    scanf(" %[^\n]", nom_recherche);
    
    int trouve = 0;
    for (int i = 0; i < liste->taille; i++) {
        Apprenant* a = &(liste->apprenants[i]);
        
        if (strstr(a->nom_famille, nom_recherche) != NULL || 
            strstr(a->prenom, nom_recherche) != NULL) {
            
            if (!trouve) {
                printf("\nResultats de la recherche :\n");
                trouve = 1;
            }
            
            printf("\n--- Apprenant trouve (No %d) ---\n", i + 1);
            printf("Nom de famille : %s\n", a->nom_famille);
            printf("Prenom : %s\n", a->prenom);
            printf("Date de naissance : %02d/%02d/%04d\n", 
                   a->date_naissance.jour, a->date_naissance.mois, a->date_naissance.annee);
            printf("Age : %d ans\n", calculer_age(a->date_naissance));
            printf("Nombre de diplomes : %d\n", a->nb_diplomes);
            
            if (a->nb_diplomes > 0) {
                printf("Diplomes :\n");
                for (int j = 0; j < a->nb_diplomes; j++) {
                    printf("  - %s\n", a->diplomes[j]);
                }
            }
            
            printf("Note Evaluation 1 : %.2f / 20.0\n", a->note_eval1);
            printf("Note Evaluation 2 : %.2f / 20.0\n", a->note_eval2);
            printf("Moyenne : %.2f / 20.0\n", (a->note_eval1 + a->note_eval2) / 2.0);
        }
    }
    
    if (!trouve) {
        printf("\nAucun apprenant trouve avec le nom \"%s\".\n", nom_recherche);
    }
    
    printf("\n");
}

void supprimer_apprenant(ListeApprenants* liste) {
    if (liste->taille == 0) {
        printf("\nAucun apprenant enregistre.\n\n");
        return;
    }
    
    int numero;
    printf("\n=== Suppression d'un dossier ===\n");
    printf("Saisissez le numero du dossier a supprimer (1-%d) : ", liste->taille);
    scanf("%d", &numero);
    
    if (numero < 1 || numero > liste->taille) {
        printf("Erreur : Numero invalide! Veuillez entrer un numero entre 1 et %d.\n\n", liste->taille);
        return;
    }
    
    int index = numero - 1;
    
    liberer_apprenant(&(liste->apprenants[index]));
    
    for (int i = index; i < liste->taille - 1; i++) {
        liste->apprenants[i] = liste->apprenants[i + 1];
    }
    
    liste->taille--;
    printf("Dossier No %d supprime avec succes!\n\n", numero);
}

void sauvegarder_fichier(ListeApprenants* liste) {
    if (liste->taille == 0) {
        printf("\nAucun apprenant a sauvegarder.\n\n");
        return;
    }
    
    char nom_fichier[256];
    printf("\n=== Sauvegarde ===\n");
    printf("Entrez le nom du fichier de sauvegarde : ");
    scanf(" %[^\n]", nom_fichier);
    
    FILE* fichier = fopen(nom_fichier, "w");
    if (fichier == NULL) {
        printf("Erreur : Impossible de creer le fichier \"%s\".\n\n", nom_fichier);
        return;
    }
    
    fprintf(fichier, "%d\n", liste->taille);
    
    for (int i = 0; i < liste->taille; i++) {
        Apprenant* a = &(liste->apprenants[i]);
        
        fprintf(fichier, "%s\n", a->nom_famille);
        fprintf(fichier, "%s\n", a->prenom);
        fprintf(fichier, "%d %d %d\n", a->date_naissance.jour, 
                                      a->date_naissance.mois, 
                                      a->date_naissance.annee);
        fprintf(fichier, "%d\n", a->nb_diplomes);
        
        for (int j = 0; j < a->nb_diplomes; j++) {
            fprintf(fichier, "%s\n", a->diplomes[j]);
        }
        
        fprintf(fichier, "%.2f\n", a->note_eval1);
        fprintf(fichier, "%.2f\n", a->note_eval2);
    }
    
    fclose(fichier);
    printf("%d apprenant(s) sauvegarde(s) dans \"%s\".\n\n", liste->taille, nom_fichier);
}

void charger_fichier(ListeApprenants* liste) {
    char nom_fichier[256];
    printf("\n=== Chargement ===\n");
    printf("Entrez le nom du fichier a charger : ");
    scanf(" %[^\n]", nom_fichier);
    
    FILE* fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : Impossible d'ouvrir le fichier \"%s\".\n\n", nom_fichier);
        return;
    }
    
    int nb_apprenants;
    if (fscanf(fichier, "%d\n", &nb_apprenants) != 1) {
        printf("Erreur : Format de fichier invalide.\n");
        fclose(fichier);
        return;
    }
    
    int compteur = 0;
    for (int i = 0; i < nb_apprenants; i++) {
        if (!agrandir_liste(liste)) {
            printf("Erreur : Impossible d'agrandir la liste lors du chargement.\n");
            break;
        }
        
        Apprenant* nouveau = &(liste->apprenants[liste->taille]);
        
        if (fgets(nouveau->nom_famille, MAX_TAILLE_NOM, fichier) == NULL) break;
        nouveau->nom_famille[strcspn(nouveau->nom_famille, "\n")] = 0;
        
        if (fgets(nouveau->prenom, MAX_TAILLE_NOM, fichier) == NULL) break;
        nouveau->prenom[strcspn(nouveau->prenom, "\n")] = 0;
        
        if (fscanf(fichier, "%d %d %d\n", &nouveau->date_naissance.jour,
                                          &nouveau->date_naissance.mois,
                                          &nouveau->date_naissance.annee) != 3) break;
        
        if (fscanf(fichier, "%d\n", &nouveau->nb_diplomes) != 1) break;
        
        if (nouveau->nb_diplomes > 0) {
            nouveau->diplomes = (char**)malloc(nouveau->nb_diplomes * sizeof(char*));
            if (nouveau->diplomes == NULL) {
                printf("Erreur : Impossible d'allouer la memoire pour les diplomes.\n");
                break;
            }
            
            for (int j = 0; j < nouveau->nb_diplomes; j++) {
                nouveau->diplomes[j] = (char*)malloc((MAX_TAILLE_DIPLOME + 1) * sizeof(char));
                if (nouveau->diplomes[j] == NULL) {
                    printf("Erreur : Impossible d'allouer la memoire pour le diplome.\n");
                    break;
                }
                if (fgets(nouveau->diplomes[j], MAX_TAILLE_DIPLOME + 1, fichier) == NULL) break;
                nouveau->diplomes[j][strcspn(nouveau->diplomes[j], "\n")] = 0;
            }
        } else {
            nouveau->diplomes = NULL;
        }
        
        if (fscanf(fichier, "%f\n", &nouveau->note_eval1) != 1) break;
        if (fscanf(fichier, "%f\n", &nouveau->note_eval2) != 1) break;
        
        liste->taille++;
        compteur++;
    }
    
    fclose(fichier);
    printf("%d apprenant(s) charge(s) depuis \"%s\".\n\n", compteur, nom_fichier);
}

void afficher_menu() {
    printf("\n===========================================\n");
    printf("  APPLICATION DE GESTION D'APPRENANTS\n");
    printf("===========================================\n");
    printf("  1. Creer un nouveau dossier apprenant\n");
    printf("  2. Afficher tous les apprenants\n");
    printf("  3. Afficher les statistiques\n");
    printf("  4. Rechercher un apprenant\n");
    printf("  5. Supprimer un apprenant\n");
    printf("  6. Sauvegarder dans un fichier\n");
    printf("  7. Charger depuis un fichier\n");
    printf("  0. Quitter\n");
    printf("===========================================\n");
    printf("Votre choix : ");
}

int main() {
    ListeApprenants* liste = initialiser_liste(10);
    
    if (liste == NULL) {
        printf("Erreur fatale : Impossible d'initialiser l'application.\n");
        return 1;
    }
    
    int choix;
    
    printf("Bienvenue dans l'application de gestion d'apprenants!\n");
    
    do {
        afficher_menu();
        scanf("%d", &choix);
        
        switch (choix) {
            case 1:
                creer_apprenant(liste);
                break;
            case 2:
                afficher_apprenants(liste);
                break;
            case 3:
                afficher_statistiques(liste);
                break;
            case 4:
                rechercher_apprenant(liste);
                break;
            case 5:
                supprimer_apprenant(liste);
                break;
            case 6:
                sauvegarder_fichier(liste);
                break;
            case 7:
                charger_fichier(liste);
                break;
            case 0:
                printf("\nAu revoir!\n");
                break;
            default:
                printf("\nChoix invalide! Veuillez reessayer.\n\n");
                break;
        }
    } while (choix != 0);
    
    liberer_liste(liste);
    
    return 0;
}

