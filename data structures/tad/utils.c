#include <stddef.h>
#include <stdlib.h>

void	*ft_memcpy(void *dest, const void *src, size_t n){
	const char	*src_char;
	size_t		i;
	char		*dest_char;

	src_char = (const char *) src;
	dest_char = (char *) dest;
	i = 0;
	while (i < n)
	{
		dest_char[i] = src_char[i];
		i++;
	}
	return (dest);
}

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char		*copy;
	const unsigned char	*src_char;
	size_t				i;

	copy = (unsigned char *) dest;
	src_char = (const unsigned char *) src;
	if (!dest && !src)
		return (NULL);
	if (copy > src_char)
	{
		i = n;
		while (i > 0)
		{
			i--;
			copy[i] = src_char[i];
		}
	}
	else
		ft_memcpy(dest, src, n);
	return (dest);
}