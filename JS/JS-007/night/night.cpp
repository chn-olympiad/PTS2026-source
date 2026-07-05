#include<bits/stdc++.h>
#define int long long
#define MOD 998244353
#define REP(i,a,n) for(int i=(a);i<(int)(n);++i)
#define pii pair<int,int>
#define pb push_back
#define all(v) v.begin(),v.end()
using namespace std;
int qpow(int x,int y){
    int res=1;if(x>=MOD)x%=MOD;
    while(y)res=y&1? res*x%MOD:res,y>>=1,x=x*x%MOD;
    return res;
}
int read(){
    int res=0;char c=getchar();
    while(c<48||c>57)c=getchar();
    do res=(res<<1)+(res<<3)+(c^48),c=getchar();while(c>=48&&c<=57);
    return res;
}
int ID;
int n,m;
int a[300],b[300];
bool check(int *a,int n){
    if(n<3)return 0;
    if(a[0]!=1||a[1]!=1||a[2]!=1)return 0;
    REP(i,3,n)if(a[i]&1)return 0;
    return 1;
}
void solve(int l,int r,vector<int>&res,int op){
    if(op==0){
        while(l>1||r){
            if(r>=2)r-=2,++l,res.pb(2);
            else l-=2,++r,res.pb(1);
        }
    }else{
        while(l||r>1){
            if(l>=2)l-=2,++r,res.pb(1);
            else r-=2,++l,res.pb(2);
        }
    }
}
void Main(){
    cin>>n>>m;
    REP(i,0,n)cin>>a[i];
    REP(i,0,m)cin>>b[i];
    int res=0;
    REP(i,0,n){
        res^=a[i];
    }
    REP(i,0,m){
        res^=b[i];
    }
    if(res){
        cout<<"No"<<endl;
        return;
    }
    bool ff=n==m;
    REP(i,0,n)if(a[i]!=b[i])ff=0;
    if(ff){
        cout<<"Yes"<<endl<<endl;
        return;
    }
    if(m==1){
        cout<<"Yes"<<endl;
        REP(i,1,n)cout<<1<<' ';
        cout<<endl;
        return;
    }
    if(m==2){
        REP(i,0,n){
            int x=0;
            REP(j,i,n){
                x^=a[j];
                if((j-i+1)%3){
                    int l=i,r=n-j-1,m=j-i+1;
                    vector<int>res;
                    if(x==b[0]){
                        if(m%3==1){
                            if((3-l%3+r)%3==1){
                                solve(l,r,res,1);
                                solve(m,0,res,0);
                            }
                        }else{
                            if((l+3-r%3)%3==1){
                                solve(l,r,res,0);
                                solve(0,m,res,0);
                            }
                        }
                    }
                    if(!res.size()&&x==b[1]){
                        if(m%3==1){
                            if((l+3-r%3)%3==1){
                                solve(l,r,res,0);
                                solve(0,m,res,1);
                            }
                        }else{
                            if((3-l%3+r)%3==1){
                                solve(l,r,res,1);
                                solve(m,0,res,1);
                            }
                        }
                    }
                    if(res.size()){
                        cout<<"Yes"<<endl;
                        for(auto i:res)cout<<i<<' ';
                        cout<<endl;
                        return;
                    }
                }
            }
        }
        cout<<"No"<<endl;return;
    }
    if(n<=16){
        REP(i,0,(1<<(n-m))){
            deque<int>dq;
            REP(j,0,n)dq.pb(a[j]);
            REP(j,0,n-m)if((i>>j)&1){
                dq.pb(dq[0]^dq[1]);dq.pop_front();dq.pop_front();
            }else{
                int x=dq.back();dq.pop_back();
                dq.push_front(x^dq.back());dq.pop_back();
            }
            bool ok=1;
            REP(j,0,m)if(dq[j]!=b[j]){ok=0;break;}
            if(ok){
                cout<<"Yes\n";
                REP(j,0,n-m)cout<<2-((i>>j)&1)<<' ';
                cout<<endl;return;
            }
        }
        cout<<"No"<<endl;
        return;
    }
    if(check(a,n)&&check(b,m)){
        vector<vector<int>>dp(n+1,vector<int>(m+1,0));
        dp[3][3]=1;
        int x=3;
        while(x<n&&a[x]==b[x]){
            ++x;dp[x][x]=x-1;
        }
        vector<int>s(n+1,0);
        REP(i,0,n)s[i+1]=s[i]^a[i];
        map<int,int>mp[3];
        REP(j,3,m){
            REP(j,0,3)mp[j].clear();
            REP(i,3,n){
                if(mp[i%3].count(b[j]^s[i+1])){
                    dp[i+1][j+1]=mp[i%3][b[j]^s[i+1]];
                }
                if(dp[i][j])mp[i%3][s[i]]=i;
            }
        }
        // REP(i,3,n){
        //     REP(j,3,m)if(dp[i][j]){
        //         int x=0;
        //         REP(l,i,n){
        //             x^=a[l];
        //             if(l!=i&&x==b[j]&&(l-i+1)%3==1){
        //                 dp[l+1][j+1]=i;
        //             }
        //         }
        //     }
        // }
        if(dp[n][m]){
            cout<<"Yes"<<endl;
            vector<int>t;
            int x=n,y=m;
            while(x>3){
                int X=dp[x][y];
                t.pb(x-X);
                --y;x=X;
            }
            vector<int>t2,res;
            for(auto i:t){
                if(i==1)break;
                else if(i&1){
                    res.pb(2);res.pb(2);res.pb(1);i-=3;
                }
                REP(j,0,i/2)res.pb(2);
                t2.pb(i/2);
            }
            reverse(all(t2));
            for(auto i:t2){
                int x=i-2;res.pb(1);
                while(x){
                    res.pb(1);res.pb(2);res.pb(1);x-=3;
                }
            }
            for(auto i:res)cout<<i<<' ';
            cout<<endl;
        }else cout<<"No"<<endl;
        return;
    }
    cout<<"No"<<endl;
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int tc=1;cin>>ID>>tc;
    while(tc--)Main();
    return 0;
}