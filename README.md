# Ginette

<img src="assets/ginette.png" alt="Logo" width="200">

Ginette, ou la "GNet" est une librairie réseau asynchrone, en C.
Elle supporte le TCP et l'UDP avec la même API !

Ce projet est un fork de la [kronknet](https://github.com/kronkorp/kronknet/), que j'ai aussi créé; mais à cause de mes nouvelles considérations concernant l'usage de l'IA générative dans les projets personnels, j'ai décidé de reprendre le projet là où il en était AVANT mon usage irrésponsable de l'IA.

## Exemple / Usage
Je n'ai pas encore eu le temps d'écrire l'usage "complet" de la GNet, mais en gros vous créez le serveur, vous lui fournissez 4 callbacks et ça part comme une lettre à la poste

```c
WIP
```

## Requirements & installation
### Avant de commencer
Il vous faudra les choses suivantes:
<details>

<summary>Criterion (pour les tests uniquement)</summary>

```sh
apt install libcriterion-dev
```

</details>

### Ensuite
Téléchargez Ginette depuis son repo, et installez-la
```sh
git clone https://github.com/GauthierMalfilatre/Ginette.git
cd Ginette
make install
```

## Feats
La kronknet est utilisée dans ces projets:
- [Zappy](https://github.com/GauthierMalfilatre/Zappy/), un projet Epitech
- [KUGE](https://github.com/kronkorp/KUGE), un moteur de jeu réalisé dans le cadre d'un projet Epitech

Ginette en elle même n'est pas encore utilisée dans des vrais projets...

## AI policy
Comme je l'ai dit, ma vision de l'IA générative pour écrire du code n'est pas positive - du moins dans les projets personnels, **faits pour apprendre quelque chose à leur créateur**. C'est pourquoi Ginette a été rebasé sur le dernier commit fait à la main de la kronknet.

Désormais, l'usage de l'IA générative sur ce projet se limitera à la lecture et aux conseils, en dernier recours. Chercher la solution sur stack overflow ou lire les mans apporte quand même beaucoup plus de joie que de tout faire faire par quelqu'un d'autre.

Plus exactement, ce projet se classe en AI:R d'après cet excellent site: https://0rwx.com/

## Contributing
Pour contribuer, quelques règles basiques:
- Pour les commits, [conventional commits](https://www.conventionalcommits.org/en/v1.0.0/)
- Pour les branches aussi (chore/xxx, fix/..., feat/...)
- Pas de push sur main ou sur dev directement
- Une issue liée à chaque pull request ! En créer une au besoin

## The Ginette team, nowaday
- Gautier Malfilatre (@GauthierMalfilatre)
