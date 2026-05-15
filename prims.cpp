// PRIMS ALGORITHM
#include <iostream>
using namespace std;

#define INF INT_MAX

int main()
{
    int V;
    int no_edge;
    int cost_path = 0;

    cout << "Enter number of vertices: ";
    cin >> V;

    int G[100][100];
    int selected[100];

    int i, j;

    for (i = 0; i < V; i++)
        selected[i] = 0;

    // Input adjacency matrix
    for (i = 0; i < V; i++)
    {
        for (j = i; j < V; j++)
        {
            if (i == j)
            {
                G[i][j] = INF;
            }
            else
            {
                cout << "Enter weight from " << i << " to " << j << ": ";
                cin >> G[i][j];

                if (G[i][j] == 0)
                    G[i][j] = INF;

                G[j][i] = G[i][j];
            }
        }
    }

    no_edge = 0;
    selected[0] = 1;

    int x, y;

    cout << "\nEdge : Weight\n";

    while (no_edge < V - 1)
    {
        int min = INF;
        x = 0;
        y = 0;

        for (i = 0; i < V; i++)
        {
            if (selected[i])
            {
                for (j = 0; j < V; j++)
                {
                    if (!selected[j] && G[i][j])
                    {
                        if (min > G[i][j])
                        {
                            min = G[i][j];
                            x = i;
                            y = j;
                        }
                    }
                }
            }
        }

        cout << x << " - " << y << " : " << G[x][y] << endl;

        selected[y] = 1;
        cost_path += G[x][y];
        no_edge++;
    }

    cout << "Minimum cost of path = " << cost_path;

    return 0;
}