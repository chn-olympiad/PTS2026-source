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

const int M=200+10,ha=998244353;

int c,T;
int n,k;
char s[M],t[M];

bool pd_zc(int l){
    For(i,1,l-n+1){
        //bug(s[1])bug(i)bugln(t[i])
        if(s[1]!=t[i])continue;
        int f=1;
        For(j,i+1,i+n-1){
            if(s[j-i+1]!=t[j]){
                f=0;break;
            }
        }
        if(f)return 0;
    }
    return 1;
}

bool cmp(int l,int r){
    For(i,1,min(r-l+1,n)){
        //bug(l)bug(r)bug(t[i])bugln(s[i-l+1])
        if(t[i+l-1]<s[i]){
                //bug(1)
            return 1;
        }
        if(t[i+l-1]>s[i]){
            return 0;
        }
    }
    if(r-l+1<n)return 1;
    return 0;
}

int cnt(int len){
    int ret=0;
    For(l,1,len){
        For(r,l,len){
            if(cmp(l,r)){
                ret++;
            }
        }
    }
    //bug(len)bug(t+1)bugln(ret)
    return ret;
}

void solve(){
    scanf("%lld%lld\n%s\n",&n,&k,s+1);
    if(c<=3){
        int f=1;
        For(len,n,16){
            For(i,0,(1<<len)-1){
                For(j,1,len){
                    if((i>>(j-1))&1)t[j]='1';
                    else t[j]='0';
                }
                //bug(i)
                if(pd_zc(len))continue;
                //For(j,1,len)printf("%c",t[j]);
                //buggln
                if(cnt(len)==k){
                    /*For(l,1,len){
                        For(r,l,len){
                            bug(l)bug(r)bugln(cmp(l,r))
                        }
                    }*/
                    For(j,1,len)putchar(t[j]);
                    putchar('\n');
                    f=0;
                    break;
                }
            }
            if(f==0){
                break;
            }
        }
        if(f)printf("Impossible\n");
    }
    //buggln
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    //n=3;
    //bug(cnt(4))
    scanf("%lld%lld",&c,&T);
    //solve();
    while(T--){
        solve();
    }
    return 0;
}

/*
c1~3
*/
