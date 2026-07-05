#include <bits/stdc++.h>
using namespace std;
const int N=1e5+10;
vector<int>q[N];
int a[10],b[10],k;
int f(int x,int y){
    if(x==k){
        if(y==k) return 1;
        else return 2;
    }
    else{
        if(y==k) return 2;
        if(y==x) return 1;
        return 3;
    }
}
void dfs(int u,int F){
    for(int i=0;i<q[u].size();i++){
        int v=q[u][i];
        if(v==F){
            continue;
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    cin>>c;
    int n;
    cin>>n;
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        q[x].push_back(y);
        q[y].push_back(x);
        if(q[x].size()>1) k=x;
        if(q[y].size()>1) k=y;
    }
   // cout<<k<<endl;
    int Q;
    cin>>Q;
    while(Q--){
       // cout<<"Q = "<<100000-Q<<endl;
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        //cout<<s<<" "<<t<<" "<<ox<<" "<<oy<<" "<<r<<endl;
        if(c==1){
            int tot1=0,tot2=0;
            if(ox==0){
                tot1=1;
                a[1]=s;
            }
            if(oy==0){
                tot2=1;
                b[1]=t;
            }
            if(ox==1){
                tot1=3;
                a[1]=s;
                a[2]=t;
                a[3]=k;
                sort(a+1,a+3+1);
                tot1=unique(a+1,a+3+1)-a-1;
            }
            if(oy==1){
                tot2=3;
                b[1]=s;
                b[2]=t;
                b[3]=k;
                sort(b+1,b+3+1);
                tot2=unique(b+1,b+3+1)-b-1;
            }
            int ans=0;
            for(int i=1;i<=tot1;i++){
                for(int j=1;j<=tot2;j++){
                  //  cout<<a[i]<<" "<<b[j]<<" "<<f(a[i],b[j])<<endl;
                    ans+=(f(a[i],b[j])<=r);
                }
            }
            cout<<ans<<endl;
        }
        
    }
    return 0;
}
