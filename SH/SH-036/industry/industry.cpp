#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
const int M=20+2;
int cc;
int n;
vector<int>G[N];
int deep[N],fath[N][M];
void dfs(int now,int fa){
    fath[now][0]=fa;
    for(int i=1;i<=20;i++){
        fath[now][i]=fath[fath[now][i-1]][i-1];
    }
    deep[now]=deep[fa]+1;
    for(int x:G[now]){
        if(x==fa)   continue;
        dfs(x,now);
    }
}
int lca(int x,int y){
    if(deep[x]<deep[y]) swap(x,y);
    for(int i=20;i>=0;i--){
        if(deep[fath[x][i]]>=deep[y]){
            x=fath[x][i];
        }
    }
    if(x==y)    return x;
    for(int i=20;i>=0;i--){
        if(fath[x][i]!=fath[y][i]){
            x=fath[x][i];
            y=fath[y][i];
        }
    }
    return fath[x][0];
}
int m;
int b[N],c[N],cnt;
vector<int>S[N];
vector<int>L[N];
int flagt;
bool cmp(int a,int b){
    return c[a]>c[b];
}
void dfs2(int now,int fa){
    S[now].push_back(now);
    for(int x:G[now]){
        if(x==fa)   continue;
        dfs2(x,now);
        for(int xx:S[x]){
            S[now].push_back(xx);
        }
    }
    sort(S[now].begin(),S[now].end(),cmp);
    b[++cnt]=now;
    c[now]=cnt;
    L[cnt].push_back(now);
    int flagg=cnt,flags=0;
    for(int i=cnt-1;i>=1;i--){
        flagg=i+1;
        int flag=0;
        for(int i=0;i<min(S[b[i]].size(),S[now].size());i++){
            if(c[S[b[i]][i]]>c[S[now][i]]){
                flag=1;
                break;
            }
        }
        if(flag==1){
            continue;
        }
        if(S[b[i]].size()<S[now].size())    flag=1;
        else if(S[b[i]].size()>S[now].size())   flag=-1;
        if(flag==-1) continue;
        if(flag==1) break;
        flags=1;
        L[i].push_back(now);
        c[now]=i;
        cnt--;
        L[cnt+1].clear();
        break;
    }
    if(flags)   return;
    for(int i=cnt-1;i>=flagg;i--){
        c[b[i]]=i+1;
        c[b[i+1]]=i;
        swap(b[i],b[i+1]);
        swap(L[i],L[i+1]);
        for(int x:L[i]){
            c[x]=i;
        }
        for(int x:L[i+1]){
            c[x]=i+1;
        }
    }
}
int flagt2;
int ask(int x,int y){
    if(x==y)  return 1;
    if(x==flagt2){
        if(flagt==1)    return 0;
        else    return 1;
    }
    return 0;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>cc;
    cin>>n;
    int u,v;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    if(cc==2){
        dfs(1,0);
        cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,x1,x2,r;
            cin>>s>>t>>x1>>x2>>r;
            if(x1==0 && x2==0){
                if(s==t){
                    cout<<1<<"\n";
                }
                else{
                    cout<<0<<"\n";
                }
            }
            else if(x1==0 || x2==0){
                cout<<1<<"\n";
            }
            else{
                int x=lca(s,t);
                cout<<deep[s]+deep[t]-2*deep[x]+1<<"\n";
            }
        }
        return 0;
    }
    if(cc==1){
        cin>>m;
        int flag=0;
        for(int i=1;i<=n;i++){
            if(G[i].size()==n-1){
                flag=i;
                break;
            }
        }
        flagt2=flag;
        for(int i=1;i<=m;i++){
            int s,t,x1,x2,r;
            cin>>s>>t>>x1>>x2>>r;
            flagt=r;
            int ans=0;
            if(x1==0 && x2==0){
                ans+=ask(s,t);
            }
            else if(x1==0 && x2!=0){
                if(s!=flag && t!=flag){
                    ans+=ask(s,s);
                    ans+=ask(s,t);
                    ans+=ask(s,flag);
                }
                if(t==flag){
                    ans+=ask(s,s);
                    ans+=ask(s,flag);
                }
                if(s==flag){
                    ans+=ask(s,flag);
                    ans+=ask(s,t);
                }
            }
            else if(x1!=0 && x2==0){
                if(s!=flag && t!=flag){
                    ans+=ask(s,t);
                    ans+=ask(t,t);
                    ans+=ask(flag,t);
                }
                if(t==flag){
                    ans+=ask(s,t);
                    ans+=ask(flag,t);
                }
                if(s==flag){
                    ans+=ask(t,t);
                    ans+=ask(flag,t);
                }
            }
            else{
                if(s!=flag && t!=flag){
                    ans+=ask(s,t);
                    ans+=ask(t,t);
                    ans+=ask(flag,t);
                    ans+=ask(s,flag);
                    ans+=ask(s,s);
                    ans+=ask(t,s);
                    ans+=ask(t,flag);
                    ans+=ask(flag,s);
                    ans+=ask(flag,flag);
                }
                if(t==flag){
                    ans+=ask(s,flag);
                    ans+=ask(s,s);
                    ans+=ask(flag,flag);
                    ans+=ask(flag,s);
                }
                if(s==flag){
                    ans+=ask(t,t);
                    ans+=ask(flag,t);
                    ans+=ask(t,flag);
                    ans+=ask(flag,flag);
                }
            }
            cout<<ans<<"\n";
        }
        return 0;
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        int s,t,x1,x2,r;
        cin>>s>>t>>x1>>x2>>r;
        flagt=t;
        dfs2(s,0);
        int tot=0;
        for(int i=cnt;i>c[t];i--){
            tot+=L[i].size();
        }
        if(tot+1<=r){
            cout<<1<<"\n";
        }
        else{
            cout<<0<<"\n";
        }
        for(int i=1;i<=cnt;i++){
            L[i].clear();
            b[i]=c[i]=0;
        }
        for(int i=1;i<=n;i++){
            S[i].clear();
            L[i].clear();
        }
        cnt=0;
    }
}
