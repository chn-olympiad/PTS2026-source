#include <bits/stdc++.h>
using namespace std;
#define fo(i,l,r) for(int i=(l);i<=(r);++i)
#define fd(i,r,l) for(int i=(r);i>=(l);--i)
#define fu(i,l,r) for(int i=(l);i<(r);++i)
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define pi pair<int,int>
#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define eb emplace_back
#define Size(x) ((int)x.size())

void NO() {cout<<"Impossible\n"; return;}

int cid;

const int N=205;

int n,m;
char a[N];

namespace task1 {
    bitset<2005> f[2005][55][2];
    void Main() {
        if(n==1) {
            return NO();
        }
        f[0][0][0][0]=1;
        int x,y,z,w,ok=0;
        fo(len,1,2002) {
            memset(f[len],0,sizeof f[len]);
            fo(i,0,n-1) fo(p,0,1) {
                f[len][min(i+1,n-1)][p|(i==n-1)]|=f[len-1][i][p]<<min(i+1,n-1);
                f[len][0][p]|=f[len-1][i][p];
            }
            fo(i,0,n-1) if(f[len][i][1][m]) {
                ok=1;
                x=len,y=i,z=1,w=m;
                break;
            }
            if(ok) break;
        }
        if(!ok) NO();
        else {
            string ans;
            while(x) {
                bool ok=0;
                fo(i,0,n-1) {
                    fo(p,0,1) {
                        if(y==0 && z==p && f[x-1][i][p][w]) {
                            ans.pb('1');
                            y=i;
                            ok=1; break;
                        } 
                        int delta=min(i+1,n-1);
                        if(w>=delta && min(i+1,n-1)==y && (p|(i==n-1))==z && f[x-1][i][p][w-delta]) {
                            ans.pb('0');
                            y=i,z=p,w-=delta;
                            ok=1; break;
                        }
                    }
                    if(ok) break;
                }
                --x;
            }
            reverse(ans.begin(),ans.end());
            cout<<ans<<'\n';
        }
        return;
    }
}
namespace task2 {
    bitset<2005> g[2005][55][2];
    void Main() {
        
        g[0][0][0][0]=1;
        int x,y,z,w,ok=0;
        fo(len,1,2002) {
            memset(g[len],0,sizeof g[len]);
            fo(i,0,n-1) fo(p,0,1) {
                g[len][min(i+1,n-1)][p|(i==n-1)]|=g[len-1][i][p]<<(i==n-1?n-1:len);
                g[len][0][p]|=g[len-1][i][p]<<len;
            }
            fo(i,0,n-1) {
                if(g[len][i][1][m]) {
                    x=len,y=i,z=1,w=m;
                    ok=1; break;
                }
            }
            if(ok) break;
        }
        if(!ok) NO();
        else {
            string ans;
            while(x) {
                bool ok=0;
                fo(i,0,n-1) {
                    fo(p,0,1) {
                        if(y==0 && z==p && w>=x && g[x-1][i][p][w-x]) {
                            ans.pb('0');
                            y=i,w-=x;
                            ok=1; break;
                        }
                        int delta=(i==n-1?n-1:x);
                        if(w>=delta && min(i+1,n-1)==y && (p|(i==n-1))==z && g[x-1][i][p][w-delta]) {
                            ans.pb('1');
                            y=i,z=p,w-=delta;
                            ok=1; break;
                        }
                    }
                    if(ok) break;
                }
                    // assert(ok);
                --x;
            }
            cout<<ans<<'\n';
        }
        return;
    }
}

void Main() {
    cin>>n>>m;
    fo(i,1,n) cin>>a[i];
    if(cid<=3) {
        string A(a+1,a+1+n);
        fo(len,n,15) {
            fu(ss,0,1<<len) {
                string s;
                fu(i,0,len) s.pb('0'+(ss>>i&1));
                bool ok=0;
                fo(i,0,len-n) if(s.substr(i,n)==A) {ok=1; break;}
                if(!ok) continue;
                int c=0;
                fu(l,0,len) {
                    fu(r,l,len) if(s.substr(l,r-l+1)<A) {
                        ++c;
                        if(c>m) break;
                    }
                    if(c>m) break;
                }
                if(c==m) {
                    cout<<s<<'\n';
                    return;
                }
            }
        } 
        NO();
        return;
    } 
    if(cid<=6) {
        return task1::Main();
    }
    if(cid<=9) {
        return task2::Main();
    }
}

signed main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    ios::sync_with_stdio(0); cin.tie(0);

    int t=1;

    cin>>cid>>t;

    while(t--) Main();
}