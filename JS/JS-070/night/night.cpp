#include<bits/stdc++.h>
using namespace std;
#define int long long
#define F(i,a,b) for(int i=(a);i<=(b);i++)
#define DF(i,a,b) for(int i=(a);i>=(b);i--)
inline void chkmin(int& a,int b){if(a>b)a=b;}
inline void chkmax(int& a,int b){if(a<b)a=b;}

const int N=255;
int c,T,a[N],n,m,b[N],ok;
vector<int> oper,res;
inline bool check(vector<int>& oper){
    deque<int> q;
    F(i,1,n)q.push_back(a[i]);
    for(auto op:oper)
    if(op==1) {
        int x=q.front();q.pop_front();
        int y=q.front();q.pop_front();
        q.push_back(x^y);
    }else {
        int x=q.back();q.pop_back();
        int y=q.back();q.pop_back();
        q.push_front(x^y);
    }
    int flag=1,cnt=0;
    for(auto i:q)if(i!=b[++cnt]){flag=0;break;}
    if(flag)ok=1;
    return flag;
}
void dfs(int u){
    if(u>n-m) {
        if(check(oper))ok=1,res=oper;
        return;
    }
    oper.push_back(1);
    dfs(u+1);
    oper.pop_back();
    if(ok)return;
    oper.push_back(2);
    dfs(u+1);
    oper.pop_back();
}
inline void solve_brute(){
    if(n==1) {
        if(a[1]==b[1])return cout<<"No\n",void();
        return cout<<"Yes\n\n",void();
    }
    ok=0;
    dfs(1);
    if(!ok)return cout<<"No\n",void();
    cout<<"Yes\n";
    F(i,0,(int)res.size()-1){cout<<res[i];if(i!=(int)res.size()-1)cout<<" ";}cout<<"\n";
}
inline void solve(){
    cin>>n>>m;
    F(i,1,n)cin>>a[i];
    F(i,1,m)cin>>b[i];
    if(m==1){
        int res=0;
        F(i,1,n)res^=a[i];
        if(res!=b[1])return cout<<"No\n",void();
        else {
            cout<<"Yes\n";
            F(i,1,n-1) {cout<<1;if(i!=n-1)cout<<" ";}
            cout<<"\n";
        }
        return;
    }
    if(c>=1&&c<=2)return solve_brute();
    int sum1=0,sum2=0;
    F(i,1,n)sum1^=a[i];F(i,1,m)sum2^=b[i];
    if(sum1==sum2)return cout<<"Yes\n\n",void();
    cout<<"No\n";
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--)solve();
    return 0;
}
