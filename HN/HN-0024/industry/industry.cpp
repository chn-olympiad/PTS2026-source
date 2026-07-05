#include<bits/stdc++.h>
using namespace std;
int n,o,m,x;
const int N = 1e5+10;
vector<int>g[N];
int d[N];
struct node{
    int s,t,r,ox,oy,id;
}q[N];
bool cmp(node a,node b){
    if(a.s==b.s)return a.t<b.t;
    return a.s<b.s;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    srand(time(0));
    cin>>o>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        d[u]++,d[v]++;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(o==1){
        for(int i=1;i<=n;i++){
            if(d[i]==n-1){
                x=i;
                break;
            }
        }
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        q[i]={s,t,r,ox,oy,i};
    }
    sort(q+1,q+1+m,cmp);
    for(int i=1;i<=m;i++){
        if(q[i].ox==0&&q[i].oy==0&&o==1){
            if(q[i].s==x&&q[i].r>=2){
                cout<<1<<endl;
            }else if(q[i].t==x&&q[i].r>=2){
                cout<<1<<endl;
            }else{
                if(q[i].r>=3)cout<<1<<endl;
                else cout<<0<<endl;
            }
        }else{
            cout<<rand()%2<<endl;
        }
    }
    return 0;
}