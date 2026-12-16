# enseash – Micro shell ENSEA
 
TP de synthèse – 2A Majeure Informatique (BIBENS Mathis et GRAVE Yanis)

<img width="420" height="172" alt="Capture d&#39;écran 2026-12-16 172706" src="https://github.com/user-attachments/assets/ba73765a-6b12-46e9-a6a7-225cdc93b802" />

## Compilation et exécution
 
```bash
gcc -Wall -Wextra -Iinclude src/*.c -o enseash
./enseash
```
 
## Organisation du code
 
```
enseash/
├── include/
│   ├── display.h
│   ├── reader.h
│   ├── parser.h
│   └── executor.h
└── src/
    ├── main.c        # boucle principale : lecture, découpage, exécution
    ├── reader.c      # lecture de la ligne, reconnaissance de "exit"
    ├── parser.c      # découpage en mots et en redirections
    ├── executor.c    # fork, exec, redirections, pipe, mesure du temps
    └── display.c     # affichage de l'accueil, du prompt et du départ
```
 
Chaque module a un rôle unique. Les constantes sont définies par des **#define** dans le header du module qui les utilise.
 
---
 
## Question 1 – Message d'accueil et prompt
 
**Objectif** : afficher un message d'accueil, puis le prompt **enseash % **.
 
**Réalisation** : **display_welcome()** et **display_prompt()** écrivent leur message sur la sortie standard avec **write**. La longueur est calculée avec **strnlen**.
 
---
 
## Question 2 – Boucle REPL
 
**Objectif** : lire une commande, l'exécuter, puis revenir au prompt.
 
**Réalisation** :
- **read_command()** lit la ligne avec **read** et remplace le **\\n** final par **'\0'**.
- Un processus fils est créé avec **fork**. Il remplace son code par la commande avec **execvp**. Le père attend la fin du fils avec **wait**.
- Si la commande n'existe pas, le fils se termine avec **exit** pour ne pas continuer la boucle du shell.
- Le buffer de la commande est alloué avec **malloc** et libéré avec **free**.

---
 
## Question 3 – Sortie avec **exit** ou Ctrl+D
 
**Objectif** : quitter le shell en affichant **Bye bye...**.
 
**Réalisation** :
- **is_exit_command()** compare la ligne à **"exit"** avec **strncmp**, en incluant le **'\0'** pour qu'une commande comme **exitx** ne soit pas acceptée.
- Ctrl+D fait renvoyer 0 à **read**.
- Dans les deux cas, la boucle s'arrête, **display_bye()** affiche le message de départ et la mémoire est libérée.
 
---
 
## Question 4 – Code de retour ou signal dans le prompt
 
**Objectif** : afficher **[exit:N]** ou **[sign:N]** selon la façon dont la commande précédente s'est terminée.
 
**Réalisation** :
- **execute_command()** renvoie le **status** rempli par **wait**.
- **display_status_prompt()** lit ce **status** avec **WIFEXITED** / **WEXITSTATUS** (terminaison normale) et **WIFSIGNALED** / **WTERMSIG** (terminaison par un signal).
- Le texte du prompt est construit avec **snprintf**, puis affiché avec **write**.
 
---
 
## Question 5 – Temps d'exécution
 
**Objectif** : ajouter au prompt la durée de la commande, par exemple **[exit:0|10ms]**.
 
**Réalisation** :
- **clock_gettime(CLOCK_MONOTONIC, ...)** est appelé avant le **fork** et après le **wait**. La durée en millisecondes est calculée à partir des secondes et des nanosecondes.
- **CLOCK_MONOTONIC** ne change pas si l'heure du système est modifiée.
- La durée est transmise par un pointeur, puisque la valeur de retour sert déjà au **status**.
 
---
 
## Question 6 – Commandes avec arguments
 
**Objectif** : exécuter des commandes comme **hostname -i** ou **ls -l**.
 
**Réalisation** :
- **parse_command()** découpe la ligne en mots avec **strtok**.
- Les mots sont rangés dans le tableau **args**, terminé par **NULL**, puis passés à **execvp**.
- **args** est alloué dynamiquement. Sa taille est limitée par **ARGS_MAX**, et une case est toujours gardée pour le **NULL**.
- Une ligne vide ne lance rien et réaffiche le prompt.
 
---
 
## Question 7 – Redirections **<** et **>**
 
**Objectif** : exécuter des commandes comme **ls > filelist.txt** ou **wc -l < filelist.txt**.
 
**Réalisation** :
- **parse_command()** reconnaît les mots **<** et **>**. Le mot qui suit est rangé dans **input_file** ou **output_file**, les autres mots vont dans **args**.
- Dans le fils, avant **execvp**, le fichier est ouvert avec **open**, puis branché sur l'entrée ou la sortie standard avec **dup2**.
- Pour **>**, le fichier est ouvert avec **O_WRONLY | O_CREAT | O_TRUNC**. Ses droits sont **S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH** (rw-r--r--).
- La redirection se fait dans le fils seulement : le shell garde son clavier et son écran.
- **execvp** conserve les descripteurs de fichiers. La commande lit ou écrit donc dans le fichier sans le savoir.
 
**Remise en forme du code** : à cette étape, le fichier qui gérait les commandes devenait trop long. Il a été découpé en plusieurs modules pour rendre le code plus clair :
- **reader** : lecture de la ligne et reconnaissance de **exit** ;
- **parser** : découpage de la ligne ;
- **executor** : création des processus, redirections et mesure du temps.
 
Le **main** ne contient plus que la boucle principale, qui appelle les fonctions de ces modules.

---

## Question 8 – Pipe **|**

**Objectif** : exécuter des commandes comme **ls | wc -l**.

**Réalisation** :
- La ligne est coupée en deux au niveau du **|** avec **strchr**, puis chaque partie est découpée avec **parse_command()**.
- **execute_pipe()** crée un tube avec **pipe** et lance deux fils : celui de gauche écrit dans le tube, celui de droite lit dedans, grâce à **dup2**.
- Le tube est fermé partout après usage, sinon la commande de droite attend indéfiniment.
- Le shell attend les deux fils avec **waitpid**.
