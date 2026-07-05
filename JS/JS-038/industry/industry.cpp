#include<bits/stdc++.h>
using namespace std;
int CCFILOVEYOU,m,c,n;
vector<int>con[100005];
namespace sub1{
    int rt;
    void solve(){
        for(int i=1;i<=n;i++)if(con[i].size()==n-1)rt=i;
        scanf("%d",&m);
        while(m--){
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(!ox && !oy){
                if(s!=rt)printf("%d\n",(t==s?1:t==rt?2:3)<=r);
                else printf("%d\n",(t==s?1:2)<=r);
            }
            else if(ox && !oy || !ox && oy){
                if(s!=rt){
                    if(t==s)printf("%d\n",1<=r);
                    else if(t==rt)printf("%d\n",(2<=r)+(1<=r));
                    else printf("%d\n",(3<=r)+(2<=r)+(1<=r));
                }
                else{
                    if(t==s)printf("%d\n",1<=r);
                    else printf("%d\n",(1<=r)+(2<=r));
                }
            }
            else{
                if(s!=rt){
                    if(t==s)printf("%d\n",1<=r);
                    else if(t==rt)printf("%d\n",(2<=r)*2+(1<=r)*2);
                    else printf("%d\n",(3<=r)*2+(2<=r)*4+(1<=r)*3);
                }
                else{
                    if(t==s)printf("%d\n",1<=r);
                    else printf("%d\n",(1<=r)*2+(2<=r)*2);
                }
            }
        }
    }
}
namespace sub2{
    int dep[100005],f[100005][17];
    void dfs(int u,int fa){
        dep[u]=dep[f[u][0]=fa]+1;
        for(int v:con[u])if(v!=fa)dfs(v,u);
    }
    int lca(int x,int y){
        if(dep[x]<dep[y])swap(x,y);
        for(int i=16;~i;i--)if(dep[f[x][i]]>=dep[y])x=f[x][i];
        if(x==y)return y;
        for(int i=16;~i;i--)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
        return f[x][0];
    }
    void solve(){
        dfs(1,0);
        for(int j=1;j<17;j++)for(int i=1;i<=n;i++)f[i][j]=f[f[i][j-1]][j-1];
        scanf("%d",&m);
        while(m--){
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(!ox && !oy)printf("%d\n",s==t);
            else if(ox && oy)printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
            else puts("1");
        }
    }
}
namespace sub3{
    vector<int>p[2005];
    struct node{int d,rk;};
    bool operator <(const node &x,const node &y){
        return x.d!=y.d?x.d>y.d:x.rk<y.rk;
    }
    bool operator >(const node &x,const node &y){
        return x.d!=y.d?x.d<y.d:x.rk>y.rk;
    }
    vector<node>s[2005];
    int rk[2005],cnt[2005],dp[2005];
    void dfs(int u,int fa){
        dp[u]=1;
        for(int v:con[u])if(v!=fa)dfs(v,u),dp[u]=max(dp[u],dp[v]+1);
        p[dp[u]].push_back(u),cnt[dp[u]]++;
    }
    void solve(){
        scanf("%d",&m);
        while(m--){
            int st,t,ox,oy,r;
            scanf("%d%d%d%d%d",&st,&t,&ox,&oy,&r);
            for(int i=1;i<=n+1;i++)s[i].clear(),p[i].clear(),cnt[i]=dp[i]=rk[i]=0;
            dfs(st,0);
            for(int i=n;i;i--)cnt[i]+=cnt[i+1];
            for(int i=1;i<=n;i++){
                for(int u:p[i]){
                    for(int v:con[u])if(dp[v]<dp[u])
                        s[u].push_back({dp[v],rk[v]});
                    sort(s[u].begin(),s[u].end());
                }
                sort(p[i].begin(),p[i].end(),[](int x,int y){
                    int sz=min(s[x].size(),s[y].size());
                    for(int i=0;i<sz;i++){
                        if(s[x][i]<s[y][i])return true;
                        if(s[x][i]>s[y][i])return false;
                    }
                    return s[x].size()>s[y].size();
                });
                int tot=0;
                for(int j=0;j<p[i].size();j++){
                    bool flag=0;
                    if(j && s[p[i][j]].size()==s[p[i][j-1]].size()){
                        flag=1;
                        int sz=s[p[i][j]].size();
                        for(int k=0;k<sz;k++)
                            if(s[p[i][j]][k]>s[p[i][j-1]][k]){flag=0;break;}
                    }
                    if(flag)rk[p[i][j]]=tot;
                    else rk[p[i][j]]=tot=j+1;
                    //cerr<<i<<' '<<p[i][j]<<' '<<s[p[i][j]].size()<<' '<<tot<<' '<<cnt[i+1]<<endl;
                    if(p[i][j]==t){
                        printf("%d\n",rk[t]+cnt[i+1]<=r);
                        goto END;
                    }
                }
            }
            END:;
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&CCFILOVEYOU,&n),c=CCFILOVEYOU;
    for(int i=1,u,v;i<n;i++)
        scanf("%d%d",&u,&v),con[u].push_back(v),con[v].push_back(u);
    if(c==1)sub1::solve();
    else if(c==2)sub2::solve();
    else if(n<=2000)sub3::solve();
}
