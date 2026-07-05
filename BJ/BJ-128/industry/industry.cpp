#include<bits/stdc++.h>
using namespace std;
int a[10],b[10],id1,id2;
struct node{
    int id;
    string s;
}rr[100005];
bool cmp(node A,node B){
    return A.s>B.s;
}
vector<int> adj[100005];
void dfs(int cur,int fa){
    string s="";
    for(int i=0;i<adj[cur].size();i++){
        if(adj[cur][i]==fa) continue;
        dfs(adj[cur][i],cur);
        s+=rr[adj[cur][i]].s;
        s+=char(adj[cur][i]+'0');
    }
    sort(s.begin(),s.end(),greater<char>() );
    rr[cur].id=cur;
    rr[cur].s=s;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int C,n,u,v,m,s,t,ox,oy,r;
    cin>>C;
    cin>>n;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    if(C==1){
        int root;
        for(int i=1;i<=n;i++){
            if(adj[i].size()==n-1) root=i;
        }
        cin>>m;
        while(m--){
            cin>>s>>t>>ox>>oy>>r;
            id1=id2=0;
            if(ox==0){
                a[++id1]=s;
            }
            else{
                if(s==t) a[++id1]=s;
                else if(s==root){
                    a[++id1]=root;
                    a[++id1]=t;
                }
                else if(t==root){
                    a[++id1]=s;
                    a[++id1]=root;
                }
                else{
                    a[++id1]=s;
                    a[++id1]=root;
                    a[++id1]=t;
                }
            }
            if(oy==0){
                b[++id2]=t;
            }
            else{
                if(s==t) b[++id2]=s;
                else if(s==root){
                    b[++id2]=root;
                    b[++id2]=t;
                }
                else if(t==root){
                    b[++id2]=s;
                    b[++id2]=root;
                }
                else{
                    b[++id2]=s;
                    b[++id2]=root;
                    b[++id2]=t;
                }
            }
            int ans=0;
            for(int i=1;i<=id1;i++){
                for(int j=1;j<=id2;j++){
                    int rank;
                    if(a[i]==root){
                        if(b[j]==root) rank=1;
                        else rank=2;
                    }
                    else{
                        if(b[j]==a[i]) rank=1;
                        else if(b[j]==root) rank=2;
                        else rank=3;
                    }
                    if(rank<=r) ans++;
                }
            }
            cout<<ans<<endl;
        }
        return 0;
    }
    cin>>m;
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        dfs(s,0);
        sort(rr+1,rr+n+1,cmp);
        int tmp;
        for(int i=1;i<=n;i++){
            if(rr[i].s==rr[t].s){
                tmp=i;
                break;
            }
        }
        if(tmp<=r) cout<<1<<endl;
        else cout<<0<<endl;
    }
    return 0;
}
