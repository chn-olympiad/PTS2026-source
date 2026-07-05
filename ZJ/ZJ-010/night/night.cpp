#include<bits/stdc++.h>
using namespace std;
const int maxn=255;
int N,M,A[maxn],B[maxn];
int ans[maxn],Len;
int pre[maxn];
int C[maxn],clen;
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
                for(int i=0;i<N-M;i++) printf("%d ",(s>>i&1)+1);
                puts("");
                return;
            }
        }
        puts("No");
    }
}
void ins(int x){
    if(x>=4){
        C[++clen]=2;
        C[++clen]=2;
        C[++clen]=1;
        ins(x-3);
    }
    else{
        if(x==2) C[++clen]=2;
    }
}
void mk_a(){
    // for(int i=1;i<=Len;i++) printf("%d ",ans[i]);puts("");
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
    for(int i=1;i<=clen;i++) printf("%d ",C[i]^3);puts("");
}
void solve(){
    cin>>N>>M;Len=0;
    for(int i=1;i<=N;i++) cin>>A[i];
    for(int i=1;i<=M;i++) cin>>B[i];
    if(M==1){
        int sum=0;
        for(int i=1;i<=N;i++) sum^=A[i];
        // cerr<<sum<<'\n';
        if(sum==B[1]){
            puts("Yes");
            for(int i=1;i<=N-M;i++) printf("1 ");puts("");
            return;
        }
        else {puts("No");return;}
    }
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
                    j++;i+=x;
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
    mk_a();
}
namespace sub2{
    int pre[maxn];
    int ans[maxn],len;
    int upd(int l,int r){
        while(1){
            if(r>=2) r-=2,l++,ans[++len]=1;
            else if(l>=2) l-=2,r++,ans[++len]=2;
            else break;
        }
        if(l&&r) return -1;
        if(l) return 0;
        return 1;
    }
    void solve(){
        cin>>N>>M;
        for(int i=1;i<=N;i++) cin>>A[i],pre[i]=pre[i-1]^A[i];
        for(int i=1;i<=M;i++) cin>>B[i];
        if(pre[N]!=(B[1]^B[2])){
            puts("No");
            return;
        }
        for(int l=1;l<=N;l++)
        for(int r=l;r<=N;r++)
         if((pre[r]^pre[l-1])==B[1]&&r-l+1!=N){
             len=0;
             int op=upd(l-1,N-r);
             if(op==-1) continue;
             if(!op){
                 int t=upd(0,r-l+1);
                 if(t==-1) continue;
                 if(t) continue;
             }
             else{
                 int t=upd(r-l+1,0);
                 if(t==-1) continue;
                 if(t) continue;
             }
             puts("Yes");
             for(int i=1;i<=len;i++) printf("%d ",ans[i]^3);puts("");
             return;
         }
        for(int l=1;l<=N;l++)
        for(int r=l;r<=N;r++)
         if((pre[r]^pre[l-1])==B[2]&&r-l+1!=N){
             len=0;
             int op=upd(l-1,N-r);
                 if(op==-1) continue;
             if(!op){
                 int t=upd(0,r-l+1);
                 if(t==-1) continue;
                 if(!t) continue;
             }
             else{
                 int t=upd(r-l+1,0);
                 if(t==-1) continue;
                 if(!t) continue;
             }
             puts("Yes");
             for(int i=1;i<=len;i++) printf("%d ",ans[i]^3);puts("");
             return;
         }
            puts("No");
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,T;cin>>c>>T;while(T--) {
        if(c<=2) sub1::solve();
        else if(4<=c&&c<=6) sub2::solve();
        else solve();
    }
    return 0;
}