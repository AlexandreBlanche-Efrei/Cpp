# Death First Search - Episode 2 : Commentaires de ma solution

Pour résoudre l'épisode 1, il suffit de parcourir le graphe avec un BFS (parcours en largeur) et couper l'arête la plus proche entre un sommet et un gateway. Pour l'épisode 2, cela ne suffit pas.

Je dis qu'un sommet est :  
- *vide* s'il n'est voisin d'aucun gateway,
- *simple* s'il est voisin d'un seul gateway,
- *dangereux* s'il est voisin d'au moins deux gateways.

Les sommets **simples** ne posent pas de problème, on peut les traiter au dernier moment : si le virus est sur un tel sommet, on coupe son arête avec son voisin gateway.

Il faut traiter les sommets **dangereux** en priorité, pour les rendre simples.  
Mais il ne suffit pas de couper une arête du sommet dangereux le plus proche, car le virus peut passer par un long chemin composé de sommets simples, ne nous laissant pas le temps d'agir sur un sommet dangereux au bout du chemin.

Pendant les étapes où l'on a le choix (lorsque le virus est sur un sommet vide), il faut trouver le sommet dangereux que le virus peut atteindre via le moins de sommets vides.
J'applique donc l'algorithme de Dijkstra sur le graphe, en utilisant la bonne définition de distance :
```C++
const int dv = dist[u] + not(is_linked(v));
```

Mon algorithme est donc le suivant :  
- Si le virus est sur un sommet simple : traiter ce sommet.
- Sinon, s'il reste des sommets dangereux : Dijkstra pour trouver le sommets dangereux le plus prioritaire.
- Sinon, il ne reste que des sommets simples : BFS pour trouver le sommet simple le plus proche.
