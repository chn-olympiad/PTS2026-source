#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10,M=2e3+10;
int n,q,rnk[M][M],dep_mx[N],res,tot,c,dep[N],ff[N];
struct node{
    vector<int>s;
}a[M];
bool cmp(node a,node b){
    for(int i=0;i<min(a.s.size(),b.s.size());i++)
        if(a.s[i]!=b.s[i]) return a.s[i]<b.s[i];
    return a.s.size()<b.s.size();
}
int compare(node a,node b){
    if(a.s.size()!=b.s.size())
        return -1;
    for(int i=0;i<a.s.size();i++)
        if(a.s[i]!=b.s[i]) return -1;
    return 1;
}
vector<int>v[N],fl[N];
void dfs(int x,int fa){
    dep_mx[x]=1;
    for(int i:v[x]){
        if(i==fa) continue;
        dfs(i,x);
        dep_mx[x]=max(dep_mx[x],dep_mx[i]+1);
    }
    return;
}
void work(int x,int fa){
    for(int i:v[x]){
        if(i==fa) continue;
        ff[i]=x;
        dep[i]=dep[x]+1;
        work(i,x);
    }
    return;
}
bool ccb(int a,int b){
    return a>b;
}
bool upp(int c,int b){
    return cmp(a[c],a[b]);
}
void solve(int x){
    for(int i=1;i<=n;i++)
        fl[dep_mx[i]].push_back(i);
    for(int i:fl[1])
        rnk[x][i]=fl[1].size(),tot++;
    tot++;
    res=tot;
    for(int i=2;i<=n;i++){
        if(fl[i].size()==0) break;
        for(int j:fl[i]){
            for(int k:v[j])
                if(rnk[x][k]!=0) a[j].s.push_back(rnk[x][k]);
            sort(a[j].s.begin(),a[j].s.end(),ccb);
        }
        sort(fl[i].begin(),fl[i].end(),upp);
        for(int j=0;j<fl[i].size();j++){
            if(j!=fl[i].size()-1&&compare(a[fl[i][j]],a[fl[i][j+1]])==1&&j!=fl[i].size()-1){
                res++;
                continue;
            }
            else{
                tot=res,rnk[x][fl[i][j]]=res;
                int l=j;
                while(l>0&&compare(a[fl[i][j]],a[fl[i][l-1]])==1)
                    l--,rnk[x][fl[i][l]]=res;
            }
            res++;
        }  
    }
    for(int i=1;i<=n;i++)
        a[i].s.clear(),fl[i].clear(),dep_mx[i]=0;
    tot=res=0;
    return;
}
int lca(int x,int y){
    if(dep[x]<dep[y])
        swap(x,y);
    while(dep[x]!=dep[y])
        x=ff[x];
    while(x!=y)
        x=ff[x],y=ff[y];
    return x;
}
int dis(int x,int y){
    return dep[x]+dep[y]-dep[lca(y,x)]*2+1;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int l,r;
        cin>>l>>r;
        v[l].push_back(r);
        v[r].push_back(l);
    }
    cin>>q;
    if(n<=2000){
        for(int i=1;i<=n;i++){
            dfs(i,i);
            solve(i);
        }
        while(q--){
            int x,y,opx,opy,r;
            cin>>x>>y>>opx>>opy>>r;
            // cout<<x<<' '<<y<<' '<<n-rnk[x][y]+1<<' '<<r<<'\n';
            if(n-rnk[x][y]+1<=r)
                cout<<1<<'\n';
            else
                cout<<0<<'\n';
        }
    }
    else{
        int op=-1;
        for(int i=1;i<=n;i++)
            if(v[i].size()==n-1) op=i;
        if(op==-1){
            work(1,1);
            while(q--){
                int x,y,opx,opy,r;
                cin>>x>>y>>opx>>opy>>r;
                if(opx==0||opy==0){
                    if(x==y||opy==1||opx==1)
                        cout<<1<<'\n';
                    else
                        cout<<0<<'\n';
                }
                else
                    cout<<dis(x,y)<<'\n';
            }
        }
    }
    return 0;
}/*
0
23
13 12
18 8
17 15
4 7
17 9
1 11
23 14
23 16
7 21
11 22
19 7
13 20
15 6
5 14
1 23
7 5
10 19
17 8
13 22
20 6
9 3
4 2
1
15 22 0 0 4
*/