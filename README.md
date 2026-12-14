# 🐚 TP de Synthèse 2A — Ensea in the Shell (`enseash`)

Dépôt du **TP de synthèse de Programmation Système** (2ᵉ année, majeure Informatique, 2026-2027). Il contient :

- un **micro shell**, `enseash`, écrit en **C**, qui lance des commandes et affiche des informations sur leur exécution ;
- dans le prompt, le **code de retour** ou le **signal** de la commande précédente, ainsi que son **temps d'exécution** ;
- la gestion des **commandes avec arguments** et des **redirections** `<` et `>`.

---

## 📑 Sommaire

- [Prérequis](#-prérequis)
- [Structure du dépôt](#-structure-du-dépôt)
- [Démarrage rapide](#-démarrage-rapide)
- [Question 1 : message d'accueil](#-question-1--message-daccueil)
- [Question 2 : boucle REPL](#-question-2--boucle-repl)
- [Question 3 : sortie du shell](#-question-3--sortie-du-shell)
- [Question 4 : code de retour et signal](#-question-4--code-de-retour-et-signal)
- [Question 5 : temps d'exécution](#-question-5--temps-dexécution)
- [Question 6 : commandes avec arguments](#-question-6--commandes-avec-arguments)
- [Question 7 : redirections](#-question-7--redirections)
- [Limites et questions non traitées](#-limites-et-questions-non-traitées)
- [Utilisation de l'IA](#-utilisation-de-lia)
- [Auteurs](#-auteurs)

---

## 🔌 Prérequis

| Outil | Usage |
|-------|-------|
| Linux (Ubuntu) | Système d'exploitation de la salle de TP |
| `gcc` | Compilation du shell, avec les options `-Wall -Wextra` |
| Terminal `bash` | Lancement de `enseash` et tests |

### Contraintes imposées par le sujet

- affichage uniquement avec `write`, **pas de `printf`** ;
- chaînes de caractères manipulées avec les fonctions **`strn…`** de `string.h` ;
- **pas de `system`** ;
- constantes nommées avec `#define`, **pas de nombres magiques** ;
- code, noms de variables et commentaires **en anglais**.

---

## 📂 Structure du dépôt

```
.
├── Code_C/
│   ├── Q1.c … Q7.c     # Une version du shell par question
│   ├── utils.h         # ✅ Constantes et prototypes des fonctions
│   └── utils.c         # ✅ Code des fonctions communes
├── Capture/            # Captures d'écran des tests
└── README.md
```

### Fichiers principaux

| Fichier | Rôle |
|---------|------|
| `Q1.c` … `Q7.c` | Un fichier par question : chacun est obtenu en copiant le précédent, puis en ajoutant la nouvelle fonctionnalité |
| [`utils.h`](Code_C/utils.h) | Toutes les constantes (`#define`) et les prototypes des fonctions |
| [`utils.c`](Code_C/utils.c) | `write_message`, `time_elapsed`, `split`, `redirections` et `build_prompt` |

La **Q4** garde sa propre fonction `build_prompt_q4` : à cette étape, le prompt n'affiche pas encore la durée, alors que la version de `utils.c` l'affiche.

---

## 🚀 Démarrage rapide

1. Cloner le dépôt :
   ```bash
   git clone https://github.com/neku89123/2627_2A_ProgSyst_MALEPART_M-TIR.git
   ```
2. Aller dans le dossier du code :
   ```bash
   cd 2627_2A_ProgSyst_MALEPART_M-TIR/Code_C
   ```
3. Compiler une question (ici la version finale, Q7) :
   ```bash
   gcc -Wall -Wextra -o enseash Q7.c utils.c
   ```
4. Lancer le shell :
   ```bash
   ./enseash
   ```

Pour une autre question, il suffit de remplacer `Q7.c` par le fichier voulu.

---

Le shell repose sur une idée simple :

- **le shell** (processus parent) lit la commande, crée un **processus enfant** avec `fork`, puis attend sa fin avec `wait` ;
- **l'enfant** se remplace par la commande demandée avec `exec`.

Ainsi, le shell n'est jamais remplacé par la commande, et il peut réafficher le prompt une fois qu'elle est terminée.

---

## 👋 Question 1 : message d'accueil

### Objectif
Afficher un message d'accueil, suivi du prompt `enseash % `.

### Réalisation
La fonction `write_message` écrit une chaîne sur la sortie standard avec `write`. Sa longueur est calculée avec `strnlen`, limitée par `MAX_MSG_SIZE`.

`printf` n'est pas utilisé, car il passe par un tampon : ses affichages pourraient sortir dans le désordre avec ceux de `write`.

```
$ ./enseash
Bienvenue dans le Shell ENSEA.
Pour quitter, tapez 'exit'.
enseash %
```

---

## 🔁 Question 2 : boucle REPL

### Objectif
Lire une commande simple (sans argument), l'exécuter, puis revenir au prompt.

### Réalisation

| Étape | Fonction | Explication |
|-------|----------|-------------|
| Lecture | `read` | Lit la commande tapée. Le `'\n'` de la touche Entrée est remplacé par `'\0'` |
| Création de l'enfant | `fork` | Duplique le shell : renvoie `0` dans l'enfant |
| Exécution | `execlp` | L'enfant devient la commande ; le `p` cherche la commande dans le `PATH` |
| Attente | `wait` | Le shell attend la fin de la commande avant de réafficher le prompt |

```c
pid = fork();
if (pid == 0) {
    execlp(buf, buf, (char *)NULL);
    exit(EXIT_FAILURE);   // Reached only if the command does not exist
}
wait(&status);
```

Si la commande n'existe pas, `execlp` échoue et l'enfant s'arrête avec `exit`. Sans cela, il continuerait la boucle comme un second shell.

```
enseash % date
Mon Dec 14 08:38:20 AM CET 2026
enseash % ls
Q1.c  Q2.c  enseash
enseash %
```

---

## 🚪 Question 3 : sortie du shell

### Objectif
Quitter le shell avec la commande `exit` ou avec **Ctrl+D**, en affichant `Bye bye...`.

### Réalisation
- **`exit`** : la commande est comparée avec `strncmp(buf, EXIT_CMD, sizeof(EXIT_CMD))`. `sizeof` compte le `'\0'` final : seul `exit` exactement est reconnu, et non `exitfoo`.
- **Ctrl+D** : `read` renvoie `0`. Ce cas est séparé de la ligne vide, où `read` renvoie `1`.

Les deux cas sortent de la boucle, et `Bye bye...` est affiché une seule fois, après la boucle.

```
enseash % exit
Bye bye...
$
```

---

## 🔢 Question 4 : code de retour et signal

### Objectif
Afficher dans le prompt comment s'est terminée la commande précédente : `[exit:X]` si elle s'est terminée normalement, `[sign:X]` si elle a été tuée par un signal.

### Réalisation
La variable `status`, remplie par `wait`, se lit avec les macros de `sys/wait.h` :

| Macro | Question posée | Valeur obtenue |
|-------|----------------|----------------|
| `WIFEXITED` | La commande s'est-elle terminée normalement ? | si oui, `WEXITSTATUS` donne le **code de retour** |
| `WIFSIGNALED` | A-t-elle été tuée par un signal ? | si oui, `WTERMSIG` donne le **numéro du signal** |

Le prompt est construit avec `snprintf`, qui écrit dans un tableau sans rien afficher. Dans le format, `%%` permet d'écrire le caractère `%`.

### Test

![Test de la question 4](Capture/q4.png)

On lance `cat`, qui attend une saisie, puis on le tue depuis un autre terminal avec `pkill -9 cat` : le prompt affiche **`[sign:9]`**. Ensuite, `date` fonctionne et donne **`[exit:0]`**, alors que `false`, qui échoue exprès, donne **`[exit:1]`**.

---

## ⏱️ Question 5 : temps d'exécution

### Objectif
Mesurer le temps d'exécution de chaque commande avec `clock_gettime`, et l'afficher dans le prompt.

### Réalisation
- `clock_gettime` est appelé **juste avant le `fork`**, puis **juste après le `wait`**.
- L'horloge `CLOCK_MONOTONIC` est utilisée, car elle n'est pas affectée par un changement de l'heure du système.
- Le temps est donné en secondes (`tv_sec`) et en nanosecondes (`tv_nsec`). La fonction `time_elapsed` convertit la différence en **millisecondes** :

```c
return (end.tv_sec - start.tv_sec) * MS_BY_S
     + (end.tv_nsec - start.tv_nsec) / NS_BY_MS;
```

### Test

![Test de la question 5](Capture/q5.png)

`date` et `false` sont très rapides : quelques millisecondes seulement. Pour `cat`, on attend environ 3 secondes avant de le tuer : le prompt affiche alors **`[sign:9|3305ms]`**, ce qui correspond bien au temps d'attente.

---

## 🧩 Question 6 : commandes avec arguments

### Objectif
Exécuter des commandes avec des arguments, comme `ls -l` ou `hostname -i`.

### Réalisation
- La fonction `split` découpe la ligne en mots avec `strtok`, en utilisant l'espace comme séparateur.
- Les mots sont rangés dans un tableau `char *arg[MAX_ARG]`, terminé par `NULL`.
- `execlp` est remplacé par **`execvp`** : le `v` signifie que les arguments sont donnés dans un tableau.

```c
arg_count = split(buf, arg);
...
execvp(arg[0], arg);
```

`MAX_ARG` vaut 64 : avec un tampon de 128 caractères, une ligne contient au plus 64 mots (1 caractère et 1 espace par mot).

### Test

![Test de la question 6](Capture/q6.png)

`ls -1` affiche la liste des fichiers, un par ligne : l'argument `-1` est bien transmis. `bonjour` n'est pas une commande, donc le prompt affiche **`[exit:1]`**. `hostname -i` affiche l'adresse IP de la machine. Enfin, `sleep 2` attend 2 secondes, et le prompt affiche environ **`2011ms`**.

---

## 📁 Question 7 : redirections

### Objectif
Rediriger la sortie d'une commande vers un fichier avec `>`, et son entrée depuis un fichier avec `<`.

### Réalisation
Une commande écrit sur la **sortie standard** et lit sur l'**entrée standard**, sans savoir où elles mènent. Il suffit donc de les brancher sur un fichier avant de lancer la commande. C'est le rôle de la fonction `redirections` :

| Symbole | Ouverture du fichier (`open`) | Branchement (`dup2`) |
|---------|-------------------------------|----------------------|
| `>` | écriture : créé s'il n'existe pas, vidé s'il existe | sur la sortie standard |
| `<` | lecture seule : le fichier doit exister | sur l'entrée standard |

Le symbole est ensuite remplacé par `NULL` dans le tableau : la commande ne voit ni le symbole ni le nom du fichier.

La fonction est appelée **dans l'enfant**, juste **avant `execvp`** : seule la commande est redirigée, pas le shell.

### Qu'est ce que `execvp`, `fd` et `dup2`

- **`execvp(arg[0], arg)`** remplace le programme de l'enfant par la commande. Le premier argument est le nom de la commande, le second est le tableau de tous ses mots, terminé par `NULL`. Le `p` fait chercher la commande dans le `PATH`.
- **`fd`** (*file descriptor*) est le numéro que renvoie `open` quand il ouvre un fichier. Chaque programme a déjà trois numéros réservés : `0` pour l'entrée standard (le clavier), `1` pour la sortie standard (l'écran) et `2` pour les erreurs.
- **`dup2(fd, 1)`** fait pointer le numéro `1` vers le fichier ouvert : tout ce que la commande « affiche » part alors dans le fichier. Avec `dup2(fd, 0)`, la commande lit le fichier au lieu du clavier. On ferme ensuite `fd` avec `close`, car il ne sert plus.

L'ordre est donc : `open` → `dup2` → `close` → `execvp`. La commande démarre avec ses entrées-sorties déjà branchées sur les fichiers.

### Test

![Test de la question 7](Capture/q7.png)

`ls > filelist.txt` n'affiche rien : la liste des fichiers est écrite dans `filelist.txt`, comme le montre `cat filelist.txt`. Ensuite, `wc -l < filelist.txt` lit ce fichier et compte **13** lignes. Enfin, avec un fichier qui n'existe pas, le shell affiche **`Cannot open file`** et le prompt indique **`[exit:1]`**.

`filelist.txt` apparaît dans sa propre liste : c'est normal, car le fichier est créé juste avant que `ls` démarre.

---

## ⚠️ Limites et questions non traitées

### Questions non traitées
- **Question 8** : pipe avec `|`.
- **Question 9** : exécution en arrière-plan avec `&`.

### Limites connues
- Les symboles `<` et `>` doivent être entourés d'espaces : `ls > f.txt` fonctionne, mais pas `ls>f.txt`.
- La touche Retour arrière n'est pas gérée pendant la saisie.
- Une commande qui n'existe pas n'affiche pas de message : seul le prompt indique `[exit:1]`.

---

## 🤖 Utilisation de l'IA

Nous avons utilisé une **IA** pendant ce TP :

- pour nous **aider à rédiger ce README** ;
- pour nous **aider à comprendre les questions du TP**, et nous **expliquer l'objectif de chaque question** ;
- pour les **questions 6 et 7**, pour nous **guider dans la programmation** de nos fichiers : découpage de la commande en arguments avec `strtok`, utilisation de `execvp`, puis redirections avec `open` et `dup2`.

---

## 📚 Ressources

- Pages de manuel : `man 2 read`, `man 2 fork`, `man 3 exec`, `man 2 wait`, `man 3 clock_gettime`, `man 3 strtok`, `man 2 open`, `man 2 dup2`

---

## 👥 Auteurs

**MALEPART** et **M-TIR** — projet réalisé dans le cadre du TP de synthèse de Programmation Système, 2ᵉ année (2026-2027).
