#include<bits/stdc++.h>
#define LL long long
#define rep(i,X,Y) for(int i=(X);i<=(Y);i++)
#define Rep(i,X,Y) for(int i=(X);i<(Y);i++)
#define per(i,X,Y) for(int i=(X);i>=(Y);i--)
using namespace std;
namespace sub1 {
    const int N=17;
    int n,m,a[N],b[N];
    bool check(int x) {
        deque<int> dq;
        rep(i,1,n) dq.push_back(a[i]);
        Rep(i,0,(n-m)) {
            if((x>>i)&1) {
                int x=dq.back(); dq.pop_back();
                int y=dq.back(); dq.pop_back();
                dq.push_front(x^y);
            } else {
                int x=dq.front(); dq.pop_front();
                int y=dq.front(); dq.pop_front();
                dq.push_back(x^y);
            }
        }
        rep(i,1,m) {
            if(dq.front()!=b[i]) return false;
            dq.pop_front();
        }
        return true;
    }
    void print(int x) {
        Rep(i,0,(n-m)) {
            cout<<((x>>i)&1)+1<<' ';
        }
        cout<<'\n';
    }
    void Main() {
        cin>>n>>m;
        rep(i,1,n) cin>>a[i];
        rep(i,1,m) cin>>b[i];
        int ans=-1;
        Rep(i,0,(1<<(n-m))) {
            if(check(i)) {
                ans=i;
            }
        }
        if(ans>=0) {
            cout<<"Yes\n";
            print(ans);
        }
        else cout<<"No\n";
    }
}
namespace sub2 {
    const int N=255;
    int n,m,a[N],b[N];
    void Main() {
        cin>>n>>m;
        int sum=0;
        rep(i,1,n) cin>>a[i],sum^=a[i];
        rep(i,1,m) cin>>b[i];
        if(sum==b[1]) {
            cout<<"Yes\n";
            rep(i,1,n-1) cout<<"1 "; cout<<'\n';
        }
        else cout<<"No\n";
    }
}
namespace sub3 {
    const int N=255;
    int n,m,a[N],b[N],s[N];
    bool f[N][N]; int frm[N][N];
    void Main() {
        cin>>n>>m;
        s[0]=0;
        rep(i,1,n) cin>>a[i],s[i]=(s[i-1]^a[i]);
        rep(i,1,m) cin>>b[i];
        memset(f,0,sizeof(f));
        memset(frm,0,sizeof(frm));
        int pre=0;
        rep(i,1,m) {
            if(a[i]==b[i]) pre=i;
            else break;
        }
        f[n][m]=true;
        per(i,n,1) {
            for(int k=i+3;k<=n;k+=3) {
                per(j,m,1) {
                    if(f[k][j]) {
                        // if(i==4&&j==4) cout<<"    "<<k<<'\n';
                        // if(i==20&&j==5) cout<<"    "<<k<<'\n';
                        if((s[k]^s[i-1])==b[j]) {
                            f[i-1][j-1]=true; frm[i-1][j-1]=k;
                        }
                    }
                }
            }
        }
        rep(i,1,pre) {
            if(f[i][i]) {
                cout<<"Yes\n";
                vector<int> ans;
                int t=i,j=i;
                while(t<n) {
                    // cout<<"  "<<t<<' '<<j<<'\n';
                    ans.push_back(frm[t][j]-t);
                    t=frm[t][j]; j++;
                }
                reverse(ans.begin(),ans.end());
                for(auto it:ans) {
                    if(it%6==1) {
                        cout<<"2 2 1 ";
                        rep(k,1,(it-3)/2) cout<<"2 ";
                    }
                    else rep(k,1,it/2) cout<<"2 ";
                }
                reverse(ans.begin(),ans.end());
                for(auto it:ans) {
                    if(it%6==1) {
                        rep(k,1,(it-3)/6) cout<<"1 1 2 ";
                        cout<<"1 ";
                    }
                    else {
                        rep(k,1,it/6) cout<<"1 1 2 ";
                        cout<<"1 ";
                    }
                }
                cout<<'\n';
                return;
            }
        }
        cout<<"No\n";
        // if((n-m)%3!=0) {
        //     cout<<"No\n"; return;
        // }
        // rep(i,1,m-1) {
        //     if(a[i]!=b[i]) {
        //         cout<<"No\n"; return;
        //     }
        // }
        // int sum=0;
        // rep(i,m,n) sum^=a[i];
        // if(sum!=b[m]) {
        //     cout<<"No\n";
        // } else {
        //     cout<<"Yes\n";
        //     rep(i,1,n-m) {
        //         if(i%3==1) cout<<2<<' ';
        //         if(i%3==2) cout<<2<<' ';
        //         if(i%3==0) cout<<1<<' ';
        //     }
        // }
    }
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T; cin>>c>>T;
    while(T--) {
        if(c>=1&&c<=2) sub1::Main();
        else if(c==3) sub2::Main();
        else if(c>=7&&c<=9) sub3::Main();
    }
    return 0;
}