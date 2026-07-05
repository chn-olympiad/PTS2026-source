#include <bits/stdc++.h>
using namespace std;
const int nn=1055;
int tes,n,m,a[nn],b[nn],ans,vs,c[nn],d[nn],num[nn],fl;
bool pd(int l,int r){
    for(int i=1,j=l;i<=m;i++,j++)
        if(c[j]!=b[i])return 0;
    return 1;
}
void dfs(int st,int l,int r){
    if(fl)return;
    if(st==vs+1){
        //cout<<l<<" "<<r<<" "<<c[l]<<" "<<c[r]<<'\n';
        if(pd(l,r)){
            for(int i=1;i<st;i++)num[i]=d[i];
            fl=1;
        }
        return;
    }
    d[st]=1;
    c[r+1]=c[l]^c[l+1];
    dfs(st+1,l+2,r+1);
    d[st]=2;
    c[l-1]=c[r]^c[r-1];
    dfs(st+1,l-1,r-2);
    d[st]=0;
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>tes>>tes;
    while(tes--){
        memset(c,0,sizeof(c));
        ans=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        for(int i=1;i<=n;i++)c[n+i]=a[i];
        //cout<<n<<" "<<m<<'\n';
        if(m==1){
            int vs=0;
            for(int i=1;i<=n;i++)vs^=a[i];
            if(vs!=b[1]){
                cout<<"No\n";
                continue;
            }
            cout<<"Yes\n";
            for(int i=m;i<n;i++)cout<<1;
            cout<<'\n';
            continue;
        }

        if(n-m<=20){
            vs=n-m,fl=0;
            dfs(1,n+1,n+n);
            if(fl==1){
                cout<<"Yes\n";
                for(int i=1;i<=vs;i++)cout<<num[i]<<" ";
                cout<<'\n';
            }else cout<<"No\n";
            continue;
        }
    }
    return 0;
}
