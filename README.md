# libft

Ma bibliothèque C : 43 fonctions réécrites à la main, sans la libc (premier projet du tronc commun de l'école 42).
Elle regroupe des fonctions de `<ctype.h>`, `<string.h>` et `<stdlib.h>`, des utilitaires sur les chaînes, et une liste chaînée générique. Le tout se compile en une archive statique `libft.a`.

```c
trimmed = ft_strtrim("  --libft est ma premiere bibliotheque--  ", " -");
words = ft_split(trimmed, ' ');
```

```
0 : libft
1 : est
2 : ma
3 : premiere
4 : bibliotheque
```

## Sommaire

- [Fonctions](#fonctions)
- [Installation](#installation)
- [Utilisation](#utilisation)
- [Choix techniques](#choix-techniques)
- [Défauts connus et leur cause](#défauts-connus-et-leur-cause)
- [Structure du projet](#structure-du-projet)

## Fonctions

### Partie 1 : fonctions de la libc

Même prototype et même comportement que l'original, avec le préfixe `ft_`.

| Famille | Fonctions |
|---|---|
| Caractères | `ft_isalpha` `ft_isdigit` `ft_isalnum` `ft_isascii` `ft_isprint` `ft_toupper` `ft_tolower` |
| Chaînes | `ft_strlen` `ft_strlcpy` `ft_strlcat` `ft_strchr` `ft_strrchr` `ft_strncmp` `ft_strnstr` `ft_atoi` |
| Mémoire | `ft_memset` `ft_bzero` `ft_memcpy` `ft_memmove` `ft_memchr` `ft_memcmp` |
| Allocation | `ft_calloc` `ft_strdup` |

### Partie 2 : fonctions supplémentaires

| Fonction | Rôle |
|---|---|
| `ft_substr(s, start, len)` | copie au plus `len` caractères de `s` à partir de `start` |
| `ft_strjoin(s1, s2)` | concatène deux chaînes dans une nouvelle chaîne |
| `ft_strtrim(s1, set)` | retire les caractères de `set` au début et à la fin de `s1` |
| `ft_split(s, c)` | découpe `s` selon le séparateur `c`, renvoie un tableau terminé par `NULL` |
| `ft_itoa(n)` | convertit un `int` en chaîne |
| `ft_strmapi(s, f)` | nouvelle chaîne où chaque caractère est passé dans `f(index, caractère)` |
| `ft_striteri(s, f)` | applique `f(index, &caractère)` sur place |
| `ft_putchar_fd` `ft_putstr_fd` `ft_putendl_fd` `ft_putnbr_fd` | écriture sur un descripteur de fichier |

Toutes les fonctions qui renvoient une chaîne l'allouent avec `malloc` : c'est à l'appelant de la libérer.

### Bonus : liste chaînée

```c
typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}					t_list;
```

| Fonction | Rôle |
|---|---|
| `ft_lstnew(content)` | crée un maillon |
| `ft_lstadd_front(&lst, new)` / `ft_lstadd_back(&lst, new)` | ajoute un maillon au début / à la fin |
| `ft_lstsize(lst)` / `ft_lstlast(lst)` | nombre de maillons / dernier maillon |
| `ft_lstdelone(lst, del)` / `ft_lstclear(&lst, del)` | libère un maillon / toute la liste, le contenu étant libéré par `del` |
| `ft_lstiter(lst, f)` | applique `f` au contenu de chaque maillon |
| `ft_lstmap(lst, f, del)` | construit une nouvelle liste à partir des résultats de `f` |

## Installation

Il faut un compilateur C (`cc`) et `make`. Aucune autre dépendance.

```sh
git clone https://github.com/school-42-mvignes/libft.git
cd libft
make          # libft.a avec les parties 1 et 2
make bonus    # libft.a avec en plus les fonctions de liste
```

| Règle | Effet |
|---|---|
| `make` / `make all` | compile `libft.a` (34 fonctions) |
| `make bonus` | compile `libft.a` avec les 9 fonctions `ft_lst*` (43 fonctions) |
| `make clean` | supprime les `.o` |
| `make fclean` | supprime les `.o` et `libft.a` |
| `make re` | `fclean` puis `all` |

La compilation se fait avec `-Wall -Wextra -Werror`.

## Utilisation

On inclut `libft.h` et on lie le programme avec l'archive :

```sh
cc -Wall -Wextra -Werror main.c -I libft -L libft -lft -o demo
```

Exemple avec les chaînes (c'est le programme dont la sortie est en haut de ce README) :

```c
#include "libft.h"

int	main(void)
{
	char	**words;
	char	*trimmed;
	int		i;

	trimmed = ft_strtrim("  --libft est ma premiere bibliotheque--  ", " -");
	words = ft_split(trimmed, ' ');
	i = 0;
	while (words[i])
	{
		ft_putnbr_fd(i, 1);
		ft_putstr_fd(" : ", 1);
		ft_putendl_fd(words[i], 1);
		free(words[i]);
		i++;
	}
	free(words);
	free(trimmed);
	return (0);
}
```

Exemple avec la liste chaînée (après `make bonus`) :

```c
#include "libft.h"

static void	print(void *content)
{
	ft_putendl_fd(content, 1);
}

int	main(void)
{
	t_list	*list;

	list = NULL;
	ft_lstadd_back(&list, ft_lstnew(ft_strdup("deux")));
	ft_lstadd_back(&list, ft_lstnew(ft_strdup("trois")));
	ft_lstadd_front(&list, ft_lstnew(ft_strdup("un")));
	ft_lstiter(list, print);
	ft_putnbr_fd(ft_lstsize(list), 1);
	ft_putendl_fd(" elements", 1);
	ft_lstclear(&list, free);
	return (0);
}
```

```
un
deux
trois
3 elements
```

## Choix techniques

- **`ft_memmove` copie dans le bon sens.** Si la destination est après la source, la copie part de la fin : les zones peuvent se chevaucher sans que la source soit écrasée avant d'être lue.
- **`ft_itoa` passe par un `long`.** `-2147483648` n'a pas d'opposé dans un `int` ; en travaillant sur un `long`, le cas se traite comme les autres, sans chaîne écrite en dur.
- **`ft_split` en deux passes.** Une première passe compte les mots pour allouer le tableau à la bonne taille, la seconde alloue et copie chaque mot avec `ft_strlcpy`.
- **`ft_strtrim` s'appuie sur `ft_substr`.** La fonction ne fait que chercher l'indice de début et l'indice de fin, puis délègue la copie.
- **Comparaisons en `unsigned char`.** `ft_strncmp`, `ft_memcmp` et `ft_memchr` comparent des octets non signés, comme la libc : un caractère au-delà de 127 n'est pas vu comme négatif.

## Défauts connus et leur cause

La bibliothèque a été validée avec francinette pendant le développement. En relisant le code, il reste pourtant des cas limites mal gérés. Je préfère les lister avec leur cause.

### Lectures hors limites

- **`ft_strtrim` lit un octet avant la chaîne** quand elle est vide ou composée uniquement de caractères de `set`. La boucle qui cherche la fin recule tant qu'elle voit un caractère à retirer, sans s'arrêter à l'indice 0 : elle finit par lire `s1[-1]`. Le résultat renvoyé reste correct (une chaîne vide), mais la lecture est invalide.
  *Correction : arrêter la boucle quand l'indice de fin rejoint l'indice de début.*
- **`ft_strnstr` parcourt `big` jusqu'à son `'\0'`**, même au-delà de `len`. La limite `len` n'est vérifiée que dans la comparaison, pas dans la boucle principale. Le résultat est juste, mais sur un tampon non terminé la fonction lit trop loin.
  *Correction : ajouter `i < len` à la condition de la boucle principale.*

### Mémoire perdue quand `malloc` échoue

- **`ft_split`** : si l'allocation d'un mot échoue, les mots déjà alloués sont libérés mais pas le tableau lui-même.
  *Correction : libérer aussi `total_words` avant de renvoyer `NULL`.*
- **`ft_lstmap`** : si `ft_lstnew` échoue, le contenu que `f` vient de créer n'est rattaché à aucun maillon et n'est jamais libéré.
  *Correction : garder le résultat de `f` dans une variable et lui appliquer `del` en cas d'échec.*

### Autres points

- **`ft_calloc` ne détecte pas le débordement de `nmemb * size`.** Le test `(int)nmemb < 0 && (int)size < 0` ne couvre pas ce cas : si le produit dépasse `SIZE_MAX`, la fonction alloue un bloc trop petit au lieu de renvoyer `NULL`.
  *Correction : `if (size != 0 && nmemb > SIZE_MAX / size) return (NULL);`*
- **`make bonus` refait l'archive à chaque appel**, parce que la règle `bonus` ne correspond à aucun fichier.
- **`libft.h` inclut `<stdio.h>`** alors qu'aucune fonction n'en a besoin : c'est un reste de mes tests avec `printf`. De la même façon, d'anciennes versions sont restées en commentaire à la fin de `ft_strtrim.c` et `ft_substr.c`.
- **Pas de protection contre `NULL`** dans la plupart des fonctions (par exemple `ft_substr(NULL, 0, 1)` plante), comme les fonctions de la libc qu'elles reproduisent.

## Structure du projet

```
Makefile           règles all, bonus, clean, fclean, re
libft.h            prototypes et structure t_list
ft_is*.c ft_to*.c  tests et conversions de caractères
ft_str*.c          chaînes
ft_mem*.c          zones mémoire
ft_calloc.c ft_atoi.c ft_itoa.c ft_split.c
ft_put*_fd.c       écriture sur un descripteur de fichier
ft_lst*_bonus.c    liste chaînée (bonus)
```

## Auteur

Matthieu Vignes (`mvignes`) — École 42 Paris.
