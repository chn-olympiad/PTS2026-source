#include <bits/stdc++.h>
#define int long long
using namespace std;
int c,n,m,s,t,ox,oy,r,sum[100005],fat[100005][20],dep[100005],siz[100005];
vector<int> v[100005];
void init1(int p,int fa){
    sum[p]=sum[fa]+1,fat[p][0]=fa;
    for(int i=0;i<v[p].size();i++){
        if(v[p][i]!=fa)init1(v[p][i],p);
    }
}
void init2(){
    for(int i=1;i<=15;i++){
        for(int j=1;j<=n;j++){
            fat[j][i]=fat[fat[j][i-1]][i-1];
        }
    }
}
int lca(int x,int y){
    if(sum[x]>sum[y])swap(x,y);
    for(int i=15;i>=0;i--){
        if(sum[fat[y][i]]>=sum[x])y=fat[y][i];
    }
    if(x==y)return x;
    for(int i=15;i>=0;i--){
        if(fat[y][i]!=fat[x][i])y=fat[y][i],x=fat[x][i];
    }
    return fat[x][0];
}
void dfs(int p,int fa){
    dep[p]=siz[p]=1;
    for(int i=0;i<v[p].size();i++){
        if(v[p][i]!=fa){
            dfs(v[p][i],p);
            dep[p]=max(dep[p],dep[v[p][i]]+1);
            siz[p]+=siz[v[p][i]];
        }
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>c>>n;
    for(int i=1;i<=n-1;i++){
        int x,y;
        cin>>x>>y;
        v[x].push_back(y),v[y].push_back(x);
    }
    int x;
    for(int i=1;i<=n;i++){
        if(v[i].size()>1){
            x=i;
            break;
        }
    }
    init1(1,0);
    init2();
    cin>>m;
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        if(c==1){
            vector<int> a,b;
            if(s==t||ox==0)a.push_back(s);
            else if(t==x||s==x)a.push_back(s),a.push_back(t);
            else a.push_back(s),a.push_back(x),a.push_back(t);
            if(s==t||oy==0)b.push_back(t);
            else if(t==x||s==x)b.push_back(s),b.push_back(t);
            else b.push_back(s),b.push_back(x),b.push_back(t);
            int ans=0;
            for(int i=0;i<a.size();i++){
                for(int j=0;j<b.size();j++){
                    s=a[i],t=b[j];
                    if(s==x){
                        if(t==s||r>=2)ans++;
                    }
                    else{
                        if(t==s||t==x&&r>=2||r>=3)ans++;
                    }
                }
            }
            cout<<ans<<"\n";
        }
        else if(c==2){
            if(ox==1&&oy==1)cout<<sum[s]+sum[t]-2*sum[lca(s,t)]+1<<"\n";
            else if(ox!=oy||s==t)cout<<1<<"\n";
            else cout<<0<<"\n";
        }
        else if(3<=c&&c<=4){
            if(ox==1&&oy==1){
                int tmp=sum[s]+sum[t]-2*sum[lca(s,t)]+1;
                if(tmp>=2)cout<<2*2+(tmp-2)*3<<"\n";
                else cout<<1<<"\n";
            }
            else if(ox==0&&oy==0){
                if(s==t||fat[s][0]==t||fat[t][0]==s)cout<<1<<"\n";
                else cout<<0<<"\n";
            }
            else{
                if(s!=t)cout<<2<<"\n";
                else cout<<1<<"\n";
            }
        }
        else{
            dfs(s,0);
            int cnt=1;
            for(int i=1;i<=n;i++){
                if(dep[t]<dep[i]||dep[t]==dep[i]&&siz[t]<siz[i])cnt++;
            }
            if(cnt<=r)cout<<1<<"\n";
            else cout<<0<<"\n";
        }
    }
    return 0;
}
