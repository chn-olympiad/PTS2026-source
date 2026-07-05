#include <bits/stdc++.h>
using namespace std;

template <typename _Tp>
class SparseTable{
private:
    int n, log2dist;
    vector<vector<_Tp>> st;

    int log2_floor(unsigned int x) {return x ? __builtin_clz(1) - __builtin_clz(x) : -1;}

public:
    SparseTable() {}

    void build(const vector<_Tp> &arr){
        n = arr.size();
        log2dist = log2_floor(n) + 1;
        st.resize(log2dist);

        st[0] = arr;
        for (int i = 1; i < log2dist; i++){
            st[i].resize(n - (1 << i) + 1);
            for (int j = 0; j + (1 << i) <= n; j++){
                st[i][j] = min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
            }
        }
    }

    _Tp query(int l, int r){
        int i = log2_floor(r - l + 1);
        return min(st[i][l], st[i][r - (1 << i) + 1]);
    }
};

class Solver{
private:
    int case_id, node_num, query_num;
    vector<vector<int>> adj;

    //Euler Tour Technique
    vector<int> depth, first_occ;
    vector<pair<int, int>> euler;
    SparseTable<pair<int, int>> rmq;

    void euler_tour(int curr, int parent){
        euler.push_back({depth[curr], curr});
        first_occ[curr] = euler.size() - 1;
        for (int child : adj[curr]){
            if (child == parent) continue;
            depth[child] = depth[curr] + 1;
            euler_tour(child, curr);
            euler.push_back({depth[curr], curr});
        }
    }

    int query_lca(int u, int v){
        int l = first_occ[u], r = first_occ[v];
        if (l > r) swap(l, r);
        return rmq.query(l, r).second;
    }

    int query_dist(int u, int v){
        return depth[u] + depth[v] - 2 * depth[query_lca(u, v)] + 1;
    }

    //Brute Force
    vector<int> subtree_size;

    void dfs(int curr, int parent){
        subtree_size[curr] = 0;
        for (int child : adj[curr]){
            if (child != parent){
                dfs(child, curr);
                subtree_size[curr] += subtree_size[child] + 1;
            }
        }
    }

    //Special Case
    int solve_case2(int s, int t, int x_type, int y_type){
        if (x_type == 0 && y_type == 0) return 0;
        else if (x_type == 1 && y_type == 1) return query_dist(s, t);
        else return 1;
    }

    int solve_case_5_to_8(int s, int t, int amt){
        dfs(s, -1);
        int t_size = subtree_size[t];

        sort(subtree_size.begin(), subtree_size.end());
        int t_rank = (subtree_size.end() - upper_bound(subtree_size.begin(), subtree_size.end(), t_size)) + 1;

        return t_rank <= amt;
    }

    int solve_caseA(int root, int s, int t, int x_type, int y_type, int amt){
        vector<int> x_set;
        if (x_type == 0) x_set = {s};
        else x_set = {s, root, t};

        vector<int> y_set;
        if (y_type == 0) y_set = {t};
        else y_set = {s, root, t};

        int ans = 0;
        for (int x : x_set){
            for (int y : y_set){
                int val = -1;

                if (x == s || x == t){
                    if (y == root) val = 2;
                    else {
                        if (x == y) val = 1;
                        else val = 3;
                    }
                }
                if (x == root){
                    if (x == y) val = 1;
                    else val = 2;
                }

                if (val <= amt) ans++;
            }
        }

        return ans;
    }

public:
    Solver() {
        cin >> case_id;

        cin >> node_num;

        adj.resize(node_num);
        for (int i = 0; i < node_num - 1; i++){
            int u, v;
            cin >> u >> v;
            u--, v--;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        depth.resize(node_num, 0);
        subtree_size.resize(node_num);
        first_occ.resize(node_num, -1);
        euler_tour(0, -1);
        rmq.build(euler);

        int root = -1;
        for (int i = 0; i < node_num; i++){
            if ((int)adj[i].size() == node_num - 1){
                root = i;
                break;
            }
        }

        int query_num;
        cin >> query_num;

        while (query_num--){
            int s, t, x_type, y_type, amt;
            cin >> s >> t >> x_type >> y_type >> amt;
            s--, t--;

            if (amt == 1) cout << solve_case2(s, t, x_type, y_type) << "\n";
            else if (5 <= case_id && case_id <= 8) cout << solve_case_5_to_8(s, t, amt) << "\n";
            else if (case_id == 1) cout << solve_caseA(root, s, t, x_type, y_type, amt) << "\n";
        }
    }
};

int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    Solver();

    return 0;
}
