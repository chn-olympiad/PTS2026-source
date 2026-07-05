#include<bits/stdc++.h>
#define N 252
using namespace std;
typedef long long ll;
ll c,t,n,m,a[N],b[N],op[N],tmp[3*N];
bool got;
void dfs(ll x){
    if(got)return;
    if(x>n-m){
        for(ll i=1;i<=n;++i)tmp[n+i]=a[i];
        ll head=n+1,tail=n*2;
        for(ll i=1;i<=n-m;++i){
            if(op[i]==1){
                tmp[++tail]=tmp[head]^tmp[head+1];
                head+=2;
            }else{
                tmp[--head]=tmp[tail]^tmp[tail-1];
                tail-=2;
            }
        }
        for(ll i=head;i<=tail;++i)
            if(tmp[i]!=b[i-head+1])return;
        cout<<"Yes\n";
        for(ll i=1;i<=n-m;++i)cout<<op[i]<<' ';
        cout<<'\n';
        got=1;
        return;
    }
    op[x]=1;
    dfs(x+1);
    op[x]=2;
    dfs(x+1);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        got=0;
        ll xa=0,xb=0,coa=0,cob=0; //countodd
        cin>>n>>m;
        for(ll i=1;i<=n;++i){
            cin>>a[i];
            xa^=a[i];
            if(a[i]%2)++coa;
        }
        for(ll i=1;i<=m;++i){
            cin>>b[i];
            xb^=b[i];
            if(b[i]%2)++cob;
        }
        if(xa!=xb||coa<cob)cout<<"No\n";
        else if(m==1){
            cout<<"Yes\n";
            for(ll i=1;i<n-m;++i)cout<<"1 ";
            cout<<"1\n";
        }else if(n==m){
            bool f=1;
            for(ll i=1;i<=n;++i)
                if(a[i]!=b[i]){
                    cout<<"No\n";
                    f=0;
                    break;
                }
            if(f)cout<<"Yes\n\n";
        }else if(n==m+1){
            bool f=1;
            if(a[n-1]^a[n]==b[1]){
                for(ll i=1;i<n-1;++i)
                    if(a[i]!=b[i+1]){
                        f=0;
                        break;
                    }
                if(f)cout<<"Yes\n2\n";
            }else if(a[1]^a[2]==b[n-1]){
                for(ll i=3;i<=n;++i)
                    if(a[i]!=b[i-1]){
                        f=0;
                        cout<<"No\n";
                        break;
                    }
                if(f)cout<<"Yes\n1\n";
            }else cout<<"No\n";
        }else if(n<=16){
            dfs(1);
            if(!got)cout<<"No\n";
        }
    }
    return 0;
}
