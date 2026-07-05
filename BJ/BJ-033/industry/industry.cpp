#include<bits/stdc++.h>
using namespace std;
int n;
vector<int> g[100005];
int s,t,r;
bool os,ot;
int d[100005];
int juhua=0;
int juhuacal(int x,int y){
    if(x==juhua){
        if(y==juhua){
            return 1;
        }else{
            return 2;
        }
    }else{
        if(y==juhua){
            return 2;
        }else{
            if(x==y){
                return 1;
            }else{
                return 3;
            }
        }
    }
    return -999;
}
int deep[100005];
int st[500005][22];
int fdf[100005];
int cntdx=0;
void dfs(int x,int fa,int depth){
    deep[x]=depth;
    int v;
    st[++cntdx][0]=x;
    fdf[x]=cntdx;
    for(int i=0;i<g[x].size();i++){
        v=g[x][i];
        if(v==fa)continue;
        dfs(v,x,depth+1);
        st[++cntdx][0]=x;
    }
    return;
}
inline int lca(int x,int y){
    int xx=fdf[x],yy=fdf[y];
    if(xx>yy)swap(xx,yy);
    int k=yy-xx+1;
    k=floor(log2(k));
    if(deep[st[xx][k]]<deep[st[yy-(1<<k)+1][k]])return st[xx][k];
    return st[yy-(1<<k)+1][k];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int C,T;
    cin>>C;
    cin>>n;
    for(int i=1;i<=n-1;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
        if(++d[u]==n-1)juhua=u;
        if(++d[v]==n-1)juhua=v;
    }
    dfs(1,1,1);
    for(int k=1;k<=20;k++){
        for(int i=1;i+(1<<(k-1))<=cntdx;i++){
            if(deep[st[i][k-1]]>deep[st[i+(1<<(k-1))][k-1]])st[i][k]=st[i+(1<<(k-1))][k-1];
            else st[i][k]=st[i][k-1];
        }
    }
    cin>>T;
    while(T--){
        cin>>s>>t>>os>>ot>>r;
        if(juhua){
            vector<int> xx;
            xx.push_back(s);
            if(os&&s!=t&&s!=juhua&&t!=juhua)xx.push_back(juhua);
            if(os&&s!=t)xx.push_back(t);
            vector<int> yy;
            yy.push_back(t);
            if(ot&&s!=t&&s!=juhua&&t!=juhua)yy.push_back(juhua);
            if(ot&&s!=t)yy.push_back(s);
            int cnt=0;
            for(int i=0;i<xx.size();i++){
                for(int j=0;j<yy.size();j++){
//                    cout<<xx[i]<<" "<<yy[j]<<" : "<<juhuacal(xx[i],yy[j])<<endl;
                    if(juhuacal(xx[i],yy[j])<=r){
                        cnt++;
                    }
                }
            }
            cout<<cnt<<endl;
            continue;
        }
        if(r==1){
            if(os==0&&ot==0){
                if(s==t)cout<<1<<endl;
                else cout<<0<<endl;
                continue;
            }
            if((os^ot)==1){
                cout<<1<<endl;
                continue;
            }
//            cout<<s<<" "<<t<<" "<<lca(s,t)<<endl;
            cout<<(deep[s]+deep[t]-2*deep[lca(s,t)]+1)<<endl;
            continue;
        }
    }
    return 0;
}
