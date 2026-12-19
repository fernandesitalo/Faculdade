#define UNVISITED -1
#define VISITED 1
#define INF INT32_MAX

struct Graph {
    vector< vii > adjList;
    vector<int> dfs_visit;
    vector<int> indegree;
    vector<bool> visited;

    bool isDirected;

    unsigned int n;

    Graph(bool isDirected = true) : isDirected(isDirected) { n = 0; }
    Graph(unsigned int n, bool isDirected) :
       isDirected(isDirected) { this->n = n; reset(); }

    void setEdge(int u, int v, int peso = 1) {
        adjList[u].push_back(make_pair(v, peso));
        if (!isDirected) adjList[v].push_back(make_pair(u, peso));
        ++indegree[v];
    }

    void reset() {
        adjList = vector< vii > (n, vii());
        dfs_visit = vector<int> (n, UNVISITED);
        indegree = vector<int> (n, 0);
        visited = vector<bool> (n, false);
    }

    void reset(int n) {
        this->n = n;
        reset();
    }
};



void dfs1(Graph &graph, int u) {
    graph.dfs_visit[u] = VISITED;
    for (int j = 0; j < int(graph.adjList[u].size()); j++) {
        ii v = graph.adjList[u][j];
        if (graph.dfs_visit[v.first] == UNVISITED)
            dfs1(graph, v.first);
    }
}

vector<int> vetTs;
void dfs2(Graph &graph, int u) {
    graph.dfs_visit[u] = VISITED;
    for (int j = 0; j < int(graph.adjList[u].size()); j++) {
        ii v = graph.adjList[u][j];
        if (graph.dfs_visit[v.first] == UNVISITED)
            dfs2(graph, v.first);
    }
    vetTs.push_back(u);
}


void toposort1(Graph &graph)
{
    vetTs.clear();
    for (int i = 0; i < int(graph.n); ++i)
        if (graph.dfs_visit[i] == UNVISITED) dfs2(graph, i);
}

//Kahn’s algorithm
void toposort2(Graph &graph, vector<int> ts)
{
    priority_queue<int, vector<int>, greater<int> > q;
    ts.clear();

    //Adicionando vertices com grau 0
    for (int i = 0; i < int(graph.indegree.size()); ++i)
        if (graph.indegree[i] == 0) q.push(i);

    while (!q.empty()) {
        int u = q.top();
        q.pop();

        ts.push_back(u);

        // search others
        for (int i = 0; i < int(graph.adjList[u].size()); ++i) {
            int v = graph.adjList[u][i].first;

            --graph.indegree[v];
            if (graph.indegree[v] == 0)
                q.push(v);

        }
    }
}

map<char, int> m1;
map<int, char> m2;
bool no;

//  Main recursive function to print all possible
//  topological sorts
void alltopologicalSortUtil(Graph &graph, vector<int> &res)
{
    // To indicate whether all topological are found
    // or not
    bool flag = false;

    for (int i = 0; i < int(graph.n); i++)
    {
        //  If indegree is 0 and not yet visited then
        //  only choose that vertex
        if (graph.indegree[i] == 0 && !graph.visited[i])
        {
            //  reducing indegree of adjacent vertices
            for (auto j = graph.adjList[i].begin(); j != graph.adjList[i].end(); ++j)
                graph.indegree[j->first]--;

            //  including in result
            res.push_back(i);
            graph.visited[i] = true;
            alltopologicalSortUtil(graph, res);

            // resetting visited, res and indegree for
            // backtracking
            graph.visited[i] = false;
            res.erase(res.end() - 1);
            for (auto j = graph.adjList[i].begin(); j != graph.adjList[i].end(); ++j)
                graph.indegree[j->first]++;

            flag = true;
        }
    }

    //  We reach here if all vertices are visited.
    //  So we print the solution here
    if (!flag && res.size() == graph.n)
    {
        no = false;
        for (int i = 0; i < int(res.size()); i++) {
            cout << m2[res[i]];
            if (i != int(res.size()) - 1) printf(" ");
        }
        cout << endl;
    }
}

//  The function does all Topological Sort.
//  It uses recursive alltopologicalSortUtil()
void alltopologicalSort(Graph &graph)
{
    vector<int> res;
    alltopologicalSortUtil(graph, res);
}


int dr[] = {1, 0, -1,  0};
int dc[] = {0, 1,  0, -1};
vector< string > grid;
bool visited[100][100], temNavio;
int lr, cr;

int floodFill(int r, int c)
{
    if (r < 0 || r >= int(grid.size()) ||
        c < 0 || c >= int(grid[r].size()) ||
        grid[r][c] == '.' || visited[r][c]) return 0;

    visited[r][c] = true;
    if (grid[r][c] == 'x') temNavio = true;

    int ans = 1;
    for (int d = 0; d < 4; ++d)
        ans += floodFill(r + dr[d], c + dc[d]);
    return ans;
}


void bfs(Graph &graph, int s) {
    //vector<int> d = vector<int>(graph.n, -1);
    //d[s] = 0;
    graph.visited = vector<bool>(graph.n, false);
    queue<int> q;
    q.push(s);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int j = 0; j < int(graph.adjList[u].size()); ++j) {
            ii v = graph.adjList[u][j];
            if (!graph.visited[v.first]) {
                graph.visited[v.first] = true;
                q.push(v.first);
            }
        }
    }
}

double tmax;
int vertex, vI, vF;
bool between;

vii vetEdge;
inline void dijkstra(Graph &graph) {

    vi dist(graph.n, INF);
    dist[0] = 0;
    priority_queue< ii, vector<ii>, greater<ii> > pq; pq.push(ii(0, 0));
    while (!pq.empty()) {
        ii front = pq.top(); pq.pop();
        int d = front.first, u = front.second;
        if (d > dist[u]) continue;
        for (int j = 0; j < int(graph.adjList[u].size()); j++) {
            ii v = graph.adjList[u][j];
            if (dist[u] + v.second < dist[v.first]) {
                dist[v.first] = dist[u] + v.second;
                pq.push(ii(dist[v.first], v.first));
            }
        }
    }


    between = false;
    tmax = -1;
    for (int i = 0; i < int(dist.size()); ++i)
    {
        if (dist[i] > tmax) {
            tmax = dist[i];
            vertex = i;
        }
    }

    double newValue;
    for (auto item : vetEdge) {
        newValue = (dist[item.first] + dist[item.second] + graph.getEdge(item.first, item.second)) / 2.0;
        if (newValue > tmax) {
            tmax = newValue;
            between = true;
            vI = min(item.first, item.second);
            vF = max(item.first, item.second);
        }
    }
}

stack<int> bfs2(Graph &graph, int s, int d) {
 
    graph.visited = vector<bool>(graph.n, false);
    vector<int> pai(graph.n, -1);
    queue<int> q;
    bool find = false;
 
    q.push(s);
 
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int j = 0; j < int(graph.adjList[u].size()); ++j) {
            ii v = graph.adjList[u][j];
 
            if (!graph.visited[v.first]) {
                graph.visited[v.first] = true;
                q.push(v.first);
                pai[v.first] = u;
                if (v.first == d) {
                    find = true;
                    break;
                }
            }
 
        }
        if (find) break;
    }
 
    stack<int> st;
    if (!find) return st;
 
    int i = d;
    while (true) {
        st.push(i);
        if (i == s) break;
        i = pai[i];
    }
 
    return st;
}
 
map<int, int> mp;
int bfs3(Graph &graph, int s, int a) {
    //printf("s = %d, a = %d\n", s, a);
    if (s == a) return 0;
    vector<int> d = vector<int>(graph.n, -1);
    d[s] = 0;
    graph.visited = vector<bool>(graph.n, false);
    graph.visited[s] = true;
    priority_queue< ii, vector<ii>, greater<ii> > q;
    q.push(make_pair(0, s));
 
    while (!q.empty()) {
        int u = q.top().second; q.pop();
        for (int j = 0; j < int(graph.adjList[u].size()); ++j) {
            ii v = graph.adjList[u][j];
            if (!graph.visited[v.first]) {
                int valor = d[u] + 1;
                while (mp.find(valor) != mp.end() && mp[valor] == v.first) ++valor;
                //printf("v = %d\n", valor);
                if (v.first == a) return valor;
                d[v.first] = valor;
                graph.visited[v.first] = true;
                q.push(make_pair(d[v.first], v.first));
                //printf("V = %d t = %d\n", v.first, d[v.first]);
            }
        }
    }
 
    return -1;
}
 
bool isBipartite(Graph graph, int s)
{
    vi color(graph.n, -1); color[s] = 0;
    queue<int> q; q.push(s);
 
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int j = 0; j < int(graph.n); j++) {
            ii v = graph.adjList[u][j];
            if (color[v.first] == -1) {
                color[v.first] = 1 - color[u];
                q.push(v.first);
            } else if (color[v.first] == color[u])
                return false;
        }
    }
 
    return true;
}

vector<pair<int, int>> bridge;
void articulationPointAndBridge(Graph &graph, int u) {

    graph.dfs_low[u] = graph.dfs_visit[u] = graph.dfsNumberCounter++; // dfs_low[u] <= dfs_num[u]

    for (int j = 0; j < int(graph.adjList[u].size()); j++) {
        int v = graph.adjList[u][j].first;
        if (graph.dfs_visit[v] == UNVISITED) { // a tree edge
            graph.dfs_parent[v] = u;
            if (u == graph.dfsRoot) graph.rootChildren++; // special case if u is a root
            articulationPointAndBridge(graph, v);

            if (graph.dfs_low[v] >= graph.dfs_visit[u]) // for articulation point
                graph.articulation_vertex[u] = true; // store this information first

            if (graph.dfs_low[v] > graph.dfs_visit[u]) // for bridge
                bridge.push_back(make_pair(min(u, v), max(u, v)));//printf(" Edge (%d, %d) is a bridge\n", u, v.first);

            graph.dfs_low[u] = min(graph.dfs_low[u], graph.dfs_low[v]); // update dfs_low[u]
        }
        else if (v != graph.dfs_parent[u]) // a back edge and not direct cycle
            graph.dfs_low[u] = min(graph.dfs_low[u], graph.dfs_visit[v]); // update dfs_low[u]
    }
}

vector<pair<int, int>> bridge;
vector<int> articulation_vertex;

void articulationPointAndBridge(Graph &graph, int u) {

    graph.dfs_low[u] = graph.dfs_visit[u] = graph.dfsNumberCounter++; // dfs_low[u] <= dfs_num[u]

    for (int j = 0; j < int(graph.adjList[u].size()); j++) {
        int v = graph.adjList[u][j].first;
        if (graph.dfs_visit[v] == UNVISITED) { // a tree edge
            graph.dfs_parent[v] = u;
            if (u == graph.dfsRoot) graph.rootChildren++; // special case if u is a root
            articulationPointAndBridge(graph, v);

            if (graph.dfs_low[v] >= graph.dfs_visit[u]) { // for articulation point
                articulation_vertex[u]++; }// store this information first

            if (graph.dfs_low[v] > graph.dfs_visit[u]) // for bridge
                bridge.push_back(make_pair(min(u, v), max(u, v)));//printf(" Edge (%d, %d) is a bridge\n", u, v.first);

            graph.dfs_low[u] = min(graph.dfs_low[u], graph.dfs_low[v]); // update dfs_low[u]
        }
        else if (v != graph.dfs_parent[u]) // a back edge and not direct cycle
            graph.dfs_low[u] = min(graph.dfs_low[u], graph.dfs_visit[v]); // update dfs_low[u]
    }
}


void callBridage()
{
	articulation_vertex = vector<int> (graph.n, 0);

	for (int i = 0; i < int(graph.n); i++)
		if (graph.dfs_visit[i] == UNVISITED) {
			graph.dfsRoot = i; graph.rootChildren = 0;
			articulationPointAndBridge(graph, i);
			articulation_vertex[i] = (graph.rootChildren > 1);
		}
}

vector<int> cc;
void dfs1(Graph &graph, int u) {

    cc.push_back(u);
    graph.dfs_visit[u] = VISITED;

    for (int j = 0; j < int(graph.adjList[u].size()); j++) {
        ii v = graph.adjList[u][j];
        if (graph.dfs_visit[v.first] == UNVISITED)
            dfs1(graph, v.first);
    }
}

map<string, int> mp1;
map<int, string> mp2;

//Grafos não direcionados
int findConnectedComponents(Graph &graph) {
    int numCC = 0;

    graph.dfs_visit.assign(graph.n, UNVISITED);
    for (int i = 0; i < int(graph.n); ++i)
        if (graph.dfs_visit[i] == UNVISITED) {
            ++numCC, dfs1(graph, i);

        }
    return numCC;
}

vector<int> S;

//Grafos direcionados
void tarjanSCC(Graph &graph, int u) {

    graph.dfs_low[u] = graph.dfs_visit[u] = graph.dfsNumberCounter++; // dfs_low[u] <= dfs_num[u]
    S.push_back(u); // stores u in a vector based on order of visitation
    graph.visited[u] = 1;

    for (int j = 0; j < int(graph.adjList[u].size()); j++) {
        int v = graph.adjList[u][j].first;
        if (graph.dfs_visit[v] == UNVISITED)
            tarjanSCC(graph, v);

        if (graph.visited[v]) // condition for update
            graph.dfs_low[u] = min(graph.dfs_low[u], graph.dfs_low[v]); }

    if (graph.dfs_low[u] == graph.dfs_visit[u]) { // if this is a root (start) of an SCC
        ++graph.numSCC;
        //printf("SCC %d:", ++numSCC); // this part is done after recursion
        while (1) {
            int v = S.back(); S.pop_back(); graph.visited[v] = 0;
            //printf(" %d", v);
            if (u == v) break; }
        //printf("\n");
    }
}

void callTop()
{
	graph.dfs_visit.assign(n, UNVISITED);
	graph.dfs_low.assign(n, 0);
	graph.visited.assign(n, 0);
	graph.dfsNumberCounter = graph.numSCC = 0;

	for (int i = 0; i < n; i++)
		if (graph.dfs_visit[i] == UNVISITED)
			tarjanSCC(graph, i);
}
