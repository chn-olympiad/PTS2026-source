#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,m,rt;
int num,road[N];
vector<int> g[N];
int solve1(int x,int y,int r){
    if(x==rt){
        if(y==rt) return 1;
        else if(r==1) return 0;
        else return 1;
    }
    else if(y==rt){
        if(r==1) return 0;
        else return 1;
    }
    else if(y==x) return 1;
    else{
        if(r<=2) return 0;
        else return 1;
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    for(int i=1;i<=n;i++) if(g[i].size()!=1) rt=i;
    cin>>m;
    while(m--){
        int s,t,x,y,r,ans=0;
        cin>>s>>t>>x>>y>>r;
        if(c==1){
            road[1]=s,road[2]=t;num=2;
            if(s!=rt&&t!=rt) road[3]=rt,num=3;
            if(s==t) num=1;
            if(x==1&&y==1){
                for(int i=1;i<=num;i++)
                    for(int j=1;j<=num;j++) ans+=solve1(road[i],road[j],r);
            }
            else if(x==0&&y==1) for(int i=1;i<=num;i++) ans+=solve1(s,road[i],r);
            else if(x==1&&y==0) for(int i=1;i<=num;i++) ans+=solve1(road[i],t,r);
            else ans+=solve1(s,t,r);
            cout<<ans<<"\n";
        }
    }
    return 0;
}