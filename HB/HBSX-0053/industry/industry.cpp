#include<bits/stdc++.h>
using namespace std;
const int M=1e5+5;
vector <int>e[M];
vector <int>sub[M];
int s,t,ox,oy,r;
int n,c;
bool cmp(int p,int q){
    return p>q;
}
void dfs(int x,int f){
    int l=e[x].size();
    for(int i=0;i<l;i++){
        if(e[x][i]==f){
            continue;
        }
        dfs(e[x][i],x);
        sub[x].push_back(e[x][i]);
        int li=sub[e[x][i]].size();
        for(int j=0;j<li;j++){
            sub[x].push_back(sub[e[x][i]][j]);
        }
    }
    int lth=sub[x].size();
    int tmp[lth];
    for(int i=0;i<lth;i++){
        tmp[i]=sub[x][i];
    }
    sort(tmp,tmp+lth,cmp);
    for(int i=0;i<lth;i++){
        sub[x][i]=tmp[i];
    }
    return;
}
bool cp(int z,int y){
    int lz=sub[z].size(),ly=sub[y].size();
    for(int i=0;i<min(lz,ly);i++){
        if(sub[z][i]!=sub[y][i]) return sub[z][i]>sub[y][i];
    }
    return lz>ly;
}
int f(int x,int y){
    int ans=1;
    dfs(x,x);
    for(int z=1;z<=n;z++){
        if(z==y) continue;
        if(cp(z,y)) ans++;
    }
    return ans;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&c);
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d %d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    int m;
    scanf("%d",&m);
    while(m--){
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        for(int i=0;i<n;i++){
            sub[i].resize(0);
        }
        if(f(s,t)<=r) printf("1\n");
        else printf("0\n");
    }
    return 0;
}
