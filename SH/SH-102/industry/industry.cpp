#include<bits/stdc++.h>
using namespace std;
int c,n,a1,a2,m,a3,a4,a5,now;
pair<int,int>in[100010];
int ans[100010];
vector<int>que[100010];
vector<int>g[100010];
string s[2010];
int siz[100010],son[100010],f[100010],dep[100010],top[100010];
bool cmp(int x,int y){
    for(int i=0;i<min((int)s[x].size(),(int)s[y].size());i++){
        if(s[x][i]==s[y][i]) continue;
        return s[x][i]>s[y][i];
    }
    return (int)s[x].size()>(int)s[y].size();
}
bool cmp2(int x,int y){
    for(int i=0;i<min((int)s[x].size(),(int)s[y].size());i++){
        if(s[x][i]==s[y][i]) continue;
        return s[x][i]>s[y][i];
    }
    if((int)s[x].size()==(int)s[y].size()) return 0;
    return (int)s[x].size()>(int)s[y].size();
}
void dfs(int x,int fa){
    //cerr<<x<<" "<<fa<<" "<<now<<'\n';
    for(int y:g[x]){
        if(y==fa) continue;
        dfs(y,x);
    }
    s[x]=")";
    sort(g[x].begin(),g[x].end(),cmp);
    for(int y:g[x]){
        if(y==fa) continue;
        s[x]+=s[y];
    }
    s[x]+='(';
    //cerr<<x<<" "<<s[x]<<'\n';
    //cerr<<now<<" "<<x<<" "<<s[now][x].size()<<'\n';
}
void dfs2(int x,int fa){
    siz[x]=1;
    dep[x]=dep[fa]+1;
    f[x]=fa;
    for(int y:g[x]){
        if(y==fa) continue;
        dfs2(y,x);
        if(siz[y]>siz[son[x]]) son[x]=y;
    }
}
void dfs3(int x,int fa,int tp){
    top[x]=tp;
    if(son[x]) dfs3(son[x],x,tp);
    for(int y:g[x]){
        if(y==fa||y==son[x]) continue;
        dfs3(y,x,y);
    }
}
int lca(int x,int y){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        x=f[top[x]];
    }
    if(dep[x]<dep[y]) swap(x,y);
    return y;
}
//43062 15246 1 1 2
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        cin>>a1>>a2;
        g[a1].push_back(a2);
        g[a2].push_back(a1);
    }
    // for(int i=1;i<=n;i++){
    //     if(g[i].size()==n-1){
    //         cerr<<i<<'\n';
    //     }
    // }
    if(c==1){
        dfs2(1,0);
        dfs3(1,0,1);
        cin>>m;
        while(m--){
            cin>>a1>>a2>>a3>>a4>>a5;
            if(g[a1].size()==n-1){
                if(a3==0&&a4==0){
                    int cnt;
                    if(g[a2].size()==n-1){
                        cnt=1;
                    }else{
                        cnt=2;
                    }
                    cout<<(cnt<=a5)<<'\n';
                }
                if(a3==0&&a4==1){
                    if(g[a2].size()==n-1||a5==1){
                        cout<<"1\n";
                    }else{
                        cout<<"2\n";
                    }
                }
                if(a3==1&&a4==0){
                    if(g[a2].size()==n-1||a5==1){
                        cout<<"1\n";
                    }else{
                        cout<<"2\n";
                    }
                }
                if(a3==1&&a4==1){
                    if(a1==a2){
                        cout<<"1\n";
                    }else{
                        if(a5==1) cout<<"2\n";
                        else cout<<"4\n";
                    }
                }
            }else{
                int cnt=0;
                if(a5>2){
                    if(a3==0&&a4==0) cout<<"1\n";
                    else if(a3==1&&a4==1) cout<<(dep[a1]+dep[a2]-dep[lca(a1,a2)]*2+1)*(dep[a1]+dep[a2]-dep[lca(a1,a2)]*2+1)<<'\n';
                    else cout<<dep[a1]+dep[a2]-dep[lca(a1,a2)]*2+1<<'\n';
                    continue;
                }
                if(a3==0&&a4==0){
                    cnt+=(a1==a2);
                }
                else if(a3==1&&a4==1){
                    cnt+=dep[a1]+dep[a2]-dep[lca(a1,a2)]*2+1;
                }else{
                    cnt++;
                }
                if(a5==1){
                    cout<<cnt<<'\n';
                    continue;
                }
                if(a3==0&&a4==0) cnt+=(g[a2].size()==n-1);
                else if(a3==1&&a4==1){
                    if(g[a2].size()==n-1) cnt+=2;
                    else if(a1!=a2) cnt+=4;
                }else{
                    if(a1!=a2)cnt++;
                }
                cout<<cnt<<'\n';
            }
        }
        return 0;
    }
    if(c==2){
        dfs2(1,0);
        dfs3(1,0,1);
        cin>>m;
        while(m--){
            cin>>a1>>a2>>a3>>a4>>a5;
            if(a3==0&&a4==0){
                cout<<(a1==a2)<<'\n';
            }else if(a3+a4==1){
                cout<<"1\n";
            }else{
                cout<<dep[a1]+dep[a2]-dep[lca(a1,a2)]*2+1<<'\n';
            }
        }
        return 0;
    }
    if(c>=5&&c<=8){
        cin>>m;
        for(int i=1;i<=m;i++){
            cin>>a1>>a2>>a3>>a4>>a5;
            que[a1].push_back(i);
            in[i]={a2,a5};
        }
        for(int i=1;i<=n;i++){
            //cerr<<i<<'\n';
            now=i;
            dfs(i,0);
            for(int j:que[i]){
                int cnt=0;
                for(int x=1;x<=n;x++){
                    //cerr<<x<<" "<<in[j].first<<" "<<cmp2(x,in[j].first)<<'\n';
                    if(cmp2(x,in[j].first)) cnt++;
                }
                //cerr<<cnt<<'\n';
                ans[j]=(cnt+1<=in[j].second);
            }
        }
        for(int i=1;i<=m;i++) cout<<ans[i]<<'\n';
        return 0;
    }
}