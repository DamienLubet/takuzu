# takuzu-05c


## Table of Contents

- [takuzu-05c](#takuzu-05c)
  - [Table of Contents](#table-of-contents)
    - [General Info](#general-info)
    - [Installation](#installation)



### General Info
***
C'est un jeu Takuzu sur terminal. C'est un jeu contenant un tableau de taille 6x6 (par défaut) pouvant contenir des 0 et des 1.
Voici les règles du jeu:
 - il faut autant de 0 et de 1 sur chaque ligne / colonne
 - pas plus de 2 chiffres identiques côte à côte
Pour terminer le jeu, il suffit de remplir la grille en respectant ces règles.
Pour plus d'informations sur les commandes du jeu, tapez 'h' à son lancement.



Ajout d'une extention (game_ext) comprennant :
 - La possibilité de personnaliser le nombre de ligne et de colonne, tant que c'est des nombres paires.
 - une règle unique :
     - 2 lignes ou colonnes ne peuvent être identique
 - une règle wrapping :
     - la colonne la plus à gauche est adjacente à la colonne de droite
     - la ligne la plus en haut est adjacente à la ligne du bas
 - 2 nouvelles fonctionnalités:
     - annuler un coup joué
     - rejouer un coup annulé précedemment


Utilisation d'une structure double-ended_queue :
    https://github.com/orel33/queue
***

### Installation
***

Sur Linux (dans le terminal):


$ git clone git@gitlab.emi.u-bordeaux.fr:pt2/teams/tm05/takuzu-05c.git  
$ cd takuzu-05c/  
$ mkdir build  
$ cd build  
$ cmake ..  
$ make  
$ ./game_text       (pour jouer au jeu par défaut)  
***
