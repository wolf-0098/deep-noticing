**UTILISATION DE LA DEEP NOTICING MACHINE LEARNING LIBRARY**

*2026 - France*

*Logiciel Libre*  
*Free Software*

__Initialisation__

1. Création d'un Handler en pointeur : un handler correspond à un dataset
2. Lecture des fichiers pour les features et les labels avec auparavant conversion en binaire  
    Header d'un fichier binaire :   
        - Nombre magique  
        - Nombre d'images (de sample)  
        - Nombre de feature (de pixels)  
        - Taille d'une feature  
3. Extraction des classes pour permettre une manipulation de int par l'ordinateur à la place des classes de type variable
4. Séparation du dataset en train, validation et test

---

__Utilisation de l'algorithme KNN :__

1. Création d'un objet KNN en pointeur
2. Détermination de la méthode pour le calcul des distance (euclid ou manhattan)
3. PHASE DE TEST - DETERMINATION DE L'HYPERPARAMETRE K : déterminer les performances de validation avec plusieurs valeurs de K différentes
4. PHASE OPERATIONNELLE : en ayant configuré K avec sa meilleure valeur, on peut procéder aux prédiction sur le Test Set ou sur des échantillons quelconques

---

____

1.
2.
3.
4.
