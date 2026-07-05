#include<bits/stdc++.h>
using namespace std;
const int maxn=255;
int N,M,A[maxn],B[maxn];
int ans[maxn],Len;
void ins(int x,int y){
    if(y>=4){
        ans[++Len]=1;
        ans[++Len]=1;
        ans[++Len]=2;
        ins(x,y-3);
    }
    else{
        if(y==2) ans[++Len]=1;
    }
}
void solve(){
    cin>>N>>M;Len=0;
    for(int i=1;i<=N;i++) cin>>A[i];
    for(int i=1;i<=M;i++) cin>>B[i];
    reverse(A+4,A+1+N);
    reverse(B+4,B+1+N);
    for(int i=4,j=4;i<=N;){
        if(N-i+1==M-j+1){
            for(int x=0;x<=N-i;x++)
             if(A[i+x]!=B[j+x]){puts("No");return;}
            break;
        }
        int val=0;
        for(int x=1;;x++){
            if(i+x-1>N){
                puts("No");
                return;
            }
            val^=A[i+x-1];
            if(x%3==1){
                if(N-i+1-x+1==M-j+1){
                    if(val!=B[j]) {puts("No");return;}
                    else{
                        ins(i,x);
                        j++;i+=x;break;
                    }
                }
            }
            else if(x%3==2){
                if(val==B[j]){
                    ins(i,x);
                    j++;i+=x;
                    break;
                }
            }
        }
    }
    puts("Yes");
    for(int i=1;i<=Len;i++) printf("%d%c",ans[i],i==Len?'\n':' ');
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int c,T;cin>>c>>T;while(T--) solve();
    return 0;
}