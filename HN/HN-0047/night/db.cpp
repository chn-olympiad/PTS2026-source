#include <bits/stdc++.h>
using namespace std;


vector<int> merge(vector<int> a,vector<int> b){
    for(int p:a) b.push_back(p);
    return b;
}
bool checkjy(vector<vector<int> > G){
    if(G.size()<3) return 0;
    for(int i=0;i<3;i++){
        int fl=0;
        for(int p:G[i]) if(p==i+1) fl=1;
        if(fl==0) return 0;
    }
    return 1;
}
void out(vector<vector<int> > G){
    cout<<G[1].size()%3<<' '<<G[G.size()-1].size()%3<<'\n';
    for(int i=0;i<G.size();i++){
        cout<<"(";
        sort(G[i].begin(),G[i].end());
        for(int j=0;j<G[i].size();j++){
            cout<<G[i][j];
            if(j+1<G[i].size()) cout<<',';
        }
        cout<<")";
    }
    cout<<'\n';
}
void dfs(vector<vector<int> > G){
    if(checkjy(G)) out(G);
    if(G.size()==1) return ;
    vector<vector<int> > F;
    int len=G.size();
    for(int i=2;i<len;i++) F.push_back(G[i]);
    F.push_back(merge(G[0],G[1]));
    dfs(F);
    F.clear();
    F.push_back(merge(G[len-1],G[len-2]));
    for(int i=0;i<len-2;i++) F.push_back(G[i]);
    dfs(F);
}
int main(){
    ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int n=16;
    vector<vector<int> > G;
    for(int i=1;i<=n;i++) G.push_back({i});
    dfs(G);


    cerr<<1.0*clock()/CLOCKS_PER_SEC<<'\n';
    return 0;
}
//g++ checker.cpp -o checker -std=gnu++14 -O2 -static