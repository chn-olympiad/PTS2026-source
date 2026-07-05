#include<bits/stdc++.h>
using namespace std;
int n,m;
vector<int>g[100100],v[100100];
int rk[2020][2020];
int id[100100];
int dfn[100100],tot;
int mx[100100];
int cmp(vector<int> &x,vector<int> &y){
    int len=min(x.size(),y.size());
    for (int i=0;i<len;i++){
        int tmp=cmp(v[x[i]],v[y[i]]);
        if(tmp==0)return 0;
        if(tmp==2)return 2;
    }
    if(x.size()>y.size())return 0;
    if(x.size()<y.size())return 2;
    return 1;
}
bool cmpp(int x,int y){
    return cmp(v[x],v[y])<=1;
}
string ss[100100];
vector<string>vt[100100];
void dfs(int x,int pa){
    vt[x].clear();
    for (auto y:g[x])
    if(y!=pa){
        dfs(y,x);
        vt[x].push_back(ss[y]);
    }
    sort(vt[x].begin(),vt[x].end());
    ss[x]="(";
    for (auto i:vt[x])ss[x]+=i;
    ss[x]+=")";
}
void solve1(){
    int rt=0;
    for (int i=1;i<=n;i++)
    if(g[i].size()==n-1){rt=i;break;}
    // cerr<<rt<<"###\n";
    cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        vector<int>v1,v2;
        if(ox==0||s==t)v1.push_back(s);
        else{
            v1.push_back(s),v1.push_back(t);
            if(s==rt||t==rt);
            else v1.push_back(rt);
        }
        if(oy==0||s==t)v2.push_back(t);
        else{
            v2.push_back(s),v2.push_back(t);
            if(s==rt||t==rt);
            else v2.push_back(rt);
        }
        int ct=0;
        for (auto i:v1)
        for (auto j:v2){
            if(i==rt&&j==rt)ct++;
            else if(i==rt){
                if(r>=2)ct++;
            }else if(j==rt){
                if(r>=2)ct++;
            }else if(i==j)ct++; 
            else if(r>=3)ct++;
        }
        cout<<ct<<"\n";
        
    }
}
int dep[100100],fa[100100],cs[100100];
void dfs2(int x,int pa){
    dep[x]=dep[pa]+1;fa[x]=pa;
    for (auto y:g[x])
    if(y!=pa){
        dfs2(y,x);
    }
}
void solve2(){
    dfs2(1,0);
    cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        vector<int>v1,v2;
        if(ox==0||s==t)v1.push_back(s);
        else{
            int ss=s,tt=t;
            while(ss!=tt){
                if(dep[ss]<dep[tt])swap(ss,tt);
                v1.push_back(ss);ss=fa[ss];
                // cerr<<ss<<"$$$"<<tt<<"\n";
            }
            v1.push_back(ss);
        }
        if(oy==0||s==t)v2.push_back(t);
        else{
            int ss=s,tt=t;
            while(ss!=tt){
                if(dep[ss]<dep[tt])swap(ss,tt);
                v2.push_back(ss);ss=fa[ss];
            }
            v2.push_back(ss);
        }
        // cerr<<v1.size()<<"##\n";
        int ct=0;
        for (auto i:v1)cs[i]=1;
        for (auto j:v2)if(cs[j])ct++;
        for (auto i:v1)cs[i]=0;
        cout<<ct<<"\n";
        
    }
}
bool cmp2(int x,int y){
    return ss[x]<ss[y];
}
int main(){
    // freopen("industry.in","r",stdin);
    // freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int cid;cin>>cid;
    cin>>n;
    for (int i=1,x,y;i<n;i++)
    cin>>x>>y,g[x].push_back(y),g[y].push_back(x);
    if(cid==1){
        return solve1(),0;
    }
    if(cid==2){
        return solve2(),0;
    }
    for (int i=1;i<=n;i++){
        dfs(i,0);
        for (int j=1;j<=n;j++)
        id[j]=j;
        sort(id+1,id+n+1,cmp2);
        for (int j=1;j<=n;j++){
            if(j>1&&ss[id[j]]==ss[id[j-1]])rk[i][id[j]]=rk[i][id[j-1]];
            else rk[i][id[j]]=j;
        }
    }
    cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        cout<<((rk[s][t]<=r)?1:0)<<"\n";
    }
}