#include<bits/stdc++.h>
using namespace std;
const int N=200,K=3000,inf=1e9;
int n,k;
char s[N+5];
namespace sub1{
    void sol(){
        for(int len=n;len<=15;len++){
            for(int t=0;t<(1<<len);t++){
                int res=0,cx=0;
                for(int i=0;i<len;i++){
                    for(int j=i;j<len;j++){
                        if(s[j-i+1]-'0'<(t>>j&1))break;
                        if(s[j-i+1]-'0'>(t>>j&1)){res+=len-j;break;}
                        res++;
                        if(j-i+1==n){res--;cx=1;break;}
                    }
                }
                if(res==k&&cx){
                    for(int i=0;i<len;i++)cout<<(t>>i&1);
                    cout<<'\n';
                    return;
                }
            }
        }
        cout<<"Impossible\n";
    }
}
namespace sub2{
    int f[K+5][2],pr[K+5][2][2];
    void output(int k,int op){
        if(pr[k][op][0]==0){
            for(int j=2;j<=f[k][op];j++)cout<<'0';
            return;
        }
        output(pr[k][op][0],pr[k][op][1]);
        cout<<'1';
        for(int j=1;j<=f[k][op]-f[pr[k][op][0]][pr[k][op][1]]-1;j++)cout<<'0';
    }
    void sol(){
        f[0][0]=0;f[0][1]=inf;for(int i=1;i<=k;i++)f[i][0]=f[i][1]=inf;
        for(int i=1;i<=max(n,k);i++){
            long long vl=(i<n?1ll*i*(i+1):1ll*(2*i-n+2)*(n-1));
            vl>>=1;
            for(int j=0;j+vl<=k;j++){
                for(int op=0;op<=1;op++)
                    if(f[j+vl][op|(i>=n)]>f[j][op]+(i+1)){
                        f[j+vl][op|(i>=n)]=f[j][op]+(i+1);
                        pr[j+vl][op|(i>=n)][0]=j;
                        pr[j+vl][op|(i>=n)][1]=op;
                    }
            }
        }
        if(f[k][1]>=inf)cout<<"Impossible\n";
        else output(k,1),cout<<'\n';
    }
}
void tmain(int c){
    cin>>n>>k;
    cin>>(char(&)[N+5])(*(s+1));
    if(c<=3)sub1::sol();
    else if(c<=6)sub2::sol();
    else sub1::sol();
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // double clc=clock();
    int c,t;
    cin>>c>>t;
    while(t--)tmain(c);
    // cerr<<(clock()-clc)/CLOCKS_PER_SEC;
}