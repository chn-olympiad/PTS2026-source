#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
#define pb push_back
typedef long long ll;
constexpr int N=3005,mod=998244353;
int _case,T,n,k;
bool s[N];
namespace A{
    bool b[20];
    inline bool dfs(int d,int len){
        if(d==len){
            bool fd=0;
            int cnt=0;
            bool tag=0;
            if(len==4&&T==2&&b[0]==0&&b[1]==1&&b[2]==0&&b[3]==0)tag=1;
            rep(i,0,len-1){
                rep(j,i,len-1){
                    int js=-1;
                    rep(k,0,min(j-i+1,n)-1){
                        if(b[i+k]<s[k]){js=1;break;}
                        if(b[i+k]>s[k]){js=0;break;}
                    }
                    // if(tag)cout<<i<<' '<<j<<' '<<js<<"\n"
                    if(js==-1){
                        if(j-i+1<n)js=1;
                        else if(j-i+1>n)js=0;
                        else js=0,fd=1;
                    }
                    cnt+=js;
                    if(cnt>k)return 0;
                }
            }
            // if(len==4&&T==2){rep(i,0,len-1)cout<<b[i];cout<<" "<<cnt<<" "<<fd<<"\n";}
            if(cnt==k&&fd)return 1;
            return 0;
        }
        b[d]=0;
        if(dfs(d+1,len))return 1;
        b[d]=1;
        if(dfs(d+1,len))return 1;
        return 0;
    }
    inline void mian(){
        rep(len,1,15){
            if(dfs(0,len)){
                rep(i,0,len-1)cout<<b[i];
                cout<<"\n";
                return;
            }
        }
        cout<<"Impossible\n";
    }
}
inline void mian(){
    cin>>n>>k;
    memset(s,0,sizeof(s));
    rep(i,0,n-1){
        char c;cin>>c;
        s[i]=c-'0';
    }
    A::mian();
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>_case>>T;
    while(T--)mian();
    return 0;
}