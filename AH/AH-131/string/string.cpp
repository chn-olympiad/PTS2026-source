#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define i28 __int128
#define ffor(i,j,k) for(ll i=(j);i<=(k);i++)
#define rfor(i,j,k) for(ll i=(k);i>=(j);i--)
#define vec vector
#define que queue
#define prq priroty_queue
#define pb push_back
#define pob pop_back
#define deq deque
#define sta stack
#define fi first
#define se second 
#define fr front
#define ba back
#define pii pair<int,int>
#define pll pair<ll, ll>
#define gc getchar_unlocked
#define __ " "
#define Furioso
template<typename T>
void read(T &x){
    x=0;ll f=1;char c=gc();
    while(!isdigit(c)){
        if(c=='-')f=-f;
        c=gc();
    }while(isdigit(c)){
        x=x*10+c-'0';
        c=gc();
    }
    x*=f;
}
template<typename T,typename ...A >
void read(T &x,A &...t){
    read(x);read(t...);
}
ll Max = 15;
string a,ans;
int n,k;
void dfs(string s){
    if(s.size()>Max)return;
    if(s.size()>=a.size()&&s.find(a)!=string::npos){
        ll cnt = 0;
        ffor(l,0,(int)s.size()-1){
            if(cnt > k)return ;
            ffor(r,l,(int)s.size()-1){
                int flag = 1,op = 1;
                ffor(i,0,min((int)(r-l),(int)a.size()-1)){
                    if(a[i]>s[l+i]){
                        flag = 0;
                        cnt++;
                        break;
                    }else if(a[i]<s[l+i]){
                        flag = 0;
                        break;
                    }
                }if(flag == 1 && r-l+1 < a.size()){
                    cnt++;
                }
            }
        }
        if(cnt > k)return ;
        if(cnt == k){
            ans = s;
            Max = ans.size();
            return;
        }
    }
    s+='0';
    dfs(s);
    s.erase(s.end()-1);
    s+='1';
    dfs(s);
    s.erase(s.end()-1);
    
}
void solve(){
    cin>>n>>k;
    cin>>a;
    ans = "";Max = 15;
    dfs("");
    if(ans == ""){
        cout<<"Impossible"<<endl;
    }else{
        cout<<ans<<endl;
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        solve();
    }
    return 0;
}