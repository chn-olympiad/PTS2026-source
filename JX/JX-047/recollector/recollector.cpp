#include<bits/stdc++.h>
using namespace std;
typedef long long lk;
const int N=5e3+10,M=998244353;
lk idx,d[N*N],k[N*N],ne[N*N],zz[N];
lk n,c,t;
void add(int x,int y){
    ne[++idx]=k[x];
    k[x]=idx;
    d[idx]=y;
}
int main(){
freopen("recollector.in","r",stdin);
freopen("recollector.out","w",stdout);
scanf("%lld %lld",&c,&t);
    while(t--){
    scanf("%lld",&n);
    int r=0;
   // cout<<n<<endl;
    for(int i=1;i<n;i++){
        int x,y;
        scanf("%d %d",&x,&y);
        add(x,y);
       // cout<<x<<" "<<y<<" "<<i<<endl;
        if(x!=i || y!=(i+1)) r=1;
        }
        if(r==0){
            cout<<0<<endl;
        }
    }
    return 0;
}
