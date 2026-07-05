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
int n,m;
string s;
string t[400];
int sa[400];
#define ull unsigned int
vector<vector<ull>>f[3505],g[3505];
int nxt[30000][2];
vector<int>cost[3505],Cost[3505];
int Nxt[30000];
string svcur[30000];
void Main(){
    cin>>n>>m>>s;
    REP(i,0,n){
        sa[i]=i;
        t[i]=s.substr(i,n-i);
    }
    sort(sa,sa+n,[&](int x,int y){return t[x]<t[y];});
    REP(i,0,n)t[i]=s.substr(sa[i],n-sa[i]);
    int mxlen=n+m;
    vector<pii>states;
    states.pb({0,0});
    map<pii,int>mp;mp[{0,0}]=0;
    REP(i,0,n){
        REP(j,0,t[i].size()+1)if(j==t[i].size()||t[i][j]=='0'){
            string S=t[i];
            if(j!=t[i].size())S=S.substr(0,j)+"1";
            if(i+1<n&&S>=t[i+1])continue;
            // if(f[0].size())cout<<i<<' '<<j<<' '<<mp.size()<<endl;
            mp[{i+1,j}]=mp.size();
            states.pb({i+1,j});
        }
    }
    int N=states.size();
    REP(i,0,n)vector<int>(N,0).swap(cost[i]);
    REP(i,0,N){
        int x=states[i].first,y=states[i].second;
        string cur=x==0? "":t[x-1];
        if(x&&y<t[x-1].size())cur=cur.substr(0,y)+"1";
        svcur[i]=cur;
        REP(l,cur.size(),n){
            string S=cur+string(l-cur.size(),'0');
            // cout<<l<<' '<<S<<endl;
            cost[l][i]=0;
            REP(p,0,S.size()){
                if(p<n){
                    if(s[p]==S[p]){
                        if(p!=n-1)++cost[l][i];
                    }else if(s[p]<S[p])break;
                    else{
                        cost[l][i]+=S.size()-p;
                        break;
                    }
                }else break;
            }
        }
        cur="0"+cur;
        REP(j,0,2){
            cur[0]=j+48;nxt[i][j]=n;
            REP(l,0,n)if(cur<t[l]){
                nxt[i][j]=l;
                break;
            }
            if(nxt[i][j]){
                int x=0,y=nxt[i][j]-1;
                while(x<t[y].size()&&x<cur.size()&&t[y][x]==cur[x])++x;
                nxt[i][j]=mp[{y+1,x}];
            }
        }
    }
    // if(f[0].size())return;
    REP(i,0,N){
        int st=i;
        REP(l,0,n)st=nxt[st][s[n-l-1]-48];
        Nxt[i]=st;
    }
    int M=m/64+1;
    REP(i,0,n){
        f[i]=g[i]=vector<vector<ull>>(N,vector<ull>(M,0));
        // vector<vector<ull>>(N,vector<ull>(M,0)).swap(f[i]);
        // vector<vector<ull>>(N,vector<ull>(M,0)).swap(g[i]);
    }
    f[0][0][0]=1;
    // f[0][0].set(0);
    REP(len,0,mxlen+1){
        vector<int>(N,0).swap(cost[len+n]);
        REP(i,0,N){
            string cur=svcur[i],S=cur+string(len+n-cur.size(),'0');
            REP(p,0,S.size()){
                if(p<n){
                    if(s[p]==S[p]){
                        if(p!=n-1)++cost[len+n][i];
                    }else if(s[p]<S[p])break;
                    else{
                        cost[len+n][i]+=S.size()-p;
                        break;
                    }
                }else break;
            }
        }
        vector<int>(N,0).swap(Cost[len]);
        REP(i,0,N){
            int st=i,sum=0;
            REP(l,0,n){
                st=nxt[st][s[n-l-1]-48];
                sum+=cost[len+l+1][st];
            }
            Cost[len][i]=sum;
        }
        REP(j,0,N){
            f[len+n]=g[len+n]=vector<vector<ull>>(N,vector<ull>(M,0));
            // vector<vector<ull>>(N,vector<ull>(M,0)).swap(f[len+n]);
            // vector<vector<ull>>(N,vector<ull>(M,0)).swap(g[len+n]);
        }
        bool yes=0;
        REP(j,0,N){
            if((g[len][j][m>>6]>>(m&63))&1){
                int x=len,y=j,z=m,op=1;string res="";
                while(x){
                    bool ok=0;
                    if(z>=cost[x][y]){
                        REP(j,0,N){
                            REP(o,0,2)if(nxt[j][o]==y){
                                int co=cost[x][y],t=z-co;
                                if(op? ((g[x-1][j][t>>6]>>(t&63))&1):((f[x-1][j][t>>6]>>(t&63))&1)){
                                    --x;y=j;z-=co;
                                    ok=1;res+=char(o+48);
                                    break;
                                }
                            }
                            if(ok)break;
                        }
                    }
                    if(!ok){
                        REP(j,0,N)if(Nxt[j]==y&&z-Cost[x-n][j]>=0){
                            int t=z-Cost[x-n][j];
                            if((f[x-n][j][t>>6]>>(t&63))&1){
                                x-=n;y=j;z-=Cost[x][j];op=0;res+=s;
                            }
                        }
                    }
                }
                cout<<res<<endl;
                return;
            }
            REP(l,0,2){
                int nx=nxt[j][l],c=cost[len+1][nx];
                int c1=c>>6,c2=c&63;
                REP(p,0,M-c1){
                    if(f[len][j][p]){
                        yes=1;
                        f[len+1][nx][p+c1]|=f[len][j][p]<<c2;
                        if(c2){
                            if(p+c1+1<M)f[len+1][nx][p+c1+1]|=f[len][j][p]>>(64-c2);
                        }
                    }
                    if(g[len][j][p]){
                        yes=1;
                        g[len+1][nx][p+c1]|=g[len][j][p]<<c2;
                        if(c2){
                            if(p+c1+1<M)g[len+1][nx][p+c1+1]|=g[len][j][p]>>(64-c2);
                        }
                    }
                }
            }
            int c=Cost[len][j],c1=c>>6,c2=c&63;
            REP(p,0,M-c1)if(f[len][j][p]){
                yes=1;
                g[len+n][Nxt[j]][p+c1]|=f[len][j][p]<<c2;
                if(c2&&p+c1+1<M){
                    g[len+n][Nxt[j]][p+c1+1]|=f[len][j][p]>>(64-c2);
                }
            }
        }
        if(!yes){
            break;
        }
    }
    cout<<"Impossible"<<endl;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int tc=1;cin>>tc>>tc;
    while(tc--)Main();
    return 0;
}