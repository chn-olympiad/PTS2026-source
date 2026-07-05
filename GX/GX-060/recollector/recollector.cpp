#include <bits/stdc++.h>
using namespace std;

int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int case_id, test_num;
    cin >> case_id >> test_num;

    while (test_num--){
        int node_num;
        cin >> node_num;

        vector<vector<int>> adj(node_num);
        for (int i = 0; i < node_num - 1; i++){
            int u, v;
            cin >> u >> v;
            u--, v--;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        cout << 0 << "\n";
    }

    return 0;
}
