#include<bits/stdc++.h>
#define int long long
#define For(i,a,b) for(int i=a;i<=b;i++)
#define Fol(i,a,b) for(int i=b;i>=a;i--)
#define eb emplace_back
#define pb push_back
#define PII pair<int,int>
#define bug(a) cout<<" ( "<<#a<<" : "<<a<<" ) ";
#define bugln(a) cout<<" ( "<<#a<<" : "<<a<<" )\n";
#define bugg cout<<" --Debug ";
#define buggln cout<<" --Debug\n";
using namespace std;

const int M=250+10,ha=998244353;

int C,T;
int n,m;
int a[M],b[M],c[M*3],l,r,ans[M],idx;

void solve(){
    scanf("%lld%lld",&n,&m);
    For(i,1,n)scanf("%lld",&a[i]);
    For(i,1,m)scanf("%lld",&b[i]);
    if(C<=2){
        int ff=1;
        For(i,0,(1<<(n-m))-1){
            l=261,r=260+n,idx=0;
            For(j,1,n)c[j+260]=a[j];
            For(j,1,n-m){
                if((i>>(j-1))&1){//cz1
                    ans[++idx]=1;
                    c[++r]=c[l]^c[l+1];
                    l+=2;
                }else{//cz2
                    ans[++idx]=2;
                    c[--l]=c[r]^c[r-1];
                    r-=2;
                }
            }
            int f=1;
            For(j,1,m){
                if(b[j]!=c[j+l-1]){
                    f=0;
                    break;
                }
            }
            if(f){
                printf("Yes\n");
                For(j,1,idx){
                    printf("%lld ",ans[j]);
                }
                ff=0;
                printf("\n");
                break;
            }
        }
        if(ff)printf("No\n");
    }
    if(C==3){
        For(i,1,n){
            a[i]^=a[i-1];
        }
        if(a[n]==b[1]){
            printf("Yes\n");
            For(i,2,n){
                printf("1 ");
            }
            printf("\n");
        }else{
            printf("No\n");
        }
    }
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%lld%lld",&C,&T);
    while(T--){
        solve();
    }
    return 0;
}

/*
c1~3
*/
