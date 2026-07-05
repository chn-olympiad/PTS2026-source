#include<bits/stdc++.h>
using namespace std;
const int N=510;
void report(int c){
    cout<<c<<endl;
}
void invert(std::vector<int> s){
    for(int i=0;i<s.size();i++)
    cout<<s[i]<<' ';
    cout<<endl;
}
vector<int>vis;
set<int>st[N];
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    if(k==3){
        vis.clear();
        for(int i=1;i<=3;i++)
        vis.push_back(i);
        for(int i=1;i<=n;i++)
        st[i].clear();
        for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
        st[i].insert(j);
        for(int i=0;i<u.size();i++){
            if(u[i]>v[i])swap(u[i],v[i]);
            st[u[i]].erase(v[i]);
        }
        report(n*(n-1)/2-(n*(n-1)/2-m)%2);
        for(int i=1;i<=n;i++){
            while(st[i].begin()!=st[i].end()){
                if(st[i].size()>=2){
                    int x=*st[i].begin();
                    st[i].erase(x);
                    int y=*st[i].begin();
                    st[i].erase(y);
                    vis[0]=i;vis[1]=x;vis[2]=y;
                    invert(vis);
                }
                else {
                    int x=*st[i].begin();
                    st[i].erase(x);int y;
                    if(i==n-1)break;
                    if(st[x].begin()!=st[x].end()){
                        y=*st[x].begin();
                        st[x].erase(y);
                    }
                    else {
                        y=x+1;
                        st[x].insert(y);
                    }
                    vis[0]=i;vis[1]=x;vis[2]=y;
                    invert(vis);
                }
            }
        }
    }
}
void init(int c,int t){
    return;
}
int main(){
    int c,t;
    cin>>c>>t;
    init(c,t);
    while(t--){
        int n,m,p,k;
        cin>>n>>m>>k>>p;
        vector<int>u;
        vector<int>v;
        for(int i=1;i<=m;i++){
            int x,y;cin>>x>>y;
            u.push_back(x);
            v.push_back(y);
        }
        starmap(n,m,k,p,u,v);
    }
}
