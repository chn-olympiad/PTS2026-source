#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fo(i,a,b) for(int i=a;i<=b;i++)
#define re(i,a,b) for(int i=a;i>=b;i--) 
const int N=210;
int c,n,k,a[N],b[N];
string s;
int check(int l,int r){
    if(r-l+1==n){
        int fl=1;
        fo(i,1,n){
            if(a[i]!=b[l+i-1]){
                fl=0;
            }
        }
        if(fl){
            return 2;
        }
    }
    fo(i,l,r){
        if(i-l+1==n+1)continue;
        if(a[i-l+1]<b[i])return 0;
        if(a[i-l+1]>b[i])return 1;
    }
    return (r-l+1<n);
}
void solve(){
    cin>>n>>k>>s;
    s=' '+s;
    fo(i,1,n){
        a[i]=s[i]-'0';
    }
    if(c<=3){
        s=' '+s;
        fo(len,n,15){
            fo(x,0,(1<<len)-1){
                fo(i,1,len){
                    b[i]=(x>>(i-1))&1;
                }
                int cnt=0,fl=0;
                fo(l,1,len){
                    fo(r,l,len){
                        int ss=check(l,r);
                        if(ss==2){
                            fl=1;
                        }else{
                            cnt+=ss;
                        }
                    }
                }
                if(cnt==k&&fl){
                    fo(i,1,len){
                        cout<<b[i];
                    }
                    cout<<'\n';
                    return;
                }
                /*
                if(len==6&&x==12||len==6&&x==14){
                    cout<<' ';
                    fo(i,1,len){
                        cout<<b[i];
                    }
                    cout<<'\n';
                    cout<<' '<<cnt<<'\n';
                }
                */
            }
        }
        cout<<"Impossible\n";
        return;
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int t;
    cin>>c>>t;
    while(t--)solve();
    return 0;
}