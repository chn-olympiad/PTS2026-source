#include<bits/stdc++.h>
using namespace std;
#define F(i,l,r) for(int i=(l);i<=(r);i++)
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define int long long
const int num=1100000;
const int inf=1e9;
int n,k,ans;
string s;
char t[num];
char d[num];
void dfs(int dep,int sum,bool fl){
    if(dep>=ans)return;
    if(sum==k&&fl){
        ans=dep;
        int cnt=0;
        for(int i=dep;i>=1;i--)d[++cnt]=t[i];
        return;
    }
    if(sum>k)return;
    if(dep>=15)return;
    dep++;
    F(o,0,1){
        t[dep]='0'+o;
        int l=0;
        int rs=sum;bool rl=fl;
        for(int i=dep;i>=1;i--){
            l++;
            if(t[i]==s[l]){
                if(l<n)sum++;
                else{
                    fl=1;
                    break;
                }
            }
            else if(t[i]<s[l]){
                sum+=i;
                break;
            }
            else break;
        } 
        dfs(dep,sum,fl);
        sum=rs;fl=rl;
    }
    return;
}
void solve(){
    cin>>n>>k;
    cin>>s;
    s=' '+s;
    ans=inf;
    dfs(0,0,0);
    if(ans!=inf){
        for(int i=1;i<=ans;i++)cout<<d[i];
        cout<<endl;
    }
    else cout<<"Impossible\n";
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int C,T;
    cin>>C>>T;
    while(T--)solve();
}