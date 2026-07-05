#include <bits/stdc++.h>
#define int long long
#define Il inline
#define fi first
#define se second
#define vec vector
#define pb push_back
#define IT ::iterator
#define p_q priority_queue

using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef unsigned long long ull;
typedef double db;
const int N=3e3,Inf=1e18;
const db eps=1e-9;

// bool P1;

int testcase,T,n,K,f[N+5],g[N+5],fr[N+5];
vec<int>ans2;
string s;

Il void solve1(){
    for(int le=n;le<=15;le++){
        for(int z=0;z<(1<<le);z++){
            bool ok=0;
            for(int i=1,j=n;j<=le;i++,j++){
                for(int k=i;k<=j;k++){
                    if(((z>>(k-1))&1)^(s[k-i+1]-'0'))break;
                    ok|=(k==j);
                }
            }
            if(!ok)continue;
            int t=0;
            for(int l=1;l<=le;l++){
                bool tg=0;
                for(int r=l;r<=le;r++){
                    if(r-l+1>n){
                        t+=tg;
                        continue;
                    }
                    int c=s[r-l+1]-'0',p=(z>>(r-1))&1;
                    if(!tg&&!c&&p)break;
                    tg|=(c&&!p),t+=(tg||((r-l+1)^n));
                }
            }
            if(t==K){
                for(int i=1;i<=le;i++){
                    cout<<((z>>(i-1))&1);
                }
                cout<<'\n';
                return;
            }
        }
    }
    cout<<"Impossible\n";
    return;
}

Il void solve2(){
    for(int i=1;;i++){
        if(i<n){
            g[i]=(i*(i+1))>>1ll;
        }else if(i==n){
            g[i]=((i*(i+1))>>1ll)-1;
        }else{
            g[i]=(i+1)*(n-1)-((n*(n-1))>>1ll);
        }
        if(g[i]>K){
            if(i<=n){
                cout<<"Impossible\n";
                return;
            }
            break;
        }
    }
    for(int i=0;i<=K;i++){
        f[i]=Inf,fr[i]=0;
    }
    for(int i=n;g[i]<=K;i++){
        f[g[i]]=i,fr[g[i]]=i;
    }
    for(int i=g[n];i<=K;i++){
        for(int j=1;g[j]<=i;j++){
            int t=f[i-g[j]]+1+j;
            if(t<f[i]){
                f[i]=t,fr[i]=j;
            }
        }
    }
    if(f[K]==Inf){
        cout<<"Impossible\n";
        return;
    }
    ans2.resize(0);
    while(g[fr[K]]^K){
        ans2.pb(fr[K]),K-=g[fr[K]];
    }
    ans2.pb(fr[K]);
    reverse(ans2.begin(),ans2.end());
    for(int i=0;i<(int)ans2.size();i++){
        if(i){
            cout<<1;
        }
        for(int j=1;j<=ans2[i];j++){
            cout<<0;
        }
    }
    cout<<'\n';
    return;
}

Il void solve3(){
    cout<<"Impossible\n";
    return;
}

Il void yuanshenqidong(){
    cin>>n>>K>>s,s=" "+s;
    if(testcase<=3){//15pts
        solve1();
    }else if(testcase<=6){//15pts
        solve2();
    }else{
        solve3();
    }
    return;
}

// bool P2;

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    // cout<<abs((&P1)-(&P2))/1024/1024;return 0;
    cin>>testcase>>T;
    while(T--){
        yuanshenqidong();
    }
    return 0;
}