# ft_ping

Implémentation du programme `ping` en C pour l'école 42.

## Description

`ft_ping` est une réimplémentation de la commande `ping` qui envoie des paquets ICMP ECHO_REQUEST à un hôte réseau et affiche les statistiques de réponse.

## Structure du projet

```
.
├── mandatory/
│   ├── src/
│   │   ├── ft_ping.c
│   │   └── utils.c
│   ├── include/
│   │   └── ft_ping.h
│   ├── Makefile
│   └── ft_ping
├── bonus/
│   ├── src/
│   │   ├── ft_ping.c
│   │   └── utils.c
│   ├── include/
│   │   └── ft_ping.h
│   ├── Makefile
│   └── ft_ping
└── README.md
```

## Compilation

### Partie Mandatory

```bash
cd mandatory
make
```

### Partie Bonus

```bash
cd bonus
make
```

## Utilisation

### Mandatory

```bash
sudo ./mandatory/ft_ping [OPTION...] HOST
```

**Options disponibles :**
- `-v, --verbose` : affichage verbeux
- `-h, -?, --help` : affiche l'aide

**Exemples :**
```bash
sudo ./mandatory/ft_ping google.com
sudo ./mandatory/ft_ping -v 8.8.8.8
sudo ./mandatory/ft_ping -h
```

### Bonus

```bash
sudo ./bonus/ft_ping [OPTION...] HOST
```

**Options disponibles :**
- `-v, --verbose` : affichage verbeux
- `-c, --count=NUMBER` : arrêter après avoir envoyé NUMBER paquets
- `-i, --interval=SECONDS` : attendre SECONDS secondes entre chaque paquet
- `-t, --ttl=NUMBER` : définir le Time To Live IP
- `-s, --size=NUMBER` : utiliser NUMBER comme nombre d'octets de données
- `-W, --timeout=SECONDS` : temps d'attente pour la réponse (en secondes)
- `-h, -?, --help` : affiche l'aide

**Exemples :**
```bash
sudo ./bonus/ft_ping -c 5 8.8.8.8
sudo ./bonus/ft_ping -i 2 -c 10 google.com
sudo ./bonus/ft_ping -s 128 -t 64 8.8.8.8
sudo ./bonus/ft_ping -W 5 -c 3 192.168.1.1
```

## Fonctionnalités

### Mandatory

- Gestion IPv4
- Accepte une IP valide et un hostname valide
- Gère les cas non fonctionnels (IP/hostname injoignables)
- Option `-h` : affiche une aide claire
- Option `-v` : affichage verbeux
- Vérifie les droits utilisateur (raw socket)
- Affiche des messages identiques au ping système
- Arrêt avec CTRL+C
- Statistiques de packet loss et RTT

### Bonus

- Option `-c` : limiter le nombre de paquets envoyés
- Option `-i` : personnaliser l'intervalle entre les paquets
- Option `-t` : personnaliser le TTL
- Option `-s` : personnaliser la taille des paquets
- Option `-W` : personnaliser le timeout de réception

## Contraintes

- Langage : C
- Environnement : Linux
- Fonctions interdites : `fcntl`, `poll`, `ppoll`
- Une seule variable globale maximum
- Code conforme à la Norme 42
- Compilation sans warnings (`-Wall -Wextra -Werror`)

## Notes importantes

- Le programme nécessite les droits root (sudo) pour créer des sockets raw
- Le comportement correspond au ping système avec une tolérance RTT de ±30 ms
- Les timeouts restent silencieux (comme le ping système)
- Les statistiques RTT ne s'affichent que si au moins un paquet a été reçu

## Makefile

Les Makefiles supportent les cibles suivantes :
- `make` ou `make all` : compile le projet
- `make clean` : supprime les fichiers objets
- `make fclean` : supprime les fichiers objets et l'exécutable
- `make re` : fait un `fclean` puis `all`
