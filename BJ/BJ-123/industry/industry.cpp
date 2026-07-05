#include<bits/stdc++.h>
using namespace std;

#define int long long
const int N=1e5+10;

vector<int>e[N],v1,v2;
int c,n,m,d[N],rt;
int dip[N],fa[N][20],lg[N];
int dl[N],ul[N],ls1[N],ls2[N],up[N][55],dw[N][55];
void dp1(int u,int fa){
    dl[u]=1;
    dw[u][0]=1;
    dip[u]=dip[fa]+1;
    for(auto v:e[u]){
        if(v==fa)continue;
        dp1(v,u);
        for(int i=1;i<=50;i++){
            dw[u][i]+=dw[v][i-1];
        }
        dl[u]=max(dl[u],dl[v]+1);
        if(dl[v]>=dl[ls1[u]]){
            ls2[u]=ls1[u];
            ls1[u]=v;
        }
        else if(dl[v]>=dl[ls2[u]]){
            ls2[u]=v;
        }
    }
}
void dp2(int u,int fa){
    up[u][0]=1;
    for(auto v:e[u]){
        if(v==fa)continue;
        if(v==ls1[u]){
            ul[v]=max(ul[u]+1,dl[ls2[u]]+1+(ls2[u]!=0));
        }
        else ul[v]=max(ul[u]+1,dl[ls1[u]]+2);
        for(int i=1;i<=50;i++){
            up[v][i]+=up[u][i-1];
            if(i>1)up[v][i]+=dw[u][i-1]-dw[v][i-2];
        }
        dp2(v,u);
    }
}
int val(int x,int y){
    if(x==y)return 1;
    if(x==rt||y==rt)return 2;
    return 3;
}
void dfs(int x,int f){
    fa[x][0]=f;
    dip[x]=dip[f]+1;
    for(int i=1;i<20;i++){
        fa[x][i]=fa[fa[x][i-1]][i-1];
    }
    for(auto v:e[x]){
        if(v==f)continue;
        dfs(v,x);
    }
}
void init(){
    for(int j=1;j<20;j++){
        for(int i=1;i<=n;i++){
            fa[i][j]=fa[fa[i][j-1]][j-1];
        }
    }
    for(int i=2;i<=n;i++)lg[i]=lg[i/2]+1;
}
int lca(int x,int y){
    if(dip[x]<dip[y])swap(x,y);
    while(dip[x]!=dip[y]){
        x=fa[x][lg[dip[x]-dip[y]]];
    }
    if(x==y)return x;
    for(int i=19;i>=0;i--){
        if(fa[x][i]!=fa[y][i]){
            x=fa[x][i];
            y=fa[y][i];
        }
    }
    return fa[x][0];
}
int dis(int x,int y){
    int z=lca(x,y);
    return dip[x]+dip[y]-2*dip[z];
}
int get1(int s,int x){
    if(lca(s,x)!=x)return dl[x];
    while(dip[s]!=dip[x]+1){
        s=fa[s][lg[dip[s]-dip[x]-1]];
    }
    return ul[s];
}
int get2(int s,int x,int i){
    if(lca(s,x)!=x)return dw[x][i];
    while(dip[s]!=dip[x]+1){
        s=fa[s][lg[dip[s]-dip[x]-1]];
    }
    return dw[x][i]-dw[s][i-1];
}
bool ch(int s,int x,int y){
    if(x==s)return 0;
    if(y==s)return 1;
    if(x==y)return 0;
    if(get1(s,x)>get1(s,y))return 0;
    if(get1(s,x)<get1(s,y))return 1;
    for(int i=1,a,b;i<=50;i++){
        a=get2(s,x,i);
        b=get2(s,y,i);
        if(a>b){
            return 0;
        }
        if(a<b){
            return 1;
        }
    }
    return 0;
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    if(c==1){
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            d[x]++;
            d[y]++;
        }
        for(int i=1;i<=n;i++){
            if(d[i]>1){
                rt=i;
                break;
            }
        }
        cin>>m;
        int s,t,o1,o2,r,cnt;
        while(m--){
            v1.clear();
            v2.clear();
            cin>>s>>t>>o1>>o2>>r;
            if(s==t){
                cout<<"1\n";
                continue;
            }
            if(o1==0){
                v1.push_back(s);
            }
            else{
                if(t==rt||s==rt){
                    v1.push_back(s);
                    v1.push_back(t);
                }
                else{
                    v1.push_back(s);
                    v1.push_back(t);
                    v1.push_back(rt);
                }
            }
            if(o2==0){
                v2.push_back(t);
            }
            else{
                if(t==rt||s==rt){
                    v2.push_back(s);
                    v2.push_back(t);
                }
                else{
                    v2.push_back(s);
                    v2.push_back(t);
                    v2.push_back(rt);
                }
            }
            cnt=0;
            for(auto x:v1){
                for(auto y:v2){
                    if(val(x,y)<=r)cnt++;
                }
            }
            cout<<cnt<<'\n';
        }
        return 0;
    }
    if(c==2){
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        dfs(1,0);
        init();
        cin>>m;
        int s,t,o1,o2,r;
        while(m--){
            cin>>s>>t>>o1>>o2>>r;
            if(o1&&o2){
                cout<<dis(s,t)+1;
            }
            else cout<<1;
            cout<<'\n';
        }
        return 0;
    }
    if(c<=4){
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        dp1(1,0);
        ul[1]=1;
        dp2(1,0);
        cin>>m;
        int s,t,o1,o2,r;
        while(m--){
            cin>>s>>t>>o1>>o2>>r;
            bool fl=0;
            int ma=0;
            for(auto v:e[s]){
                if(v==t){
                    fl=1;
                }
                ma=max(ma,(dip[v]>dip[s]?dl[v]:ul[v]));
            }
            if(!fl||(dip[t]>dip[s]?dl[t]:ul[t])!=ma){
                cout<<"0\n";
                continue;
            }
            for(auto v:e[s]){
                if((dip[v]>dip[s]?dl[v]:ul[v])==ma){
                    for(int i=1,x,y;i<=50;i++){
                        x=(dip[v]>dip[s]?dw[v][i]:up[v][i]);
                        y=(dip[t]>dip[s]?dw[t][i]:up[t][i]);
                        if(x>y){
                            fl=0;
                            break;
                        }
                        if(x<y){
                            break;
                        }
                    }
                }
                if(!fl)break;
            }
            cout<<(fl?"1\n":"0\n");
        }
        return 0;
    }
    if(c<=11){
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        dp1(1,0);
        ul[1]=1;
        dp2(1,0);
        dfs(1,0);
        init();
        cin>>m;
        int s,t,o1,o2,r,cnt;
        while(m--){
            cin>>s>>t>>o1>>o2>>r;
            cnt=0;
            for(int i=1;i<=n;i++){
                cnt+=ch(s,t,i);
            }
            cout<<(cnt+1<=r?"1\n":"0\n");
        }
        return 0;
    }
    return 0;
}