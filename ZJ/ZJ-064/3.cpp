#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
const int N=255;
const int mod=998244353;
const int inf=1e9+7;
int tid,n,m,a[N],b[N],dq[N<<2],hd,tl;
void sol(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    for(int i=1;i<=m;i++) scanf("%d",&b[i]);
    int s1=0,s2=0;
    for(int i=1;i<=n;i++) s1^=a[i];
    for(int i=1;i<=m;i++) s2^=b[i];
    if(s1!=s2){
        puts("No");
        return;
    }
    if(m==1){
        puts("Yes");
        for(int i=1;i<n;i++) printf("%d ",1);
        puts("");
        return;
    }
    for(int i=0;i<(1<<(n-m));i++){
        int hd=N*2,tl=hd+n-1;
        for(int j=1;j<=n;j++) dq[hd+j-1]=a[j];
        for(int j=0;j<n-m;j++){
            if((i>>j)&1){
                hd--,dq[hd]=dq[tl]^dq[tl-1],tl-=2;
            }else{
                tl++,dq[tl]=dq[hd]^dq[hd+1],hd+=2;
            }
        }
        bool bj=0;
        for(int j=1;j<=m;j++) if(dq[hd+j-1]!=b[j]) bj=1;
        if(!bj){
            puts("Yes");
            for(int j=0;j<n-m;j++){
                printf("%d ",((i>>j)&1)+1);
            }
            puts("");
            return;
        } 
    }
    puts("No");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T=1;
    scanf("%d%d",&tid,&T);
    while(T--) sol();
    return 0;
}