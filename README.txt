TextAdventure est un engin de jeux texte.

Il est compatible avec Windows et Linux.
Les histoires sont enregistrer dans le dossier data/Histoires/

Les histoire doivent etre enregister dans le fichier data/liste.txt afin d'etre reconnu par le jeux.

Chaque histoire doit suivre cette hierarchie :
	data/Histoires
		/NomDeHistoire
			_StoryFlow.txt
			PageDHistoire.txt
			AutrePage.txt
			...

Le fichier _StoryFlow.txt contient les données nécessaire a l'engin pour lire l'histoire dans l'ordre approprier et afficher les bons choix.
Le fichier _StoryFlow.txt contient la définition d'une page (le nom du fichier sans l'extention .txt) puis sur la prochaine ligne les différentes page qui seront présenté au joueur comme choix.
Chaque choix doivent etre sur la meme ligne séparé par un espace.
Une page n'ayant pas de choix (une fin d'histoire) doit avoir sa ligne de choix vide.