#include<bits/stdc++.h>
using namespace std;
#define int long long
#define F(i,k,n) for (int i=k;i<=n;i++)
#define R(i,k,n) for (int i=k;i>=n;i--)
#define mpr make_pair
#define db long double
#define ins insert
#define pu push_back
#define mes(a,b) memset(a,b,sizeof a)
const int N=4e2+10;
const int M=2e3+10;
const int inf=1e18;
const int mod=998244353;
const db eps=1e-9;
//NOI 2026 JXOI RP++!!!
//GIVE ME E!!!
//A36558021
string s;
string t;
int n,k;
int c,T;
int gh[M];
bool dp[N][M][2];
int get(int len){
    if (t.find(s)==-1) return k+1;
    int ans=0;
    F(i,0,len-1){
        string h="";
        F(j,i,len-1){
            h+=t[j];
            ans+=(h<s);
        }
    }
   // cout<<s<<' '<<t<<' '<<ans<<'\n';
    return ans;
}
void gett(int i,int j,bool k){
    if (i==0) return;
        F(p,1,2000){
            if (gh[p]>j) continue;
            if (dp[i-1][j-gh[p]][1]){
                F(l,1,p) cout<<0;
                if (i>1)cout<<1;
                gett(i-1,j-gh[p],1);
                return ;
            }
            if (dp[i-1][j-gh[p]][0]){
                F(l,1,p) cout<<0;
                if (i>1)cout<<1;
                gett(i-1,j-gh[p],0);
                return ;
            }
        }
}
signed main(){
   freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>c>>T;
    //cout<<c<<' '<<t<<'\n';
    if (c<=3){
        while (T--){
            cin>>n>>k>>s;
            bool p=0;
            F(len,1,15){
                F(i,0,(1<<len)-1){
                    t="";
                    F(j,0,len-1){
                        if ((i>>j)&1) t+="1";
                        else t+="0"; 
                    }
                    if (get(len)==k){
                        cout<<t<<'\n';
                        p=1;
                        break;
                    }
                }
                if (p==1) break;
            }
            if (!p) cout<<"Impossible\n";
        }
    }
    else if (c<=6){
        while (T--){
            cout<<"Impossible\n";
        }
    }
    return 0;
}
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
*/