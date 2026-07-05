#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
const int maxn=101000;
int c,n,xx,yy,m,ss,tt,ox,oy,r,rt;
vector<int>v[maxn],v2[maxn],v3[maxn];
int fa[25][maxn],dep[maxn],hei[maxn],t[maxn],p[maxn],cntt;
bool cmp1(int uu,int vv){
    return t[uu]>t[vv];
}
bool cmp2(int uu,int vv){
    int xx=min(v3[uu].size(),v3[vv].size());
    for(int i=0;i<xx;i++){
        if(t[v3[uu][i]]!=t[v3[vv][i]])return t[v3[uu][i]]<t[v3[vv][i]];
    }
    return v3[uu].size()<v3[vv].size();
}
void dfs(int now,int f){
    fa[0][now]=f,dep[now]=dep[f]+1,hei[now]=1;
    for(int u:v[now])if(u!=f)dfs(u,now),hei[now]=max(hei[now],hei[u]+1);
    v2[hei[now]].push_back(now);
}
void init(){
    for(int i=1;i<=20;i++)for(int j=1;j<=n;j++)fa[i][j]=fa[i-1][fa[i-1][j]];
}
void init2(){
    for(int i=1;i<=n;i++)v3[i].clear(),v3[i].shrink_to_fit();
    for(int i=1;i<=n;i++){
        int tt=fa[0][i];
        while(tt)v3[tt].push_back(i),tt=fa[0][tt];
    }
}
int query(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    int ans=dep[x]-dep[y]+1;
    for(int i=20;i>=0;i--)if(dep[fa[i][x]]>=dep[y])x=fa[i][x];
    if(x==y)return ans;
    for(int i=20;i>=0;i--)if(fa[i][x]!=fa[i][y])x=fa[i][x],y=fa[i][y],ans+=(1<<i+1);
    return ans+2;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++)cin>>xx>>yy,v[xx].push_back(yy),v[yy].push_back(xx);
    if(c==1)for(int i=1;i<=n;i++)if(v[i].size()==n-1)rt=i;
    dfs(1,0);init();
    cin>>m;
    while(m--){
        cin>>ss>>tt>>ox>>oy>>r;
        if(c==1){
            if(ss==tt)cout<<"1\n";
            else if(ss==rt||tt==rt){
                if(tt==rt)swap(ss,tt),swap(ox,oy);
                if(ox==1&&oy==1)cout<<2+2*(r>=2)<<"\n";
                else if(ox==1||oy==1)cout<<1+(r>=2)<<"\n";
                else cout<<(r>=2)<<"\n";
            }
            else{
                if(ox==1&&oy==1)cout<<3+4*(r>=2)+2*(r>=3)<<"\n";
                else if(ox||oy)cout<<1+(r>=2)+(r>=3)<<"\n";
                else cout<<(r>=3)<<"\n";
            }
        }
        else if(r==1){
            if(ox&&oy)cout<<query(ss,tt)<<"\n";
            else if(ox||oy)cout<<"1\n";
            else cout<<(ss==tt)<<"\n";
        }
        else if(5<=c&&c<=11){
            for(int i=1;i<=n;i++)v2[i].clear();
            dfs(ss,0);init2();//cout<<hei[1]<<" "<<hei[2]<<" "<<hei[3]<<"\n";
            for(int i=1;i<=n;i++)t[i]=0;cntt=0;
            for(int i=1;i<=n;i++){
                int le=cntt;
                for(int u:v2[i])p[++cntt]=u,sort(v3[u].begin(),v3[u].end(),cmp1);
                sort(p+le+1,p+cntt+1,cmp2);
                for(int j=le+1;j<=cntt;j++)t[p[j]]=(j==1?1:t[p[j-1]]+cmp2(p[j-1],p[j]));
            }
            //cout<<v3[1].size()<<p[1]<<v3[2].size()<<p[2]<<v3[3].size()<<p[3]<<cmp2(1,2)<<"\n";
            int answ=0;
            for(int i=1;i<=n;i++)if(p[i]==tt){
                //cout<<i<<" ";
                while(t[p[i+1]]==t[p[i]])++i;
                answ=i;
            }
            cout<<(n-answ+1<=r)<<"\n";
        }
    }
    return 0;
}
//g++ industry.cpp -o industry.exe -std=gnu++14 -O2 -static