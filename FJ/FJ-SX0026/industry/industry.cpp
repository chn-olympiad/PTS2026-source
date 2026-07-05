#include <bits/stdc++.h>
using namespace std;
namespace qwq{
    const int N=2005;
    int n,q,a[N][N];
    vector<int> w[N];
    vector<int> qwq;
    vector<vector<int> > qwq2;
    vector<int> G[N];
    bool cmp(int rt,vector<int> w1,vector<int> w2){
//        cout << "cmp:" << endl;
//        cout << "w1:";
//        for(int k:w1) cout << k << " ";
//        cout << "w2:";
//        for(int k:w2) cout << k << " ";
        for(int i=0;i<(int)min(w1.size(),w2.size());++i){
//            cout << "what" << endl;
            if(a[rt][w1[i]]!=a[rt][w2[i]]) return a[rt][w1[i]]<a[rt][w2[i]];
        }
        return w1.size()<w2.size();
    }
    void dfs(int u,int fa,int rt){
//        cout << u << endl;
        w[u].clear();
        for(int v:G[u]){
            if(v!=fa){
                dfs(v,u,rt);
                w[u].insert(w[u].end(),w[v].begin(),w[v].end());
                w[u].push_back(v);
            }
        }
//        cout << u << endl;
        sort(w[u].begin(),w[u].end(),[rt](int x,int y){return a[rt][x]>a[rt][y];});
//        cout << u << endl;
//        cout << "qwq:";
//        for(int k:qwq) cout << k << ' ';
//        cout << endl;
        auto it=upper_bound(qwq.begin(),qwq.end(),u,[rt](int x,int y)->bool{return cmp(rt,w[x],w[y]);});
//        cout << u << " " << it-qwq.begin() << endl;
        if(it==qwq.begin()||cmp(rt,w[*prev(it)],w[u])){
//                cout << "awa" << endl;
            qwq2.insert(qwq2.begin()+(it-qwq.begin()),vector<int>{u});
            qwq.insert(it,u);
        }
        else{
//                cout << "awa" << endl;
            qwq2[it-qwq.begin()-1].push_back(u);

        }
//        cout << u << endl;
        for(int i=0;i<(int)qwq2.size();++i){
            for(int k:qwq2[i]){
//                    cout << rt << " " << k << " ";
//            cout << endl;
                a[rt][k]=i;
            }
        }
//        cout << u << endl;
    }
    int f(int x,int y){
        int ans=1;
        for(int z=1;z<=n;++z){
            ans+=(a[x][z]>a[x][y]);
        }
        return ans;
    }
    int main(){
        int cid;
        cin >> cid;
        cin >> n;
        for(int i=1,u,v;i<n;++i){
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        for(int i=1;i<=n;++i){
            qwq.clear();
            qwq2.clear();
            dfs(i,0,i);
//            cout <<i << endl;
        }
//        for(int i=1;i<=n;++i){
//            for(int j=1;j<=n;++j) cout << a[i][j] << " ";
//            cout << endl;
//        }
        cin >> q;
        while(q--){
            int s,t,ox,oy,r;
            cin >> s >> t >> ox >> oy >> r;
            cout << (f(s,t)<=r) << '\n';
        }
        return 0;
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    std::ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    return qwq::main();
    return 0;
}
