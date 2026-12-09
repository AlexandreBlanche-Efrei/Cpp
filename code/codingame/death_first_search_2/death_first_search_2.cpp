#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <optional>

using namespace std;

namespace utils {

    void swap_with_back(std::vector<int>& v, int i) {
        int temp = v.back();
        v.back() = v[i];
        v[i] = temp;
    }

    int index(const std::vector<int>& v, int val) {
        for (int i = 0; i < v.size(); i++) {
            if (v[i] == val)
                return i;
        }
        return -1;
    }

    int dijkstra_index_min(const vector<int>& q, const vector<int>& dist) {
        int i_min = 0;
        int m = dist[q[i_min]];
        for (int i = 1; i < q.size(); i++) {
            int di = dist[q[i]];
            if (di < m) {
                i_min = i;
                m = di;
            }
        }
        return i_min;
    }
}

class graph {

    public:
        struct edge {
            int u, v;
        };

        using edge_list = std::vector<int>;
        std::vector<edge_list> neighbors;

        using bool_ = char;
        std::vector<bool_> is_gateway;

        std::vector<int> gateway_neighbors;

        int n; // Number of vertices

        // A vertex is *dangerous* if it is a neighbor of multiple gateways.
        int dangerous = 0; // Number of dangerous vertices


        graph(int nb_vert)
            :   neighbors(nb_vert),
                is_gateway(nb_vert),
                gateway_neighbors(nb_vert),
                n(nb_vert) {}

        inline void add_edge(int u, int v) {
            neighbors[u].push_back(v);
            neighbors[v].push_back(u);
        }

        void remove_edge(edge e) {
            const auto [ u, v ] = e;

            int i = utils::index(neighbors[u], v);
            utils::swap_with_back(neighbors[u], i);
            neighbors[u].pop_back();

            int j = utils::index(neighbors[v], u);
            utils::swap_with_back(neighbors[v], j);
            neighbors[v].pop_back();

            if (is_gateway[u]) {
                gateway_neighbors[v]--;
                if (gateway_neighbors[v] == 1)
                    dangerous--;
            }

            if (is_gateway[v]) {
                gateway_neighbors[u]--;
                if (gateway_neighbors[u] == 1)
                    dangerous--;
            }
        }

        void compute_gateway_neighbors() {
            for (int u = 0; u < n; u++) {
                if (is_gateway[u]) {
                    for (int v : neighbors[u]) {
                        gateway_neighbors[v]++;
                    }
                }
            }
        }

        int get_gateway_neighbor(int u) const {
            for (int v : neighbors[u]) {
                if (is_gateway[v])
                    return v;
            }
            return -1;
        }

        inline bool is_linked(int u) const {
            return gateway_neighbors[u] >= 1;
        }

        inline bool is_dangerous(int u) const {
            return gateway_neighbors[u] >= 2;
        }

        int count_dangerous() const {
            int cpt = 0;
            for (int u = 0; u < n; u++) {
                cpt += is_dangerous(u);
            }
            return cpt;
        }

        inline int free_distance(int u, int v) const {
            return not (is_linked(u) || is_linked(v));
        }

        struct vertex_dist {
            int u, dist;
        };

        /*
            A vertex is:
                - *free* if it has no gateway neighbors.
                - *linked* if it has at least one gateway neighbor
                - *dangerous* if it has at least two gateway neighbors

            The *free-distance* between two vertices u,v is defined as:
                    - if u or v is linked, d = 0
                    - otherwise, d = 1

            We handle them first if we are not immediately close to a gateway.

            Algorithm:
                if there is no dangerous vertex left:
                    Find the closest linked vertex.
                    Cut the edge between it and its gateway neighbor.

                if there are some dangerous vertices left:
                    Find the closest dangerous vertex w.r.t. the free-distance.
                    Cut one of its edges incident with a gateway.
        */

        // Does a bfs from vertex start
        edge bfs(int start) const {

            // Start the BFS
            std::queue<vertex_dist> q;
            static std::vector<bool_> marked(n);
            for (auto& m : marked) {
                m = false;
            }

            q.push({ start, 0 });
            marked[start] = true;

            optional<vertex_dist> candidate;

            while (not q.empty()) {
                const auto [ u, dist ] = q.front();
                q.pop();

                if (is_linked(u)) {
                    return { u, get_gateway_neighbor(u) };
                }

                for (int v : neighbors[u]) {
                    if (marked[v])
                        continue;

                    marked[v] = true;
                    q.push({ v, dist + 1 });
                }
            }

            return { -1, -1 };
        }

        int closest_dangerous(const vector<int>& dist) const {
            int u_min;
            int d_min;
            for (int u = 0; u < n; u++) {
                if (is_dangerous(u)) {
                    u_min = u;
                    d_min = dist[u];
                    break;
                }
            }
            for (int u = u_min + 1; u < n; u++) {
                if (not is_dangerous(u))
                    continue;
                const int du = dist[u];
                if (du < d_min) {
                    u_min = u;
                    d_min = du;
                }
            }
            return u_min;
        }

        vector<int> dijkstra(int start) const {
            vector<int> dist(n);
            const int infinite = n + 1;
            for (auto& d : dist)
                d = infinite;
            dist[start] = 0;

            vector<int> q(n);
            for (int i = 0; i < n; i++)
                q[i] = i;

            while (not q.empty()) {

                // cerr << "q.size() = " << q.size() << endl;

                const int i_min = utils::dijkstra_index_min(q, dist);
                const int u = q[i_min];
                utils::swap_with_back(q, i_min);
                q.pop_back();

                if (is_gateway[u])
                    continue;

                for (int v : neighbors[u]) {
                    const int dv = dist[u] + not(is_linked(v));
                    if (dist[v] > dv) {
                        dist[v] = dv;
                    }
                }
            }

            return dist;
        }

        edge search_most_important_edge(int start) const {

            // If start is a neighbor of a gateway, no choice
            if (gateway_neighbors[start] >= 1) {
                return { start, get_gateway_neighbor(start) };
            }

            if (dangerous == 0) {
                return bfs(start);
            }
            else {
                vector<int> dist = dijkstra(start);

                /*
                cerr << "-----" << endl;
                for (int u = 0; u < n; u++) {
                    if (is_dangerous(u)) {
                        cerr << u << ": " << dist[u] << endl;
                    }
                }
                */

                const int d = closest_dangerous(dist);
                return { d, get_gateway_neighbor(d) };
            }
        }
};

int main() {
    int n; // the total number of nodes in the level, including the gateways
    int l; // the number of links
    int e; // the number of exit gateways
    cin >> n >> l >> e; cin.ignore();

    graph gr(n);

    for (int i = 0; i < l; i++) {
        int n1; // N1 and N2 defines a link between these nodes
        int n2;
        cin >> n1 >> n2; cin.ignore();

        gr.add_edge(n1, n2);
    }
    for (int i = 0; i < e; i++) {
        int ei; // the index of a gateway node
        cin >> ei; cin.ignore();

        gr.is_gateway[ei] = true;
    }

    gr.compute_gateway_neighbors();
    gr.dangerous = gr.count_dangerous();

    // game loop
    while (1) {
        int si; // The index of the node on which the Bobnet agent is positioned this turn
        cin >> si; cin.ignore();

        /*
        cerr << "dangerous: " << gr.dangerous << endl;
        for (int u = 0; u < gr.n; u++) {
            if (gr.is_dangerous(u))
                cerr << u << endl;
        }
        */

        const graph::edge e = gr.search_most_important_edge(si);
        gr.remove_edge(e);
        
        // cerr << "edge_removed: " << e.u << ", " << e.v << endl;
        // cerr << "dangerous: " << gr.dangerous << endl;

        cout << e.u << ' ' << e.v << endl;
    }
}