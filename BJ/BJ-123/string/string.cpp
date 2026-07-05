#include<bits/stdc++.h>
using namespace std;

#define int long long
string s,ans,t,r;
int n,k,T;
bool ch(){
    bool fl=0;
    int cnt=0;
    for(int i=0;i<t.size();i++){
        for(int j=i;j<t.size();j++){
            r=t.substr(i,j-i+1);
            if(r<s){
                cnt++;
            }
            else if(!fl&&r==s)fl=1;
        }
    }
    return fl&&cnt==k;
}
void dfs(){
    if(t.size()>=n){
        if(ch()){
            if(ans>t)ans=t;
        }
    }
    if(t.size()>ans.size()||t.size()==ans.size()&&t>=ans){
        return;
    }
    t=t+'0';
    dfs();
    t[t.size()-1]='1';
    dfs();
    t.pop_back();
}
void print(int x){
    for(int i=1;i<=x;i++)cout<<'0';
}
int v(int x){
    if(x<n)return x*(x+1)/2;
    return (x*2-n+2)*(n-1)/2;
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c;
    cin>>c>>T;
    if(c<=3){
        while(T--){
            cin>>n>>k>>s;
            t="";
            ans="zzzzzzzzzzzzzzzz";
            dfs();
            cout<<(ans.size()<=15?ans:"Impossible")<<'\n';
        }
    }
    else if(c<=6){
        while(T--){
            cin>>n>>k>>s;
            if((n+2)*(n-1)/2>k||n==1){
                cout<<"Impossible"<<'\n';
                continue;
            }
            if(n==2){
                for(int i=1;i<=k;i++)cout<<'0';
                cout<<'\n';
                continue;
            }
            for(int i=k;i>=1&&k;i--){
                if(v(i)<=k){
                    k-=v(i);
                    print(i);
                    if(k)cout<<'1';
                    i++;
                }
            }
            cout<<'\n';
        }
    }
    return 0;
}
/*
0 1
1 1
1
*/
