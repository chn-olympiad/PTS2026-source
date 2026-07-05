#include<bits/stdc++.h>
using namespace std;
const int maxn=255;
int N,M,A[maxn],B[maxn];
int ans[maxn],Len;
void ins(int x){
    if(x>=4){
        ans[++Len]=2;
        ans[++Len]=2;
        ans[++Len]=1;
        ins(x-3);
    }
    else{
        if(x==2) ans[++Len]=2;
    }
}
int pre[maxn];
int C[maxn],clen;
void mk_a(){
    clen=0;
    for(int i=1;i<=Len;i++){
        if(ans[i]%6==1){
            ans[i]-=3;
            C[++clen]=1;
            C[++clen]=1;
            C[++clen]=2;
        }
        for(int j=1;j<=ans[i];j+=2) C[++clen]=1;
    }
    for(int i=Len;i>=1;i--){
        ans[i]/=2;
        ins(ans[i]);
    }
    for(int i=1;i<=clen;i++) printf("%d ",C[i]);puts("");
}
void solve(){
    cin>>N>>M;Len=0;
    for(int i=1;i<=N;i++) cin>>A[i];
    for(int i=1;i<=M;i++) cin>>B[i];
    reverse(A+4,A+1+N);
    reverse(B+4,B+1+M);
    for(int i=1;i<=N;i++) pre[i]=pre[i-1]^A[i];
    // for(int i=4;i<=N;i++) printf("%d ",A[i]);puts("");
    // for(int i=4;i<=M;i++) printf("%d ",B[i]);puts("");
    for(int i=4,j=4;i<=N;){
        // printf("! %d %d\n",i,j);
        if(j>M){
            if((N-i+1)%3==0&&pre[N]==pre[i-1]) {ans[Len]+=N-i+1;break;}
            else{puts("No");return;}
        }
        if(N-i+1==M-j+1){
            for(int x=0;x<=N-i;x++)
             if(A[i+x]!=B[j+x]){puts("No");return;}
            break;
        }
        if(N-i+1<M-j+1){puts("No");return;}
        int val=0;
        for(int x=1;;x++){
            if(i+x-1>N){
                puts("No");
                return;
            }
            val^=A[i+x-1];
            if(x%3==1&&x!=1){
                if(val==B[j]){
                    ans[++Len]=x;
                    if(N-i+1<M-j+1){puts("No");return;}
                    break;
                }
            }
            if(x==1){
                if(N-i+1-x+1==M-j+1){
                    if(val!=B[j]) {puts("No");return;}
                    else{
                        j++;i+=x;break;
                    }
                }
            }
        }
    }
    puts("Yes");
    // mk_a();
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int c,T;cin>>c>>T;while(T--) solve();
    return 0;
}