#include<bits/stdc++.h>
using namespace std;
const int M=1e5+5;
int _,n,m,x,y,s,t,op1,op2,r;
int rt,cnt;
int dfn[M],num,fa[M][25],lg[M],dep[M];
vector<int>e[M],vec1,vec2;
void sol1(){
    cin>>n;rt=1;
    for(int i=1;i<n;i++){
        cin>>x>>y;
        e[x].emplace_back(y);
        e[y].emplace_back(x);
    }
    for(int i=1;i<=n;i++)if(e[i].size()>1)rt=i;
    cin>>m;
    for(int i=1;i<=m;i++){
        cnt=0;
        cin>>s>>t>>op1>>op2>>r;
        if(op1){
            if(s==t)vec1={s};
            else if(s==rt||t==rt)vec1={s,t};
            else vec1={s,t,rt};
        }
        else vec1={s};
        if(op2){
            if(s==t)vec2={t};
            else if(s==rt||t==rt)vec2={s,t};
            else vec2={s,t,rt};
        }
        else vec2={t};
        for(int x:vec1){
            for(int y:vec2){
                int id;
                if(x==rt){
                    if(y==rt)id=1;
                    else id=2;
                }
                else{
                    if(y==x)id=1;
                    else if(y==rt)id=2;
                    else id=3;
                }
                if(id<=r)cnt++;
            }
        }
        cout<<cnt<<"\n";
    }
}
inline int chkmn(int x,int y){return (dfn[x]<dfn[y]?x:y);}
void dfs(int x,int fx){
    dfn[x]=++num;
    dep[x]=dep[fx]+1;
    fa[dfn[x]][0]=fx;
    for(int y:e[x]){
        if(y^fx){
            dfs(y,x);
        }
    }
}
int lca(int x,int y){
    if(x==y)return x;
    x=dfn[x],y=dfn[y];
    if(x>y)swap(x,y);
    int l=lg[y-x];
    return chkmn(fa[x+1][l],fa[y-(1<<(l))+1][l]);
}
void sol2(){
    cin>>n;
    for(int i=2;i<=n;i++)lg[i]=lg[i/2]+1;
    for(int i=1;i<n;i++){
        cin>>x>>y;
        e[x].emplace_back(y);
        e[y].emplace_back(x);
    }
    dfs(1,0);
    for(int i=1;i<=20;i++){
        for(int j=1;j+(1<<(i-1))-1<=n;j++){
            fa[j][i]=chkmn(fa[j][i-1],fa[j+(1<<(i-1))][i-1]);
        }
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>s>>t>>op1>>op2>>r;
        if(op1&&op2){
            cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<"\n";
        }else{
            if(op1||op2){
                cout<<1<<"\n";
            }
            else{
                if(s==t){cout<<"1\n";}
                else cout<<"0\n";
            }
        }
    }
}
// void sol3(){

// }
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>_;
    if(_==1)sol1();
    if(_>=2)sol2();
    // if(_>=3)sol3();
    return 0;
}