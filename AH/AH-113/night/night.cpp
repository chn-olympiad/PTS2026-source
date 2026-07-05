#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace __gnu_pbds;
using namespace std;
#define gc getchar_unlocked
#define pc putchar_unlocked
#define int long long
#define rep(i,b,e) for(int i=(b);i<=(e);i++)
#define all(x) x.begin(),x.end()
#define repi(x) for(auto it:x)
inline int in(){
    int v=0;bool f=0;char c=gc();
    while(!isdigit(c))f|=(c=='-'),c=gc();
    while(isdigit(c))v=v*10+c-'0',c=gc();
    return f?-v:v;
}
inline void out(int x){
    if(x<0)pc('-'),x=-x;
    if(x<10)pc('0'+x);
    else out(x/10),pc(x%10+'0');
}
inline void vout(int x){out(x),pc('\n');}
inline void out(vector<int>&x){repi(x)out(it),pc(' ');}
inline void vout(vector<int>&x){out(x),pc('\n');}
vector<int>op,a,b;
bool check(){
    deque<int>x;
    repi(a)x.push_back(it);
    repi(op){
        if(it==1){
            int t=x.front();x.pop_front();
            x.push_back(x.front()^t);x.pop_front();
        }
        else{
            int t=x.back();x.pop_back();
            x.push_front(x.back()^t);x.pop_back();
        }
    }
    rep(i,0,(int)b.size()-1){
        if(x.front()!=b[i])return 0;
        x.pop_front();
    }
    return 1;
}
bool dfs(int x,int mx){
    if(x>mx){
        if(check()){
            puts("Yes");
            vout(op);
            return 1;
        }
        return 0;
    }
    op.push_back(1);if(dfs(x+1,mx))return 1;op.pop_back();
    op.push_back(2);if(dfs(x+1,mx))return 1;op.pop_back();
    return 0;
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int c=in(),t=in();
    while(t--){
        int n=in(),m=in();
        op.clear();a.clear(),b.clear();
        rep(i,1,n)a.push_back(in());
        rep(i,1,m)b.push_back(in());
        if(c<=2){if(!dfs(1,n-m))puts("No");continue;}
        puts("Yes");
        rep(i,1,n-m)pc('1'),pc(' ');pc('\n');
    }

    return 0;
}
