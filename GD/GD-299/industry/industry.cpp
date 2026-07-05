#include<bits/stdc++.h>
#define N 2003
using namespace std;
int c,t;
int n,m;
vector<int>g[N];
vector<int>s[N];
string f[N][N];
void calc(int u,int fa,int rt){
    s[u].clear();
    string cur="";
    vector<string>str;
    for(int v:g[u]){
        if(v==fa)continue;
        calc(v,u,rt);
        for(int i:s[v]){
            s[u].push_back(i);
        }
    }
    for(int i:s[u])str.push_back(f[rt][i]);
    s[u].push_back(u);
    sort(str.rbegin(),str.rend());
    for(string s:str){
        cur=cur+s+"1";
    }
    if(cur!="")cur.pop_back();
    if(cur==""){
        cur="1";
    }else{
        cur="2"+cur+"0";
    }
    f[rt][u]=cur;
}
int ff(int rt,int u){
    int cnt=1;
    for(int i=1;i<=n;i++){
        if(f[rt][i]>f[rt][u]){
            cnt++;
        }
    }
    return cnt;
}
void work(){
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        calc(i,0,i);
    }
    scanf("%d",&m);
    while(m--){
        int s,t,x,y,r;
        scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
        printf("%d\n",ff(s,t)<=r);
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&c);
    work();
}