#include "codexion.h"

int	request_has_higher_priority(t_request a, t_request b)
{
	if (a.key < b.key)
		return (1);
	if (a.key == b.key && a.seq < b.seq)
		return (1);
	return (0);
}