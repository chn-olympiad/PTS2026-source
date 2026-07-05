//20260308shengxuanday2 industry tyk
#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
vector<int>e[N];
int c,n,m,s,t,ox,oy,r,x,dep[N],siz[N],f[N],maxson[N];
int jh(){
    //cout<<"jh"<<r<<" "<<x<<" "<<s<<" "<<t<<"\n";
    int res=0;
    if(ox==0&&oy==0){
        //cout<<"0 0\n";
        if(s==x)
            res=1;
        else if(t==x){
            if(r>1)res=1;
        }
        else{
            //cout<<"r"<<r<<"\n";
            if(r>2) res=1;
        }

    }
    else if(ox==1&&oy==0){
        if(s==x)res=2;
        else if(t==x){
            if(r>1)res=2;
            else res=1;
        }
        else{
            if(r>2) res=3;
            else res=2;
        }
    }
    else if(ox==0&&oy==1){
        if(s==x){
            if(r>1)res=2;
            else res=1;
        }
        else if(t==x){
            if(r>2)res=2;
            else if(r>1)res=1;
        }
        else{
            if(r>2) res=3;
            else if(r>1)res=2;
            else res=1;
        }
    }
    else{
        if(s==x||t==x){
            if(r>2)res=4;
            else if(r>1)res=3;
            else res=2;
        }
        else{
            if(r>2) res=9;
            else if(r>1)res=7;
            else res=3;
        }
    }
    return res;
}
void dfs(int x,int fa,int deep){
    siz[x]=1,f[x]=fa;
    dep[x]=deep;
    for(int i=0;i<e[x].size();i++){
        int v=e[x][i];
        if(v!=fa){
            dfs(v,x,deep+1);
            siz[x]+=siz[v];
            maxson[x]=max(maxson[x],siz[v]);
        }
    }
    maxson[x]=max(maxson[x],n-siz[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int tmp1=-1,tmp2=-1;
    cin>>c>>n;
    for(int i=1;i<=n-1;i++){
        int u,v;
        cin>>u>>v;
        e[u].push_back(v),e[v].push_back(u);
        if(i==1)
            tmp1=u,tmp2=v;
        else if(u==tmp1||v==tmp1)
            tmp2=-1;
        else if(u==tmp2||v==tmp2)
            tmp1=-1;
    }
    dfs(1,0,1);
    cin>>m;
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        int ans=0;
        if(n==2){
            if(ox==0&&oy==0){
                if(r>1)
                    ans=1;
            }
            else if(ox+oy==1){
                if(r>1)
                    ans=2;
                else
                    ans=1;
            }
            else{
                if(r>1)
                    ans=4;
                else
                    ans=2;
            }
        }
        else if(s==t){
            ans=1;
        }
        else if(c==1){
            if(tmp1!=-1)
                x=tmp1;
            else
                x=tmp2;
            ans=jh();
        }
        else if(c==2){
            if(ox+oy==1)
                ans=1;
            else if(ox+oy==2)
                ans=dep[s]+dep[t]-1;
        }
        else if(c==3||c==4){
            for(int i=0;i<e[s].size();i++){
                int v=e[s][i],sum=0;
                if(t==v){
                    if(v==f[s])
                        sum=n-siz[s];
                    else
                        sum=siz[v];
                    if(sum==maxson[s]){
                        ans=1;
                        break;
                    }
                }
            }
        }
        else if(ox+oy==0&&r>(n>>1)){
            ans=1;
        }
        else if(ox+oy==2){
            ans=n;
        }
        else if(ox+oy==1&&r>(n>>1)){
            ans=(n>>1);
        }
        cout<<ans<<"\n";
    }
    return 0;
}
/*
1
7
1 2
3 1
4 1
1 5
6 1
7 1
8
1 2 1 1 1
4 4 0 1 1
3 7 0 0 1
3 7 0 0 2
3 7 0 0 3
4 6 1 1 1
4 6 1 1 2
2 5 0 1 2
out:
2
1
0
0
1
3
7
2


*/
