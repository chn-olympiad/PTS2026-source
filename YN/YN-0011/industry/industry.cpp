#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+10;
int n,m,x;
vector<int>g[maxn];
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;scanf("%d",&c);
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
        if(g[u].size()>1)x=u;
        if(g[v].size()>1)x=v;
    }
    scanf("%d",&m);
    while(m--){
        int s,t,opx,opy,r,ans=0,L;
        scanf("%d%d%d%d%d",&s,&t,&opx,&opy,&r);
        if(s==t)L=0;
        else if(s==x||t==x)L=1;
        else L=2;
        if(L==0&&r>=1)ans=1;
        else if(opx==0&&opy==0){
                if(r>=L+1)ans=1;
        }
        else if(opx==0&&opy==1){
            if(L==1)ans+=min(r,2);
            else ans+=min(r,3);
        }
        else if(opx==1&&opy==0){
            if(L==1)ans+=min(r,2);
            else ans+=min(r,3);
        }
        else{
            if(L==1)ans+=2*min(r,2);
            else{
                if(r==1)ans+=3;
                else if(r==2)ans+=7;
                else if(r>=3)ans+=9;
            }
        }
        cout<<ans<<"\n";
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
