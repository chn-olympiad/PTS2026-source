#include<bits/stdc++.h>
#define int long long
#define i1 __int128
using namespace std;
const int N=1e5+5;
int T,n,tr[N];
int lb(int x){return x&-x;}
void update(int k,int x){
    while(k<=n) tr[k]+=x,k+=lb(k);
}
int query(int k){
    int s=0;
    while(k) s+=tr[k],k-=lb(k);
    return s;
}
int find(int k){
    int l=1,r=n,mid;
    while(l<=r){
        mid=(l+r)>>1;
        query(mid)>=k?r=mid-1:l=mid+1;
    }
    return l;
}
signed main(){
    //freopen(".in","r",stdin);
    freopen("perm.in","w",stdout);
    srand(time(NULL));
    cin>>T>>n;
    cout<<"0 "<<T<<'\n';
    while(T--){
        cout<<n<<'\n';
        for(int i=1;i<=n;i++) update(i,1);
        for(int i=n;i>=1;i--){
            int x=find(rand()%i+1)-1;
            cout<<x<<' ';
            update(x+1,-1);
        }
        cout<<'\n';
    }
    return 0;
}