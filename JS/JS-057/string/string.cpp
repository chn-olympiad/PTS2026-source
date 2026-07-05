#include <bits/stdc++.h>
using namespace std;
int c,T,tmp,n,k,ans,fa[3005][205],f[3005][205];
string ss,ans2;
void check(string s){
    string t;
    int sum=0,flag=0;
    for(int i=0;i<s.size();i++){
        t="";
        for(int j=i;j<s.size();j++){
            t+=s[j];
            sum+=(t<ss);
            if(t==ss) flag=1;
        }
    }
    if(sum==k&&flag&&s.size()<ans){
        ans=s.size();
        ans2=s;
    }
}
void dg(int dep,string s){
    if(dep>15) return;
    check(s);
    if(s.size()>=ans) return;
    dg(dep+1,s+'0');
    dg(dep+1,s+'1');
}
void dg(int x,int y){
    if(x==tmp&&y==n-1){
        for(int i=1;i<=n;i++) cout<<0;
        return;
    }
    dg(x-(y-1),fa[x][y]);
    if(y==1) cout<<1;
    else cout<<0;
}
int main(){
    ios_base::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>k;
        cin>>ss;
        if(c<=3){
            ans=1e9;
            dg(1,"");
            if(ans==1e9) cout<<"Impossible"<<"\n";
            else cout<<ans2<<"\n";
        }
        else if(4<=c&&c<=6){
            if(n==1&&k){
                cout<<"Impossible"<<"\n";
                continue;
            }
            int w=n-1;
            tmp=(n+2)*(n-1)/2;
            if(tmp>k){
                cout<<"Impossible"<<"\n";
                continue;
            }
            for(int i=1;i<=n;i++) cout<<0;
            while(tmp<k){
                while(tmp+w<=k){
                    tmp+=w;
                    cout<<0;
                    if(w<n-1) w++;
                }
                if(tmp<k){
                    cout<<1;
                    w=1;
                }
            }
            cout<<"\n";
        }
    }
    return 0;
}
