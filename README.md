![https://github.com/SimonBombardier/TextAdventure/blob/master/data/cover.jpg](https://github.com/SimonBombardier/TextAdventure/blob/master/data/cover.jpg)
# **TexteAdventure**

TextAdventure est un engin de jeux texte.

Il est compatible avec Windows et Linux.

## Implementation

Les histoires sont enregistré dans le dossier data/Histoires/


Chaque histoire est contenu dans son dossier  :

    data/Histoires/*NomDeHistoire*/

Le nom du dossier sera le nom de l'histoire afficher dans la liste des histoire.

### Structure des d'histoires
Une histoire doit contenir le fichier _StoryFlow.txt a la racine de son dossier.

    data/Histoires/*NomDeHistoire*/_StoryFlow.txt

 Le fichier _StoryFlow.txt contient les données nécessaire a l'engin pour lire l'histoire dans l'ordre approprier et afficher les bons choix. Il contient la définition des pages (le nom du fichier sans l'extention .txt) puis sur la prochaine ligne les différentes page qui seront présenté au joueur comme choix.

    Page1
    Page2 Page3
    Page2
    
    Page3
    Page2 Page1


> Chaque choix doivent être sur la même ligne séparé par un espace.
> 
> Une page n'ayant pas de choix (une fin d'histoire) doit avoir sa ligne
> de choix vide.
