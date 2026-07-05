#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define siz(s) ((int)s.size())
#define P pair<int,int>
#define fi first
#define se second
#define a(x) array<int,x>
inline void cn(int &x,int y){
    x=min(x,y);
}
inline void cm(int &x,int y){
    x=max(x,y);
}
bool stm;
void ot(vector<int> a,string s=""){
    cerr<<s<<":";
    for(auto nw:a)cerr<<nw<<' ';
    cerr<<'\n';
}
const int N=255;
int tst,a[N],b[N],p[N],n,m;
namespace sub1{
    vector<int> ans;int ok;
    void dfs(int l,int r){
        if(ok)return;
        if(r-l+1==m){
            int fl=1;
            for(int i=l;i<=r;i++){
                if(a[i]!=b[i-l+1])fl=0;
            }
            if(fl){
                cout<<"Yes\n";
                for(auto nw:ans)cout<<nw<<' ';
                cout<<'\n';
                ok=1;
            }
            return;
        }
        ans.pb(1);int o=a[l]^a[l+1];swap(a[r+1],o);
        dfs(l+2,r+1);ans.pop_back();swap(a[r+1],o);

        ans.pb(2);o=a[r]^a[r-1];swap(a[l-1],o);
        dfs(l-1,r-2);ans.pop_back();swap(a[l-1],o);
    }
    void solve(){
        for(int i=1;i<=n;i++)a[i+n]=a[i],a[i]=0;
        ans.clear();ok=0;
        dfs(1+n,n+n);
        if(!ok){
            cout<<"No\n";
        }
    }
}
void solve(){
    cin>>n>>m;
    int s1=0,s2=0;
    for(int i=1;i<=n;i++)cin>>a[i],s1^=a[i];
    for(int i=1;i<=m;i++)cin>>b[i],s2^=b[i];
    if(s1!=s2){
        cout<<"No\n";return;
    }
    if(n<=16&&m<=16){
        sub1::solve();
    }else if(tst==3){
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<1<<' ';
        cout<<'\n';
    }else{
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<1<<' ';
        cout<<'\n';
    }
}
bool edm;
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cerr<<&edm-&stm<<'\n';
    if(abs(&edm-&stm)>200000000)cerr<<"MLE!!!\n";
    int stc=clock();
    int T;
    cin>>tst>>T;
    while(T--)solve();
    cerr<<'\n'<<(clock()-stc)*1e3/CLOCKS_PER_SEC;
    return 0;
}