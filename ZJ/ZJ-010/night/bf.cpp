#include<bits/stdc++.h>
using namespace std;
const int maxn=255;
int N,M,A[maxn],B[maxn],C[maxn*3];
namespace sub1{
    void solve(){
        cin>>N>>M;
        for(int i=1;i<=N;i++) cin>>A[i];
        for(int i=1;i<=M;i++) cin>>B[i];
        for(int s=0;s<1<<(N-M);s++){
            int L=1+maxn,R=N+maxn;
            for(int i=1+maxn;i<=N+maxn;i++) C[i]=A[i-maxn];
            for(int i=0;i<N-M;i++) if(s>>i&1) C[--L]=C[R]^C[R-1],R-=2;else C[++R]=C[L]^C[L+1],L+=2;
            bool flg=1;
            for(int i=L,j=1;i<=R;i++,j++) flg&=(C[i]==B[j]);
            if(flg){
                puts("Yes");
                // for(int i=0;i<N-M;i++) printf("%d ",(s>>i&1)+1);
                // puts("");
                return;
            }
        }
        puts("No");
    }
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int c,T;cin>>c>>T;
    while(T--) {
        sub1::solve();
    }
    return 0;
}