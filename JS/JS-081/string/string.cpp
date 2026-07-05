#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int N = 55;
const int M = 2e3+3;

int n,K,pi[N];
string s;
int nxt[N][2];

void get_nxt(){
    pi[1]=0;
    for (int i=2; i<=n; i++){
        pi[i]=0;
        for (int j=1; j<i; j++){
            string x,y;
            for (int k=1; k<=j; k++) x.push_back(s[k]);
            for (int k=i-j+1; k<=i; k++) y.push_back(s[k]);
            if (x==y) pi[i]=j;
        }
    }
    for (int i=0; i<=n; i++){
        for (int c=0; c<2; c++){
            nxt[i][c]=0;
            string t;
            for (int j=1; j<=i; j++) t.push_back(s[j]);
            t.push_back((char)(c+'0'));
            for (int j=0; j<=i+1; j++){
                // suf t len j
                bool fl=1;
                for (int k=(int)t.size()-j,p=1; k<t.size(); k++,p++){
                    fl&=(t[k]==s[p]);
                }
                if (fl) nxt[i][c]=j;
            }
        }
    }
}

int ms[N][2];

void get_mns(){
    // cur len i, add c, minus what?
    for (int i=0; i<=n; i++){
        for (int c=0; c<2; c++){
            ms[i][c]=0;
            for (int x=i; x; x=pi[x]){
             //   cout<<x<<endl;
                string t; t.push_back(' ');
                for (int j=1; j<=x; j++) t.push_back(s[j]);
                t.push_back((char)(c+'0'));
                if (t>=s && x!=n) ms[i][c]++; 
            }
          //  cout<<i<<","<<c<<":: minus "<<ms[i][c]<<endl;
        }
    }
}

struct node {
    int i,j,k,o,c;
};

vector<int> dp[N][M][2];
vector<node> pr[N][M][2];

//int dp[N][M][M][2];
//node pr[N][M][M][2];
// match len i; <s for ending at last; current less k: min len!
// has substring??

void solve(){
    cin>>n>>K>>s;
    s=" "+s;
    get_nxt();
    get_mns();
    for (int i=0; i<=n; i++){
        for (int k=0; k<=K; k++){
            for (int o=0; o<2; o++){
                dp[i][k][o].resize(max(2*n,K/n/n*2));
                pr[i][k][o].resize(max(2*n,K/n/n*2));
                for (int j=0; j<dp[i][k][o].size(); j++){
                    dp[i][k][o][j]=1e9;
                    pr[i][k][o][j]={-1,-1,-1,-1,-1};
                }
            }
        }
    }
    dp[0][0][0][0]=0;
    for (int k=0; k<=K; k++){
        for (int i=n; i>=0; i--){
            // match len
            for (int j=0; j<max(2*n,K/n/n*2); j++){
                for (int o=0; o<2; o++){
                    if (dp[i][k][o].size()<=j) continue;
                    if (dp[i][k][o][j]>1e8) continue;
                    for (int c=0; c<2; c++){
                        int nwj=j-ms[i][c];
                        if (c<s[1]-'0' || (c==s[1]-'0' && n!=1)) nwj++;
                        int nwi=nxt[i][c];
                        int nwo=o|(nwi==n);
                     //   cout<<i<<","<<j<<","<<c<<":"<<nwj<<","<<nwi<<endl;
                        if (nwj+k<=K){
                            if (dp[nwi][k+nwj][nwo][nwj]>dp[i][k][o][j]+1){
                                dp[nwi][k+nwj][nwo][nwj]=dp[i][k][o][j]+1;
                                pr[nwi][k+nwj][nwo][nwj]={i,j,k,o,c};
                            }
                        }
                    }
                }
            }
        }
        for (int i=0; i<=n; i++){
            // match len
            for (int j=0; j<max(2*n,K/n/n*2); j++){
                for (int o=0; o<2; o++){
                    if (dp[i][k][o].size()<=j) continue;
                    if (dp[i][k][o][j]>1e8) continue;
                    for (int c=0; c<2; c++){
                        int nwj=j-ms[i][c];
                        if (c<s[1]-'0' || (c==s[1]-'0' && n!=1)) nwj++;
                        int nwi=nxt[i][c];
                        int nwo=o|(nwi==n);
                     //   cout<<i<<","<<j<<","<<c<<":"<<nwj<<","<<nwi<<endl;
                        if (nwj+k<=K){
                            if (dp[nwi][k+nwj][nwo][nwj]>dp[i][k][o][j]+1){
                                dp[nwi][k+nwj][nwo][nwj]=dp[i][k][o][j]+1;
                                pr[nwi][k+nwj][nwo][nwj]={i,j,k,o,c};
                            }
                        }
                    }
                }
            }
        }
    }
    int ans=1e9,ai,aj,ak=K,ao=1;
    for (int i=0; i<=n; i++){
        for (int j=0; j<max(2*n,K/n/n*2); j++){
            if (dp[i][K][1][j]<ans){
                ans=dp[i][K][1][j];
                ai=i,aj=j;
            }
        }
    }
   // cout<<ans<<endl;
    if (ans>1e8){
        cout<<"Impossible\n";
        return;
    }
    string res;
    while (true){
        auto u=pr[ai][ak][ao][aj];
        if (u.c==-1) break;
        res.push_back((char)(u.c+'0'));
        ai=u.i,aj=u.j,ak=u.k,ao=u.o;
    }
    reverse(res.begin(),res.end());
    cout<<res<<"\n";
    // checker
    /*
    int tot=0;
    for (int i=0; i<res.size(); i++){
    string t=" ";
    for (int j=i; j<res.size(); j++){
        t.push_back(res[j]);
        if (t<s) tot++;
    }
    }
    assert(tot==K);*/
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while (t--){
        solve();
    }    
    return 0;
}

/*
- n,m,x,y
- open warnings
- memory limit and array bounds
*/