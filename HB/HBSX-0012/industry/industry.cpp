#include<bits/stdc++.h>
using namespace std;
//#define int long long
typedef long long ll;
const int N=2e3+10;
const int M=1e5+10;
int read(){
    char c=getchar();
    int num=0,flag=1;
    while(c<'0'||c>'9'){
        if(c=='-')flag=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        num=(num<<1)+(num<<3)+(c^48);
        c=getchar();
    }
    return flag*num;
}
struct node{
    vector<int> mv;
    bool flag;
}a[N][N];
bool cmp1(int x,int y){
    return x>y;
}
void init(node &x){
    if(x.flag)return;
    sort(x.mv.begin(),x.mv.end(),cmp1);
    x.flag=true;
    return;
}
int cmp(node x,node y){
    init(x);init(y);
    for(int i=0;i<min(x.mv.size(),y.mv.size());i++){
        if(x.mv[i]>y.mv[i])return 2;
        if(x.mv[i]<y.mv[i])return 0;
    }
    if(x.mv.size()==y.mv.size())return 1;
    if(x.mv.size()>y.mv.size())return 2;
    return 0;
}
int c,n,m;
vector<int> e[N];
node dfs(int u,int fa,int rt){
    vector<int> tot,tt;
    for(auto v:e[u]){
        if(v==fa)continue;
        vector<int> base=dfs(v,u,rt).mv;
        for(auto x:base)tot.push_back(x+1);
        for(auto x:base)tt.push_back(x);
    }
    if(tot.size()==0)tot.push_back(1);
    a[rt][u]=node{tot};
    for(auto x:tt)tot.push_back(x);
    return node{tot};
}
int f[N][N];
void work(){
    n=read();
    for(int i=1;i<n;i++){
        int u,v;
        u=read();v=read();
        e[u].push_back(v);
        e[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        dfs(i,i,i);
    }
    m=read();
    for(int i=1;i<=m;i++){
        int s,t,o1,o2,r;
        s=read();t=read();o1=read();o2=read();r=read();
        if(!o1&&!o2){
            int cnt=1;
            for(int j=1;j<=n;j++){
                if(cmp(a[s][j],a[s][t])==2){
                    cnt++;
                }
            }
            if(cnt<=r)cout<<"1\n";
            else cout<<"0\n";
        }
    }
}
int d[M];
void spe(){
    n=read();
    for(int i=1;i<n;i++){
        int u,v;
        u=read();v=read();
        d[u]++;
        d[v]++;
    }
    int rt=0;
    for(int i=1;i<=n;i++)if(d[i]>=2)rt=i;
    m=read();
    for(int i=1;i<=m;i++){
        int s,t,o1,o2,r;
        s=read();t=read();o1=read();o2=read();r=read();
        vector<int> rrt,xx;
        if(s==rt||t==rt){
            if(s==t){
                if(r>=1)cout<<"1\n";
                else cout<<"0\n";
            }
            else{
                if(!o1)rrt.push_back(s==rt?1:2);
                if(o1){
                    rrt.push_back(1);
                    rrt.push_back(2);
                }
                if(!o2)xx.push_back(t==rt?1:2);
                if(o2){
                    xx.push_back(1);
                    xx.push_back(2);
                }
                int cnt=0;
                for(auto x:rrt){
                    for(auto y:xx){
                        if(x==y)cnt+=(r>=1);
                        else cnt+=(r>=2);
                    }
                }
                cout<<cnt<<'\n';
            }
        }
        else{
            if(s==t){
                if(r>=1)cout<<"1\n";
                else cout<<"0\n";
            }
            else{
                if(!o1&&!o2){
                    if(r>=3)cout<<"1\n";
                    else cout<<"0\n";
                }
                else if((o1+o2)==1){
                    if(r>=3){
                        cout<<"3\n";
                        continue;
                    }
                    if(r==2){
                        cout<<"2\n";
                        continue;
                    }
                    if(r==1){
                        cout<<"1\n";
                        continue;
                    }
                    cout<<"0\n";
                    continue;
                }
                else{
                    if(r>=3){
                        cout<<"9\n";
                        continue;
                    }
                    if(r==2){
                        cout<<"7\n";
                        continue;
                    }
                    if(r==1){
                        cout<<"3\n";
                        continue;
                    }
                    cout<<"0\n";
                    continue;
                }
            }
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;
    if(c==1){
        spe();
        return 0;
    }
    work();
    return 0;
}
