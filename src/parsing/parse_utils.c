#include "minirt.h"

static int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

static char	*malloc_word(char *s, int *pos)
{
	int		start;
	char	*word;

	while (s[*pos] && is_space(s[*pos]))
		(*pos)++;
	start = *pos;
	while (s[*pos] && !is_space(s[*pos]))
		(*pos)++;
	word = malloc(*pos - start + 1);
	if (!word)
		return (NULL);
	ft_strlcpy(word, s + start, *pos - start + 1);
	return (word);
}

static int	count_words(char *s)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (s[i])
	{
		while (s[i] && is_space(s[i]))
			i++;
		if (s[i])
			count++;
		while (s[i] && !is_space(s[i]))
			i++;
	}
	return (count);
}

char	**split_ws(char *s)
{
	int		words;
	int		i;
	int		pos;
	char	**tab;

	words = count_words(s);
	tab = malloc(sizeof(char *) * (words + 1));
	if (!tab)
		return (NULL);
	i = 0;
	pos = 0;
	while (i < words)
	{
		tab[i] = malloc_word(s, &pos);
		if (!tab[i])
		{
			free_split(tab);
			return (NULL);
		}
		i++;
	}
	tab[i] = NULL;
	return (tab);
}

void	free_split(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}
