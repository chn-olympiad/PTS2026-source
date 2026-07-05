#include <bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define uint unsigned int
#define ll long long
#define ull unsigned long long
#define vint vector<int>
#define umap unordered_map
#define il inline
#define all(x) (x).begin(),(x).end()
using namespace std;
il int read(){
    int w=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        w=w*10+ch-'0';
        ch=getchar();
    }
    return w*f;
}
int c,T;
int n,K;
string s,o;
namespace bf{
    int len;
    bool fd;
    string t;
    void dfs(int k){
        if(fd) return;
        if(k==len+1){
            if(t.find(o)==string::npos) return;
            int cnt=0;
            rep(l,1,len){
                rep(r,l,len){
                    if(r-l+1>n||t[r]>s[r-l+1]) break;
                    else if(t[r]==s[r-l+1]){
                        if(r-l+1!=n) ++cnt;
                        continue;
                    } 
                    else{
                        cnt+=len-r+1;break;
                    }
                }
            }
            // rep(i,1,len) cout<<t[i];
            // cout<<" "<<cnt<<endl;
            if(cnt==K){
                fd=1;
                // cout<<len<<endl;
                rep(i,1,len) cout<<t[i];
                puts("");
            }
            return;
        }
        rep(i,0,1){
            t[k]=i+'0';
            dfs(k+1);
        }
    }
    void solve(){
        fd=0;
        for(len=1;len<=15;++len){
            t="";t.resize(len+1);
            dfs(1);
            if(fd) break;
        }
        if(!fd) puts("Impossible");
    }
}
namespace sB{
    int d,cnt,fd;
    vint cand;
    int f[55][2005];
    string ans;
    void solve(){
        if(n==1){
            puts(K==0?"0":"Impossible");return;
        }
        cand.clear(),fd=0;
        cnt=n*(n+1)/2-1;
        if(cnt==K){
            cout<<o<<"\n";
        }
        else if(cnt>K){
            puts("Impossible");
        }
        else{
            
        }
    }
}
namespace sC{

}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    // cerr<<(1<<16)<<endl;
    cin>>c>>T;
    while(T--){
        cin>>n>>K>>o;
        s=" "+o;
        if(c<=3) bf::solve();
        else if(c>=4&&c<=6) sB::solve();
    }
    return 0;
}
//g++ string.cpp -o string -O2 -std=gnu++14 -g -Wall -Wextra -Wshadow -fsanitize=undefined,address
//🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫
//🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫🤫
//🌚🌚🌚🌚🌚🌚🌚🌚🌚🌚🌚🌝🌝🌝🌝🌝🌝🌝🌝🌝🌝🌝