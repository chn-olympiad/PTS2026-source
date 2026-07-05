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

void NO() {cout<<"No\n"; return;}
void YES() {cout<<"Yes\n"; return;}

int cid;

const int N=255;
int n,m;
int a[N],b[N];
int pre[N];
int f[N][N];
void Main() {
    cin>>n>>m;
    fo(i,1,n) cin>>a[i];
    fo(i,1,m) cin>>b[i];
    if(n==m) {
        fo(i,1,n) if(a[i]!=b[i]) return NO();
        YES();
        cout<<'\n';
        return;
    }
    if(n<=16) {
        vi A(a+1,a+1+n),B(b+1,b+1+m);
        map<vi,pair<vi,int> > mp;
        mp[A]={{},0};
        queue<vi> q;
        q.push(A);
        while(Size(q)) {
            vi u=q.front(); q.pop();
            if(Size(u)==m) continue;
            vi v(Size(u)-1);
            v.back()=u[0]^u[1];
            fo(i,0,Size(v)-2) v[i]=u[i+2];
            if(!mp.count(v)) {
                mp[v]={u,1};
                if(v==B) break;
                q.push(v);
            }
            v[0]=u[Size(u)-2]^u[Size(u)-1];
            fo(i,1,Size(v)-1) v[i]=u[i-1];
            if(!mp.count(v)) {
                mp[v]={u,2};
                if(v==B) break;
                q.push(v);
            }
        }
        // for(auto i:mp) {
        //     if(i.fi[0]==1 && i.fi[1]==1 && i.fi[2]==1) {
        //         for(auto j:i.fi) {
        //         cout<<bitset<17>(j)<<'\n';
        //         }
        //     cout<<'\n';
        //     }
        // }
        if(!mp.count(B)) return NO();
        YES();
        vi ans;
        while(true) {
            auto &p=mp[B];
            if(!p.se) break;
            ans.eb(p.se);
            B=p.fi;
        }
        reverse(ans.begin(),ans.end());
        for(auto i:ans) cout<<i<<' ';
        cout<<'\n';
        return;
    }
    if(m==1) {
        int s=0;
        fo(i,1,n) s^=a[i];
        if(s==b[1]) {
            YES();
            fo(i,1,n-1) cout<<"1 ";
            cout<<'\n';
        }
        else NO();
        return;
    }
    if(cid>=7 && cid<=11) {
        memset(f,0,sizeof f);
        fo(i,1,n) pre[i]=pre[i-1]^a[i];
        f[n+1][m+1]=1;
        fd(i,n,4) fo(k,4,m) {
            for(int j=i+3;j<=n;j+=3) {
                if((pre[j]^pre[i-1])==b[k]) {
                    f[i][k]|=f[j+1][k+1];
                } 
            }
        }
        bool ok=0;
        int x=0,y=0;
        fo(i,1,m) {
            if(a[i]!=b[i]) break;
            if(f[i+1][i+1]) {x=i+1,y=i+1,ok=1; break;}
        }
        if(ok) {
            YES();
            vi res;
            while(x<=n) {
                for(int j=x+3;j<=n;j+=3) {
                    if((pre[j]^pre[x-1])==b[y] && f[j+1][y+1]) {
                        res.pb(j-x+1);
                        x=j+1,y++;
                        break;
                    } 
                }
            }
            reverse(res.begin(),res.end());
            vi fr,bk;
            vi ans;
            for(auto i:res) {
                int j=i;
                while(j>4) ans.pb(2),ans.pb(2),ans.pb(1),j-=3;
                ans.pb(2),ans.pb(2);
            }
            for(auto i:res) ans.pb(1);
            for(auto i:ans) cout<<i<<' ';
            cout<<'\n';
        } 
        else NO();
        return;
    }
}

signed main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    ios::sync_with_stdio(0); cin.tie(0);

    int t=1;

    cin>>cid>>t;

    while(t--) Main();
}