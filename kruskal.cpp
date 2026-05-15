// KRUSKAL'S ALGORITHM
#include <iostream>
using namespace std;

#define INF INT_MAX

class Edge
{
public:
    int u, v, w;
};

int parent[100];

// Find parent
int find(int i)
{
    while (parent[i] != i)
        i = parent[i];

    return i;
}

// Union of two sets
void unionSet(int a, int b)
{
    int x = find(a);
    int y = find(b);

    parent[x] = y;
}

int main()
{
    int V;
    int cost_path = 0;

    cout << "Enter number of vertices: ";
    cin >> V;

    int G[100][100];

    // Input adjacency matrix
    for (int i = 0; i < V; i++)
    {
        for (int j = i; j < V; j++)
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

    // Initialize parent
    for (int i = 0; i < V; i++)
        parent[i] = i;

    int edge_count = 0;

    cout << "\nEdge : Weight\n";

    while (edge_count < V - 1)
    {
        int min = INF;
        int a = -1, b = -1;

        // Find minimum edge
        for (int i = 0; i < V; i++)
        {
            for (int j = 0; j < V; j++)
            {
                if (find(i) != find(j) && G[i][j] < min)
                {
                    min = G[i][j];
                    a = i;
                    b = j;
                }
            }
        }

        // Add edge
        unionSet(a, b);

        cout << a << " - " << b << " : " << min << endl;

        cost_path += min;
        edge_count++;
    }

    cout << "Minimum cost of path = " << cost_path;

    return 0;
}