#include <stdio.h>
#include <string.h>

#define MAX_N 1000
#define inf 0x3F3F3F3F

struct aresta { int vertice, peso; };

int n;
int distancia[MAX_N], n_vizinhos[MAX_N];
struct aresta lista[MAX_N][MAX_N];

void relaxa (int *x, int d)
{
  if (d < *x)
    *x = d;
}

void bellmanFord (int fonte)
{
  memset(distancia, inf, n * sizeof (int));
  distancia[fonte] = 0;

  for (int i = 0; i < n - 1; ++i)
    for (int u = 0; u < n; ++u)
      for (int j = 0; j < n_vizinhos[u]; ++j)
        relaxa(&distancia[lista[u][j].vertice], distancia[u] + lista[u][j].peso);
}

int main()
{
  int i, j, fonte;

  scanf("%d", &n);
  for (i = 0; i < n; ++i)
  {
    scanf("%d", &n_vizinhos[i]);
    for (j = 0; j < n_vizinhos[i]; ++j)
      scanf("%d%d", &lista[i][j].vertice, &lista[i][j].peso);
  }

  scanf("%d", &fonte);
  bellmanFord(fonte);

  for (i = 0; i < n; ++i)
    printf("%d -> %d = %d\n", fonte, i, distancia[i]);
  printf("\n");

  return 0;
}
